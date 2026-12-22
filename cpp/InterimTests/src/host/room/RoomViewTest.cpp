#include "doctest.h"

#include "fakes/AudioSinkSpy.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/panels/GeometryPrinting.hpp"
#include "room/FocusLayout.hpp"
#include "room/OverviewLayout.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomView.hpp"

#include <vector>


static const PageSize ALTO(606, 808);
static const double   GAP        = 8;
static const double   NO_CAPTION = 0;
static const double   CAPTION    = 20;
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);

static PagePoint middleOf(const PageRect& frame) {
  return PagePoint(frame.midX(), frame.midY());
}

TEST_CASE("RoomView starts a room of two Altos in the overview, every Alto where OverviewLayout puts it, none focused") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  const RoomView      view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);

  const OverviewLayout overview(IPAD_11_LANDSCAPE, 2, ALTO, GAP, NO_CAPTION);
  CHECK(view.showsOverview());
  CHECK_FALSE(view.focused().has_value());
  CHECK(view.frameOf(0) == overview.frameOf(0));
  CHECK(view.frameOf(1) == overview.frameOf(1));
}

TEST_CASE("RoomView shows the only Alto of a room of one focused, as big as the page allows, as a host shows one Alto") {
  FocusableMachineSpy only;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &only }, &speaker);
  const RoomView      view(&focus, 1, IPAD_11_PORTRAIT, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(view.showsOverview());
  CHECK(view.focused() == 0);
  CHECK(view.frameOf(0) == FocusLayout(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP, NO_CAPTION).frameOf(0));
}

TEST_CASE("RoomView focuses the Alto of the overview a tap or a click is on: it shows it where FocusLayout puts it, the other as a thumbnail, and its RoomFocus gives it the host's input and audio") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  CHECK(view.tap(middleOf(view.frameOf(1))));
  const FocusLayout focused(IPAD_11_LANDSCAPE, 2, 1, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(view.showsOverview());
  CHECK(view.focused() == 1);
  CHECK(view.frameOf(1) == focused.frameOf(1));
  CHECK(view.frameOf(0) == focused.frameOf(0));
  CHECK(second.isHeardThrough(&speaker));
  CHECK(focus.input() == second.input());
}

TEST_CASE("RoomView focuses the Alto a host names, as a command for it does, from the overview or from another Alto") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  CHECK(view.focus(1));
  CHECK(view.focused() == 1);
  CHECK(focus.input() == second.input());
  CHECK(view.focus(0));
  CHECK(view.focused() == 0);
  CHECK(focus.input() == first.input());
}

TEST_CASE("RoomView has nothing to do to focus the Alto already focused, nor one the room does not have") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(view.focus(2));
  CHECK_FALSE(view.focus(-1));
  CHECK(view.showsOverview());
  CHECK(view.focus(1));
  CHECK_FALSE(view.focus(1));
}

TEST_CASE("RoomView takes no tap between the screens of the overview: no Alto is focused") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(view.tap(PagePoint(1, 1)));
  CHECK(view.showsOverview());
  CHECK_FALSE(first.isHeardThrough(&speaker));
  CHECK_FALSE(second.isHeardThrough(&speaker));
}

TEST_CASE("RoomView moves the focus to the Alto whose thumbnail a tap or a click is on, and leaves a tap on the focused Alto to that Alto") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  FocusableMachineSpy third;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second, &third }, &speaker);
  RoomView            view(&focus, 3, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  view.tap(middleOf(view.frameOf(0)));
  CHECK_FALSE(view.tap(middleOf(view.frameOf(0))));
  CHECK(view.focused() == 0);
  CHECK(view.tap(middleOf(view.frameOf(2))));
  CHECK(view.focused() == 2);
  CHECK(view.frameOf(2) == FocusLayout(IPAD_11_LANDSCAPE, 3, 2, ALTO, GAP, NO_CAPTION).frameOf(2));
  CHECK(third.isHeardThrough(&speaker));
  CHECK_FALSE(first.isHeardThrough(&speaker));
}

TEST_CASE("RoomView goes back to the overview from the focus view: every Alto where OverviewLayout puts it, and none takes the host's input or is heard") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  view.tap(middleOf(view.frameOf(1)));
  view.showOverview();
  CHECK(view.showsOverview());
  CHECK_FALSE(view.focused().has_value());
  CHECK(view.frameOf(1) == OverviewLayout(IPAD_11_LANDSCAPE, 2, ALTO, GAP, NO_CAPTION).frameOf(1));
  CHECK_FALSE(second.isHeardThrough(&speaker));
  CHECK(focus.input() != second.input());
}

TEST_CASE("RoomView keeps the only Alto of a room of one focused: a room of one has no overview") {
  FocusableMachineSpy only;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &only }, &speaker);
  RoomView            view(&focus, 1, IPAD_11_PORTRAIT, ALTO, GAP, NO_CAPTION);
  view.showOverview();
  CHECK(view.focused() == 0);
  CHECK(only.isHeardThrough(&speaker));
}

TEST_CASE("RoomView lays the room out again on a page of another size, keeping its view: the focused Alto stays focused") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  view.resize(IPAD_11_PORTRAIT);
  CHECK(view.frameOf(0) == OverviewLayout(IPAD_11_PORTRAIT, 2, ALTO, GAP, NO_CAPTION).frameOf(0));
  view.tap(middleOf(view.frameOf(0)));
  view.resize(IPAD_11_LANDSCAPE);
  CHECK(view.focused() == 0);
  CHECK(view.frameOf(0) == FocusLayout(IPAD_11_LANDSCAPE, 2, 0, ALTO, GAP, NO_CAPTION).frameOf(0));
}

TEST_CASE("RoomView tells any MachineFocus the Alto a tap focuses and the overview, as a page whose Altos run in Web Workers tells them") {
  MachineFocusSpy focus;
  RoomView        view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, NO_CAPTION);
  view.tap(middleOf(view.frameOf(1)));
  view.showOverview();
  CHECK(focus.focuses() == std::vector<int>{ 1, MachineFocusSpy::OVERVIEW });
}

TEST_CASE("RoomView gives the caption of each Alto where its layout puts it, in the overview and the focus view") {
  FocusableMachineSpy first;
  FocusableMachineSpy second;
  AudioSinkSpy        speaker;
  RoomFocus           focus({ &first, &second }, &speaker);
  RoomView            view(&focus, 2, IPAD_11_LANDSCAPE, ALTO, GAP, CAPTION);
  CHECK(view.captionOf(1) == OverviewLayout(IPAD_11_LANDSCAPE, 2, ALTO, GAP, CAPTION).captionOf(1));
  CHECK(view.tap(middleOf(view.frameOf(1))));
  CHECK(view.captionOf(0) == FocusLayout(IPAD_11_LANDSCAPE, 2, 1, ALTO, GAP, CAPTION).captionOf(0));
  CHECK(view.captionOf(1) == FocusLayout(IPAD_11_LANDSCAPE, 2, 1, ALTO, GAP, CAPTION).captionOf(1));
}
