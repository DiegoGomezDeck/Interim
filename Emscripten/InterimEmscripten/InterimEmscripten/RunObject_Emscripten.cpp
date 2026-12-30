#include "RunObject_Emscripten.hpp"

#include "BackgroundObject_Emscripten.hpp"
#include "BlankTridentPack.hpp"
#include "panels/InfoText.hpp"

using emscripten::val;


const std::string RunObject_Emscripten::NO_UDP = ": a browser has no UDP, so the web cannot plug its Alto into the UDP cable";

val RunObject_Emscripten::inTheBrowser(const std::string& owner, const Run& run) {
  if (run.isOnUDPCable()) {
    return problem(owner + " says ethernet \"" + run.ethernet() + "\"" + NO_UDP);
  }
  return of(run);
}

val RunObject_Emscripten::of(const Run& run) {
  val object = val::object();
  object.set("file", run.file());
  object.set("name", run.name());
  object.set("description", run.description());
  object.set("help", run.help());
  object.set("screenshot", run.screenshot());
  object.set("system", run.systemName());
  object.set("model", InfoText::model(run));
  object.set("devices", devicesOf(InfoText::devices(run)));
  object.set("roms", run.roms());
  object.set("hostAddress", run.hostAddress());
  object.set("drive0", run.drive0());
  object.set("drive1", run.drive1());
  object.set("featured", run.featured());
  object.set("prints", run.prints());
  object.set("lastSheetOnTop", run.lastSheetOnTop());
  object.set("startsByItself", run.startsByItself());
  object.set("hasPowerButton", run.hasPowerButton());
  object.set("tridents", tridentsOf(run.tridents()));
  object.set("commands", commandsOf(run.commands()));
  BackgroundObject_Emscripten::addTo(&object, run.background());
  return object;
}

val RunObject_Emscripten::devicesOf(const std::vector<InfoLine>& devices) {
  val list = val::array();
  for (const InfoLine& device : devices) {
    val object = val::object();
    object.set("name", device.runs().front().text());
    object.set("value", device.runs().back().text());
    list.call<void>("push", object);
  }
  return list;
}

val RunObject_Emscripten::commandsOf(const std::vector<RunCommand>& commands) {
  val list = val::array();
  for (size_t index = 0; index < commands.size(); index++) {
    val object = val::object();
    object.set("label", commands[index].label());
    object.set("text", commands[index].text());
    object.set("typed", commands[index].typed());
    list.call<void>("push", object);
  }
  return list;
}

val RunObject_Emscripten::tridentsOf(const std::vector<std::string>& tridents) {
  val list = val::array();
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    val object = val::object();
    object.set("name", tridents[drive]);
    object.set("blank", BlankTridentPack::isNamed(tridents[drive]));
    list.call<void>("push", object);
  }
  return list;
}

val RunObject_Emscripten::problem(const std::string& problem) {
  val object = val::object();
  object.set("problem", problem);
  return object;
}
