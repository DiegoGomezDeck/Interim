#include "LauncherRuns_Emscripten.hpp"

#include "LobbyIconObjects_Emscripten.hpp"
#include "RunObject_Emscripten.hpp"
#include "RunText.hpp"
#include "room/LobbyIcons.hpp"

#include <string>
#include <vector>

using emscripten::val;


LauncherRuns_Emscripten::LauncherRuns_Emscripten(const val& files, const val& texts, const val& savedSnapshots) :
  _folder(emscripten::vecFromJSArray<std::string>(files), emscripten::vecFromJSArray<std::string>(texts)),
  _catalogue(&_folder),
  _saved(emscripten::vecFromJSArray<std::string>(savedSnapshots))
{
}

std::vector<Room> LauncherRuns_Emscripten::runsOffTheUDPCable() const {
  std::vector<Room> runs;
  for (int index = 0; index < _catalogue.size(); index++) {
    if (!_catalogue.run(index).isOnUDPCable()) {
      runs.push_back(_catalogue.room(index));
    }
  }
  return runs;
}

val LauncherRuns_Emscripten::detailsOf(const Run& run) {
  const std::vector<std::string> texts   = RunText::details(run);
  const std::vector<std::string> titles  = { "", "", run.drive0(), run.drive1() };
  val                            details = val::array();
  for (size_t index = 0; index < texts.size(); index++) {
    val detail = val::object();
    detail.set("text", texts[index]);
    detail.set("title", titles.at(index));
    details.call<void>("push", detail);
  }
  return details;
}

val LauncherRuns_Emscripten::runs() const {
  val runs = val::array();
  for (const Room& run : runsOffTheUDPCable()) {
    val object = RunObject_Emscripten::of(run.machine(0).run());
    object.set("details", detailsOf(run.machine(0).run()));
    object.set("backportLabel", run.backportLabel());
    object.set("entry", run.entry());
    object.set("icons", LobbyIconObjects_Emscripten::of(LobbyIcons::of(run, readyIn(run))));
    runs.call<void>("push", object);
  }
  return runs;
}

std::vector<LobbyEntry> LauncherRuns_Emscripten::entries() const {
  std::vector<LobbyEntry> entries;
  for (const Room& run : runsOffTheUDPCable()) {
    entries.push_back(LobbyEntry(run, readyIn(run)));
  }
  return entries;
}

std::vector<NamedSnapshot> LauncherRuns_Emscripten::readyIn(const Room& run) const {
  return run.snapshotsIn(SavedResourceFiles::RESTRICTED, &_saved);
}

val LauncherRuns_Emscripten::problems() const {
  val problems = val::array();
  for (size_t index = 0; index < _catalogue.problems().size(); index++) {
    problems.call<void>("push", _catalogue.problems()[index]);
  }
  return problems;
}
