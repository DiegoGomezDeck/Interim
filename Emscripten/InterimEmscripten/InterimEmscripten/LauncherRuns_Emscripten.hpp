#ifndef LauncherRuns_Emscripten_hpp
#define LauncherRuns_Emscripten_hpp

#include "FetchedRunFolder.hpp"
#include "RunCatalogue.hpp"
#include "room/LobbyEntry.hpp"

#include <emscripten/val.h>

#include <vector>


class LauncherRuns_Emscripten {
private:
  const FetchedRunFolder _folder;
  const RunCatalogue     _catalogue;

  static FetchedRunFolder folderOf(const emscripten::val& files, const emscripten::val& texts);

  std::vector<Run> runsOffTheUDPCable() const;

public:
  LauncherRuns_Emscripten(const emscripten::val& files, const emscripten::val& texts);

  LauncherRuns_Emscripten(const LauncherRuns_Emscripten&) = delete;

  LauncherRuns_Emscripten& operator=(const LauncherRuns_Emscripten&) = delete;

  emscripten::val runs() const;

  std::vector<LobbyEntry> entries() const;

  emscripten::val problems() const;

};


#endif
