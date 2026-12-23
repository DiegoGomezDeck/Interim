#ifndef LauncherRooms_Emscripten_hpp
#define LauncherRooms_Emscripten_hpp

#include "FetchedRunFolder.hpp"
#include "SavedResourceFiles.hpp"
#include "room/LobbyEntry.hpp"
#include "room/RoomCatalogue.hpp"

#include <emscripten/val.h>

#include <vector>


class LauncherRooms_Emscripten {
private:
  const FetchedRunFolder   _roomFolder;
  const RoomCatalogue      _rooms;
  const SavedResourceFiles _saved;

  static FetchedRunFolder folderOf(const emscripten::val& files, const emscripten::val& texts);

  emscripten::val roomOf(int index) const;

  std::vector<NamedSnapshot> readyIn(const Room& room) const;

public:
  LauncherRooms_Emscripten(const emscripten::val& roomFiles, const emscripten::val& roomTexts, const emscripten::val& savedSnapshots);

  LauncherRooms_Emscripten(const LauncherRooms_Emscripten&) = delete;

  LauncherRooms_Emscripten& operator=(const LauncherRooms_Emscripten&) = delete;

  emscripten::val rooms() const;

  std::vector<LobbyEntry> entries() const;

  emscripten::val problems() const;

};


#endif
