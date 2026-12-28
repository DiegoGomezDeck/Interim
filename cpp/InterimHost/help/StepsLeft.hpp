#ifndef StepsLeft_hpp
#define StepsLeft_hpp

#include "help/TextScanner.hpp"

#include <string>


class StepsLeft {
private:
  static const std::string SKIPPED;
  static const std::string ONLY;
  static const std::string STEP;
  static const std::string STEP_END;
  static const std::string STEPS_END;
  static const std::string TURN;
  static const std::string TURN_LEFT;
  static const std::string NO_STEPS;
  static const std::string COMMAND;
  static const std::string SKIPPED_COMMAND;
  static const std::string SKIPPED_STEPS;
  static const std::string WHOLE_HELP;
  static const std::string FOLD_END;
  static const std::string EXTENSION;

  const std::string _snapshot;
  const bool        _isKnown;
  TextScanner       _scanner;
  bool              _isInTheSteps;
  std::string       _html;
  std::string       _skipped;

  void addNext();

  void addUnlessSkipped();

  void addIfOfThisStart();

  void addEndOfTheSteps();

  void closeTheStepsLeft();

  void addTurnOfThisStart();

  std::string takeStep();

  bool isOfThisStart(const std::string& snapshots) const;

  static std::string nameOf(const std::string& snapshotFile);

  static bool isKnown(const std::string& fragment, const std::string& snapshot);

  static bool lists(const std::string& snapshots, const std::string& snapshot);

  static std::string onlyToRead(const std::string& step);

public:
  StepsLeft(const std::string& fragment, const std::string& snapshotFile);

  std::string fragment();

};


#endif
