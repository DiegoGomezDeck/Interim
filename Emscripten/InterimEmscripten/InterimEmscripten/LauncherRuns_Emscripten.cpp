#include "LauncherRuns_Emscripten.hpp"

#include "LobbyIconObjects_Emscripten.hpp"
#include "Room.hpp"
#include "RunObject_Emscripten.hpp"
#include "room/LobbyIcons.hpp"

#include <vector>

using emscripten::val;


LauncherRuns_Emscripten::LauncherRuns_Emscripten(const val& files, const val& texts) :
  _folder(folderOf(files, texts)),
  _catalogue(&_folder),
  _selection(RunSelection::withoutTheUDPCable(&_catalogue))
{
}

FetchedRunFolder LauncherRuns_Emscripten::folderOf(const val& files, const val& texts) {
  const std::vector<std::string> fileNames = emscripten::vecFromJSArray<std::string>(files);
  const std::vector<std::string> fetched   = emscripten::vecFromJSArray<std::string>(texts);
  FetchedRunFolder               folder;
  for (size_t index = 0; index < fileNames.size(); index++) {
    folder.add(fileNames[index], fetched.at(index));
  }
  return folder;
}

val LauncherRuns_Emscripten::runs() const {
  val runs = val::array();
  for (int index = 0; index < _catalogue.size(); index++) {
    const Run& run    = _catalogue.run(index);
    val        object = RunObject_Emscripten::of(run);
    object.set("icons", LobbyIconObjects_Emscripten::of(LobbyIcons::of(Room(run), {})));
    runs.call<void>("push", object);
  }
  return runs;
}

val LauncherRuns_Emscripten::shown() const {
  val indexes = val::array();
  for (int row = 0; row < _selection.size(); row++) {
    indexes.call<void>("push", _selection.catalogueIndex(row));
  }
  return indexes;
}

bool LauncherRuns_Emscripten::canToggle() const {
  return _selection.canToggle();
}

std::string LauncherRuns_Emscripten::toggleTitle() const {
  return _selection.toggleTitle();
}

void LauncherRuns_Emscripten::toggle() {
  _selection.toggle();
}

val LauncherRuns_Emscripten::problems() const {
  val problems = val::array();
  for (size_t index = 0; index < _catalogue.problems().size(); index++) {
    problems.call<void>("push", _catalogue.problems()[index]);
  }
  return problems;
}
