#include "doctest.h"

#include "fakes/AudioSinkSpy.hpp"
#include "fakes/FocusableMachineSpy.hpp"
#include "input/AltoKey.hpp"
#include "room/SingleMachineFocus.hpp"


TEST_CASE("SingleMachineFocus gives the host's keys to its only Alto and lets it be heard, with nothing to focus first") {
  FocusableMachineSpy only;
  AudioSinkSpy        speaker;
  SingleMachineFocus  focus(&only, &speaker);
  focus.input()->pacer()->keyDown(AltoKey::A);
  CHECK(only.input()->pacer()->isAnyKeyDown());
  CHECK(only.isHeardThrough(&speaker));
}
