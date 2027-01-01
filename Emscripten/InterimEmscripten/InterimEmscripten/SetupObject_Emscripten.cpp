#include "SetupObject_Emscripten.hpp"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "SetupJSON.hpp"
#include "SetupSetting.hpp"
#include "room/RoomWiring.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/SetupOrigin.hpp"

using emscripten::val;


bool SetupObject_Emscripten::isWired(const std::string& file, const std::string& json) {
  return !RoomWiring::of(RoomJSON::read(file, json)).isEmpty();
}

RoomSetup SetupObject_Emscripten::setupOf(const std::string& kept, const std::string& last, const std::string& file, const std::string& json) {
  const SetupValues proposal = RoomJSON::read(file, json).setup();
  return RoomSetup(KeptSetup::read(kept), SetupJSON::readText(last), isWired(file, json) ? proposal : proposal.without(SetupSetting::CABLE_AND_DEVICES));
}

val SetupObject_Emscripten::marksOf(const RoomSetup& setup, const SetupText& text) {
  val marks = val::object();
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (setup.differs(setting.name())) {
      marks.set(setting.name(), text.proposed(setup, setting.name()));
    }
  }
  return marks;
}

val SetupObject_Emscripten::soundsKeptOff(const RoomSetup& setup, const SetupText& text) {
  val sounds = val::object();
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (setup.staysOff(setting.name())) {
      sounds.set(setting.name(), text.staysOff());
    }
  }
  return sounds;
}

val SetupObject_Emscripten::of(const std::string& kept, const std::string& last, const std::string& file, const std::string& json, bool isASnapshot) {
  const RoomSetup setup  = setupOf(kept, last, file, json);
  const SetupText text   = isASnapshot ? SetupText::ofASnapshot() : SetupText::ofADemo();
  val             object = val::object();
  object.set("asks", setup.asks());
  object.set("skips", setup.skips());
  object.set("isKept", setup.origin() == SetupOrigin::YOURS);
  object.set("isWired", isWired(file, json));
  object.set("values", SetupJSON::textOf(setup.values()));
  object.set("proposal", SetupJSON::textOf(setup.proposal()));
  object.set("origin", text.origin(setup.origin()));
  object.set("proposed", text.origin(SetupOrigin::PROPOSED));
  object.set("yours", text.origin(SetupOrigin::YOURS));
  object.set("comesWith", text.comesWith());
  object.set("differences", setup.differences() == 0 ? "" : text.differences(setup.differences()));
  object.set("yoursAreKept", text.yoursAreKept());
  object.set("take", text.take());
  object.set("marks", marksOf(setup, text));
  object.set("keptOff", soundsKeptOff(setup, text));
  return object;
}

std::string SetupObject_Emscripten::started(const std::string& kept, const std::string& last, const std::string& file, const std::string& json, const std::string& values, bool skips) {
  return setupOf(kept, last, file, json).started(SetupJSON::readText(values), skips).text();
}

std::string SetupObject_Emscripten::changed(const std::string& kept, const std::string& values, bool skips) {
  return KeptSetup::read(kept).with(SetupJSON::readText(values), skips).text();
}

std::string SetupObject_Emscripten::putIn(const std::string& json, const std::string& values) {
  return SetupJSON::putIn(json, SetupJSON::readText(values));
}

val SetupObject_Emscripten::words(bool choosesAStart) {
  val words = val::object();
  words.set("start", SetupText::start());
  words.set("done", SetupText::done());
  words.set("nothingRuns", SetupText::nothingRuns());
  words.set("aboutSkipping", SetupText::aboutSkipping(choosesAStart));
  words.set("takeYoursBack", SetupText::takeYoursBack());
  return words;
}
