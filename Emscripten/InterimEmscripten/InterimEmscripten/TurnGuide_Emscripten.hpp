#ifndef TurnGuide_Emscripten_hpp
#define TurnGuide_Emscripten_hpp

#include "help/CurrentTurn.hpp"
#include "help/HelpTurns.hpp"

#include <emscripten/val.h>

#include <string>
#include <vector>


class TurnGuide_Emscripten {
private:
  const HelpTurns                _turns;
  const std::vector<std::string> _moreCommands;
  const std::vector<std::string> _cardCommands;
  CurrentTurn                    _current;

  static std::vector<std::string> moreCommandsOf(const std::string& told, const emscripten::val& commands);

  static std::string commandsOf(const std::vector<std::string>& commands, int machine);

public:
  TurnGuide_Emscripten();

  TurnGuide_Emscripten(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels, const emscripten::val& commands, const std::string& snapshotFile);

  std::string room() const;

  std::string moreCommands(int machine) const;

  std::string cardCommands(int machine) const;

  void goTo(int turn);

  bool guides(int machine) const;

  int turnOf(int machine) const;

  int machineOf(int turn) const;

  std::string titleOf(int turn) const;

  std::string stepsOf(int turn) const;

};


#endif
