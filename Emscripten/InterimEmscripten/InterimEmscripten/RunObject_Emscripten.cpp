#include "RunObject_Emscripten.hpp"

#include "Background.hpp"
#include "BackgroundColor.hpp"
#include "BlankTridentPack.hpp"
#include "RunJSON.hpp"

#include <exception>

using emscripten::val;


const std::string RunObject_Emscripten::NO_UDP = ": a browser has no UDP, so the web cannot plug its Alto into the UDP cable";

val RunObject_Emscripten::read(const std::string& file, const std::string& json) {
  try {
    const Run run = RunJSON::read(file, json);
    if (run.isOnUDPCable()) {
      return problem("the run " + file + " says ethernet \"" + run.ethernet() + "\"" + NO_UDP);
    }
    return of(run);
  }
  catch (const std::exception& unreadable) {
    return problem(unreadable.what());
  }
}

val RunObject_Emscripten::of(const Run& run) {
  val object = val::object();
  object.set("file", run.file());
  object.set("name", run.name());
  object.set("description", run.description());
  object.set("help", run.help());
  object.set("screenshot", run.screenshot());
  object.set("system", run.systemName());
  object.set("controlRAM", run.controlRAM());
  object.set("hostAddress", run.hostAddress());
  object.set("drive0", run.drive0());
  object.set("drive1", run.drive1());
  object.set("featured", run.featured());
  object.set("printsOnDover", run.printsOnDover());
  object.set("backgroundColor", run.background().color());
  object.set("hasBackgroundColor", run.background().hasColor());
  object.set("onLightBackground", BackgroundColor(run.background().color()).isLight());
  object.set("backgroundImage", run.background().image());
  object.set("backgroundFit", run.background().fit());
  object.set("backgroundCredit", run.background().credit());
  object.set("tridents", tridentsOf(run.tridents()));
  object.set("commands", commandsOf(run.commands()));
  return object;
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
