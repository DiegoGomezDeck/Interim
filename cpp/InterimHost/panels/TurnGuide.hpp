#ifndef TurnGuide_hpp
#define TurnGuide_hpp

#include "Room.hpp"
#include "RunFolder.hpp"
#include "help/HelpPage.hpp"
#include "help/HelpTurns.hpp"
#include "help/TurnOrder.hpp"

#include <string>


class TurnGuide {
private:
  static const std::string COMMANDS;

  const HelpPage    _page;
  const Room        _room;
  const std::string _demo;
  const HelpTurns   _turns;
  const TurnOrder   _order;
  int               _current;

  HelpTurns turnsOfTheRoom() const;

  bool hasSeveralAltos() const;

  int turnOf(int machine) const;

public:
  TurnGuide(const RunFolder* help, const Room& room, const std::string& demo);

  TurnGuide(const RunFolder* help, const Room& room, const std::string& demo, const std::string& snapshotFile);

  bool has(int turn) const;

  bool guides(int machine) const;

  int current() const;

  int machineOf(int turn) const;

  void goTo(int turn);

  std::string title(int machine) const;

  std::string steps(int machine) const;

  std::string moreCommands(int machine) const;

};


#endif
