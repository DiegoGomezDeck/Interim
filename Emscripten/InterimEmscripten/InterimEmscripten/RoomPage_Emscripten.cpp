#include "RoomPage_Emscripten.hpp"

#include "AltoDrawingObject_Emscripten.hpp"
#include "DeviceLightsObject_Emscripten.hpp"
#include "DrawnDevicesObject_Emscripten.hpp"
#include "HelpPlacesObject_Emscripten.hpp"
#include "PrintedSheetsObject_Emscripten.hpp"
#include "RectObject_Emscripten.hpp"
#include "RoomSchematicObject_Emscripten.hpp"
#include "TypingObject_Emscripten.hpp"
#include "room/AltoLights.hpp"
#include "room/DeviceWork.hpp"
#include "room/NameSticker.hpp"
#include "room/ScreenPlacement.hpp"

using emscripten::val;


static const int NOT_FOCUSED = -1;

RoomPage_Emscripten::RoomPage_Emscripten(const Room& room, const PageSize& alto) :
  _machines(room.size()),
  _lanes(room.lanes()),
  _audioOutput(room.size()),
  _stage(this, room.size(), alto),
  _fingers(),
  _trackpad(),
  _cableLight(room.size())
{
  _stage.wire(RoomWiring::of(room));
  if (_stage.focused().has_value()) {
    _audioOutput.focus(*_stage.focused());
  }
}

RoomStage* RoomPage_Emscripten::stage() {
  return &_stage;
}

void RoomPage_Emscripten::fingersBegan() {
  _fingers.began();
}

bool RoomPage_Emscripten::fingersMoved(double scale, const PagePoint& point) {
  return _stage.turn(_fingers.changed(scale), point);
}

bool RoomPage_Emscripten::wheelTurned(double delta, double millis, const PagePoint& point) {
  return _stage.turn(_trackpad.turned(delta, millis), point);
}

val RoomPage_Emscripten::arrowOf(const PageRect& icon, const PageRect& place) {
  val object = val::object();
  object.set("icon", RectObject_Emscripten::of(icon));
  object.set("place", RectObject_Emscripten::of(place));
  return object;
}

val RoomPage_Emscripten::stickerOn(const PageRect& monitor) {
  const NameSticker sticker(monitor);
  val               object = val::object();
  object.set("label", RectObject_Emscripten::of(sticker.label()));
  object.set("textSize", sticker.textSize());
  object.set("hasArrows", sticker.hasArrows());
  object.set("enlarge", arrowOf(sticker.enlargeIcon(), sticker.enlargePlace()));
  object.set("reduce", arrowOf(sticker.reduceIcon(), sticker.reducePlace()));
  return object;
}

val RoomPage_Emscripten::placement() const {
  const ScreenPlacement placement = _stage.placement();
  val                   machines  = val::array();
  for (int machine = 0; machine < _machines; machine++) {
    val placed = val::object();
    placed.set("shown", placement.shows(machine));
    placed.set("canEnlarge", _stage.canEnlarge());
    placed.set("canReduce", _stage.canReduce(machine));
    placed.set("largest", _stage.isTheLargest(machine));
    if (placement.shows(machine)) {
      placed.set("screen", RectObject_Emscripten::of(placement.frameOf(machine)));
      placed.set("title", RectObject_Emscripten::of(placement.titleOf(machine)));
      placed.set("turned", placement.hasTurnedTitle(machine));
      placed.set("sticker", _stage.hasNamesOnTheMonitors() ? stickerOn(placement.framesOf(machine).monitor()) : val::null());
    }
    machines.call<void>("push", placed);
  }
  val object = val::object();
  object.set("focused", _stage.focused().value_or(NOT_FOCUSED));
  object.set("overview", _stage.stop() == RoomStop::OVERVIEW);
  object.set("alone", _stage.stop() == RoomStop::ALONE);
  object.set("machines", machines);
  object.set("schematic", RoomSchematicObject_Emscripten::of(_stage.schematic()));
  object.set("drawing", AltoDrawingObject_Emscripten::of(_stage.drawing()));
  object.set("drawnDevices", DrawnDevicesObject_Emscripten::of(_stage.drawnDevices()));
  object.set("lights", DeviceLightsObject_Emscripten::of(_stage.lights()));
  object.set("printedSheets", PrintedSheetsObject_Emscripten::of(_stage.printedSheets()));
  object.set("typingPlaces", TypingObject_Emscripten::of(_stage.typingPlaces()));
  object.set("helpPlaces", HelpPlacesObject_Emscripten::of(_stage.helpPlaces()));
  object.set("panelButton", RectObject_Emscripten::of(_stage.panelButton()));
  return object;
}

val RoomPage_Emscripten::cableLit(int machine, const val& lights) {
  _cableLight.show(machine, static_cast<DeviceWork>(lights[AltoLights::TRANSCEIVER]["work"].as<int>()));
  val object = val::object();
  object.set("isOn", _cableLight.isOn());
  object.set("color", _cableLight.color());
  return object;
}

val RoomPage_Emscripten::lanes() const {
  val lanes = val::array();
  for (const RoomLane& lane : _lanes) {
    val machines = val::array();
    for (int index = 0; index < lane.size(); index++) {
      machines.call<void>("push", lane.machine(index));
    }
    lanes.call<void>("push", machines);
  }
  return lanes;
}

void RoomPage_Emscripten::focus(int machine) {
  _audioOutput.focus(machine);
  val::module_property("onRoomFocus")(machine);
}

void RoomPage_Emscripten::play(int machine, const val& cycles, const val& samples) {
  const std::vector<double>         stamps  = emscripten::convertJSArrayToNumberVector<double>(cycles);
  const std::vector<unsigned short> levels  = emscripten::convertJSArrayToNumberVector<unsigned short>(samples);
  AudioSink* const                  speaker = _audioOutput.speakerOf(machine);
  for (size_t sample = 0; sample < stamps.size() && sample < levels.size(); sample++) {
    speaker->writeSample((long long) stamps[sample], levels[sample]);
  }
}

void RoomPage_Emscripten::playNoises(int machine, const val& cycles, const val& noises, const val& sizes) {
  const std::vector<double> stamps = emscripten::convertJSArrayToNumberVector<double>(cycles);
  const std::vector<int>    kinds  = emscripten::convertJSArrayToNumberVector<int>(noises);
  const std::vector<int>    counts = emscripten::convertJSArrayToNumberVector<int>(sizes);
  HardwareNoiseSink* const  alto   = _audioOutput.hardwareSound()->noisesOf(machine);
  for (size_t noise = 0; noise < stamps.size(); noise++) {
    alto->writeNoise((long long) stamps[noise], static_cast<HardwareNoise>(kinds[noise]), counts[noise]);
  }
}

bool RoomPage_Emscripten::isHardwareSoundOn() {
  return _audioOutput.hardwareSound()->isOn();
}

void RoomPage_Emscripten::switchHardwareSoundTo(bool on) {
  _audioOutput.hardwareSound()->switchTo(on);
}

bool RoomPage_Emscripten::areFansAndMotorsOn() {
  return _audioOutput.hardwareSound()->areFansAndMotorsOn();
}

void RoomPage_Emscripten::switchFansAndMotorsTo(bool on) {
  _audioOutput.hardwareSound()->switchFansAndMotorsTo(on);
}
