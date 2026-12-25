#ifndef LauncherRuns_Emscripten_hpp
#define LauncherRuns_Emscripten_hpp

#include "FetchedRunFolder.hpp"
#include "Room.hpp"
#include "RunCatalogue.hpp"
#include "SavedResourceFiles.hpp"
#include "room/LobbyEntry.hpp"

#include <emscripten/val.h>

#include <vector>


class LauncherRuns_Emscripten {
private:
  const FetchedRunFolder   _folder;
  const RunCatalogue       _catalogue;
  const SavedResourceFiles _saved;

  static FetchedRunFolder folderOf(const emscripten::val& files, const emscripten::val& texts);

  std::vector<Room> runsOffTheUDPCable() const;

  std::vector<NamedSnapshot> readyIn(const Room& run) const;

public:
  LauncherRuns_Emscripten(const emscripten::val& files, const emscripten::val& texts, const emscripten::val& savedSnapshots);

  LauncherRuns_Emscripten(const LauncherRuns_Emscripten&) = delete;

  LauncherRuns_Emscripten& operator=(const LauncherRuns_Emscripten&) = delete;

  emscripten::val runs() const;

  std::vector<LobbyEntry> entries() const;

  emscripten::val problems() const;

};


#endif
