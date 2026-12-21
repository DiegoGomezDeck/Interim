#ifndef LauncherRooms_Emscripten_hpp
#define LauncherRooms_Emscripten_hpp

#include "FetchedRunFolder.hpp"
#include "RunCatalogue.hpp"
#include "room/RoomCatalogue.hpp"

#include <emscripten/val.h>


class LauncherRooms_Emscripten {
private:
  const FetchedRunFolder _roomFolder;
  const FetchedRunFolder _runFolder;
  const RunCatalogue     _runs;
  const RoomCatalogue    _rooms;

  static FetchedRunFolder folderOf(const emscripten::val& files, const emscripten::val& texts);

  emscripten::val roomOf(int index) const;

public:
  LauncherRooms_Emscripten(const emscripten::val& roomFiles, const emscripten::val& roomTexts, const emscripten::val& runFiles, const emscripten::val& runTexts);

  LauncherRooms_Emscripten(const LauncherRooms_Emscripten&) = delete;

  LauncherRooms_Emscripten& operator=(const LauncherRooms_Emscripten&) = delete;

  emscripten::val rooms() const;

  emscripten::val problems() const;

};


#endif
