#ifndef HelpTurns_hpp
#define HelpTurns_hpp

#include "help/TurnOrder.hpp"

#include <string>
#include <vector>


class HelpTurns {
private:
  struct Turn {
    size_t      machine;
    std::string sentence;
    std::string steps;

    Turn(size_t turnMachine, const std::string& turnSentence, const std::string& turnSteps);

  };

  static const std::string STEP;
  static const std::string SENTENCE;
  static const std::string SENTENCE_END;
  static const std::string STEPS;
  static const std::string STEPS_END;
  static const std::string DONE;
  static const std::string DONE_END;
  static const std::string STEPS_TITLE;

  const std::vector<std::string> _labels;
  const bool                     _isToldWhole;
  std::string                    _before;
  std::vector<Turn>              _turns;
  std::string                    _after;
  const std::string              _done;

  void addTheStepsOfTheOnlyAlto(const std::string& steps);

  void add(const std::string& step);

  static std::string doneIn(const std::string& fragment);

  std::string labelOf(size_t machine) const;

  std::string buttonOf(int turn, const std::string& kind, const std::string& prefix) const;

  std::string withCommands(const std::string& fragment) const;

public:
  HelpTurns(const std::string& fragment, const std::vector<std::string>& labels);

  int size() const;

  int machineOf(int turn) const;

  TurnOrder order() const;

  std::string titleOf(int turn) const;

  std::string room() const;

  std::string whole() const;

  std::string inTheCards() const;

  std::string stepsOf(int turn) const;

};


#endif
