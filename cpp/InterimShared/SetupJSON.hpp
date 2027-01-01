#ifndef SetupJSON_hpp
#define SetupJSON_hpp

#include "FlatJSONObject.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"

#include <string>


class SetupJSON {
private:
  static const std::string NONE;
  static const std::string SETUP;
  static const std::string SEPARATOR;

  static std::string wordIn(const FlatJSONObject& object, const SetupSetting& setting);

  static std::string member(const SetupSetting& setting, const std::string& word);

  static std::string quoted(const std::string& text);

public:
  static SetupValues read(const FlatJSONObject& object);

  static SetupValues readText(const std::string& text);

  static SetupValues proposedIn(const FlatJSONObject& room);

  static std::string textOf(const SetupValues& values);

  static std::string putIn(const std::string& json, const SetupValues& values);

};


#endif
