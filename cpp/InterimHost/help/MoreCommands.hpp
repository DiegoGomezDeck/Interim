#ifndef MoreCommands_hpp
#define MoreCommands_hpp

#include "RunCommand.hpp"

#include <string>
#include <vector>


class MoreCommands {
private:
  const std::vector<RunCommand> _commands;
  const size_t                  _machine;

  std::string buttonOf(const RunCommand& command) const;

  bool isIn(const std::string& html, const RunCommand& command) const;

  static std::string skippedCodeOf(const RunCommand& command);

  static std::string withAngleBrackets(const std::string& html);

public:
  MoreCommands(const std::vector<RunCommand>& commands, size_t machine);

  std::string missingIn(const std::string& html) const;

};


#endif
