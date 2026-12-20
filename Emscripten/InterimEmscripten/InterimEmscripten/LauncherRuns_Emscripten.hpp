#ifndef LauncherRuns_Emscripten_hpp
#define LauncherRuns_Emscripten_hpp

#include "FetchedRunFolder.hpp"
#include "RunCatalogue.hpp"
#include "RunSelection.hpp"

#include <emscripten/val.h>

#include <string>


class LauncherRuns_Emscripten {
private:
  const FetchedRunFolder _folder;
  const RunCatalogue     _catalogue;
  RunSelection           _selection;

  static FetchedRunFolder folderOf(const emscripten::val& files, const emscripten::val& texts);

public:
  LauncherRuns_Emscripten(const emscripten::val& files, const emscripten::val& texts);

  LauncherRuns_Emscripten(const LauncherRuns_Emscripten&) = delete;

  LauncherRuns_Emscripten& operator=(const LauncherRuns_Emscripten&) = delete;

  emscripten::val runs() const;

  emscripten::val shown() const;

  bool canToggle() const;

  std::string toggleTitle() const;

  void toggle();

  emscripten::val problems() const;

};


#endif
