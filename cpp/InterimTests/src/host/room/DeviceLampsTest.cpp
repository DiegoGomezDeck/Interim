#include "doctest.h"

#include "RoomJSON.hpp"
#include "fakes/MachineFocusSpy.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"
#include "room/RoomStage.hpp"

#include <algorithm>
#include <string>
#include <vector>


static const int UNLIT_WHITE  = DrawingColors::unlit(DrawingColors::WHITE);
static const int UNLIT_YELLOW = DrawingColors::unlit(DrawingColors::YELLOW);
static const int UNLIT_ORANGE = DrawingColors::unlit(DrawingColors::ORANGE);
static const int UNLIT_RED    = DrawingColors::unlit(DrawingColors::RED);
static const int UNLIT_GREEN  = DrawingColors::unlit(DrawingColors::GREEN);

static std::vector<int> lastColorsOf(DeviceKind kind, DeviceState state, size_t count) {
  const DeviceDrawing         drawing = DeviceDrawing::of(kind, state);
  const std::vector<DrawnBox> boxes   = drawing.boxesIn(PageRect(PagePoint(0, 0), drawing.size()));
  std::vector<int>            colors;
  for (size_t box = boxes.size() - count; box < boxes.size(); box++) {
    colors.push_back(boxes[box].color());
  }
  return colors;
}

static int countOf(int color, const std::vector<DrawnBox>& boxes) {
  return (int) std::count_if(boxes.begin(), boxes.end(), [color](const DrawnBox& box) { return box.color() == color; });
}

static int lampsOf(DeviceKind kind, DeviceState state, int color) {
  const DeviceDrawing drawing = DeviceDrawing::of(kind, state);
  return countOf(color, drawing.boxesIn(PageRect(PagePoint(0, 0), drawing.size())));
}

TEST_CASE("DrawingColors darkens the color of a lamp that is not lit, and keeps its tint") {
  CHECK(DrawingColors::unlit(0xffffff) == 0x595959);
  CHECK(DrawingColors::unlit(0xff0000) == 0x590000);
}

TEST_CASE("DeviceDrawing lights the LOAD, READY, CHECK and POWER of a Diablo as the real one: READY and POWER with a pack, LOAD and POWER with none, and nothing with its Alto off") {
  CHECK(lastColorsOf(DeviceKind::SECOND_DIABLO, DeviceState::READY, 4) == std::vector<int>({ UNLIT_WHITE, DrawingColors::YELLOW, UNLIT_ORANGE, DrawingColors::RED }));
  CHECK(lastColorsOf(DeviceKind::SECOND_DIABLO, DeviceState::EMPTY, 4) == std::vector<int>({ DrawingColors::WHITE, UNLIT_YELLOW, UNLIT_ORANGE, DrawingColors::RED }));
  CHECK(lastColorsOf(DeviceKind::SECOND_DIABLO, DeviceState::OFF, 4) == std::vector<int>({ UNLIT_WHITE, UNLIT_YELLOW, UNLIT_ORANGE, UNLIT_RED }));
}

TEST_CASE("DeviceDrawing lights the green READY of a Trident and of a Dover while their Alto is on, and never the red of a Dover that is not ready") {
  for (DeviceKind kind : { DeviceKind::TRIDENT_T80, DeviceKind::TRIDENT_T300, DeviceKind::DOVER }) {
    CHECK(lampsOf(kind, DeviceState::READY, DrawingColors::GREEN) == 1);
    CHECK(lampsOf(kind, DeviceState::READY, UNLIT_GREEN) == 0);
    CHECK(lampsOf(kind, DeviceState::OFF, DrawingColors::GREEN) == 0);
    CHECK(lampsOf(kind, DeviceState::OFF, UNLIT_GREEN) == 1);
  }
  CHECK(lampsOf(DeviceKind::DOVER, DeviceState::READY, UNLIT_RED) == 1);
  CHECK(lampsOf(DeviceKind::DOVER, DeviceState::READY, DrawingColors::RED) == 0);
}

static const std::string SERVER  = "{\"label\": \"Server\", \"drive0\": \"disks/diablo/one.dsk\", \"drive1\": \"disks/diablo/two.dsk\", \"trident0\": \"blank T-80\", \"trident1\": \"blank T-300\", \"printer\": \"dover\"}";
static const std::string NETBOOT = "{\"label\": \"Netboot\", \"drive0\": null}";

static void open(const std::string& machines, AltoPortrait portrait, RoomStage* stage) {
  stage->resize(IPAD_LANDSCAPE.rect(), IPAD_LANDSCAPE.rect(), 2);
  stage->wire(RoomWiring::of(RoomJSON::read("x.json", "{\"machines\": [" + machines + "]}")));
  stage->drawAltosAs(portrait);
}

TEST_CASE("RoomStage lights the lamps of every drawn device of an Alto that is on, and darkens them while it is off") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(SERVER, AltoPortrait::WHOLE, &stage);
  CHECK(countOf(DrawingColors::YELLOW, stage.drawing()) == 2);
  CHECK(countOf(DrawingColors::GREEN, stage.drawing()) == 3);
  CHECK(countOf(UNLIT_GREEN, stage.drawing()) == 0);
  stage.showPower(0, false);
  CHECK(countOf(DrawingColors::YELLOW, stage.drawing()) == 0);
  CHECK(countOf(DrawingColors::GREEN, stage.drawing()) == 0);
  CHECK(countOf(UNLIT_YELLOW, stage.drawing()) == 2);
  CHECK(countOf(UNLIT_GREEN, stage.drawing()) == 3);
  stage.drawAltosAs(AltoPortrait::WITH_KEYBOARD);
  CHECK(countOf(UNLIT_YELLOW, stage.drawing()) == 1);
  CHECK(countOf(UNLIT_GREEN, stage.drawing()) == 2);
  stage.showPower(0, true);
  CHECK(countOf(DrawingColors::YELLOW, stage.drawing()) == 1);
  CHECK(countOf(DrawingColors::GREEN, stage.drawing()) == 2);
}

TEST_CASE("RoomStage turns off the lamps of one Alto and leaves those of its neighbours") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 2, ALTO);
  open(SERVER + ", " + NETBOOT, AltoPortrait::WHOLE, &stage);
  stage.showPower(0, false);
  CHECK(countOf(DrawingColors::YELLOW, stage.drawing()) == 0);
  CHECK(countOf(UNLIT_WHITE, stage.drawing()) == 2);
  stage.showPower(1, false);
  CHECK(countOf(UNLIT_WHITE, stage.drawing()) == 3);
}

TEST_CASE("RoomStage lights LOAD and not READY in the first drive of a whole Alto with no pack in it, with its devices hidden too") {
  MachineFocusSpy focus;
  RoomStage       stage(&focus, 1, ALTO);
  open(NETBOOT, AltoPortrait::WHOLE, &stage);
  CHECK(countOf(UNLIT_YELLOW, stage.drawing()) == 1);
  CHECK(countOf(UNLIT_WHITE, stage.drawing()) == 0);
  open(SERVER, AltoPortrait::WHOLE, &stage);
  stage.showWiring(false);
  CHECK(countOf(DrawingColors::YELLOW, stage.drawing()) == 1);
}
