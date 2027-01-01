#ifndef SetupObject_Emscripten_hpp
#define SetupObject_Emscripten_hpp

#include "SetupValues.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"

#include <emscripten/val.h>

#include <string>


class SetupObject_Emscripten {
private:
  static RoomSetup setupOf(const std::string& kept, const std::string& last, const std::string& file, const std::string& json);

  static bool isWired(const std::string& file, const std::string& json);

  static emscripten::val marksOf(const RoomSetup& setup, const SetupText& text);

  static emscripten::val soundsKeptOff(const RoomSetup& setup, const SetupText& text);

public:
  static emscripten::val of(const std::string& kept, const std::string& last, const std::string& file, const std::string& json, bool isASnapshot);

  static std::string started(const std::string& kept, const std::string& last, const std::string& file, const std::string& json, const std::string& values, bool skips);

  static std::string changed(const std::string& kept, const std::string& values, bool skips);

  static std::string putIn(const std::string& json, const std::string& values);

  static emscripten::val words(bool choosesAStart);

};


#endif
