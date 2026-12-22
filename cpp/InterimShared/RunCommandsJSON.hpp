#ifndef RunCommandsJSON_hpp
#define RunCommandsJSON_hpp

#include "FlatJSONObject.hpp"
#include "RunCommand.hpp"

#include <string>
#include <vector>


class RunCommandsJSON {
private:
  static const std::string COMMANDS;
  static const std::string LABEL;
  static const std::string TEXT;

  static RunCommand command(const std::string& owner, const std::string& whose, const FlatJSONObject& command, int index);

public:
  static bool areIn(const FlatJSONObject& object);

  static std::vector<RunCommand> read(const std::string& owner, const std::string& whose, const FlatJSONObject& object);

};


#endif
