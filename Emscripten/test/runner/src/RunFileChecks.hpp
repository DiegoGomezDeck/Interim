#ifndef RunFileChecks_hpp
#define RunFileChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "CommittedFiles.hpp"
#include "Report.hpp"

#include <string>
#include <vector>


class RunFileChecks {
public:
  static const std::string                                       MASTSTLK_COMMAND;
  static const std::string                                       MOUSE_HELP;

  struct Smalltalk80 {
    std::string file;
    std::string pack;
    std::string command;
  };

  static const std::vector<Smalltalk80>                          SMALLTALK_80_RUNS;

private:
  static const std::vector<std::string>                          BRAVO_X_HELP;
  static const std::vector<std::pair<std::string, std::string>>  BRAVO_X_RUNS;
  static const std::string                                       BRAVO_HELP;
  static const std::vector<std::string>                          BRAVO_RUNS;
  static const std::vector<std::string>                          SMALLTALK_76_RUNS;
  static const std::vector<std::string>                          MUSIC_TYPED;
  static const std::vector<std::string>                          ANIMATION_TYPED;
  static const std::vector<std::string>                          ANIMATION_KEYS;

  const CommittedFiles _runs;

  void testCommittedFilesSayWhatTheyAreAndWhatToDo(Report& report) const;

  void testTheMusicRunIsAnAltoIAndSaysWhatToType(Report& report) const;

  void testTheAnimationRunIsAnAltoIAndSaysWhatToType(Report& report) const;

  void testCommittedFilesMarkTheirCommands(Report& report) const;

  static bool includes(const JSON& text, const std::string& part);

  static std::string joined(const std::vector<std::string>& texts);

  static JSON strings(const std::vector<std::string>& texts);

  static std::vector<std::string> missedIn(const JSON& help, const std::vector<std::string>& texts);

  static std::vector<std::string> smalltalk80Files();

  static std::string commandOf(const std::string& file);

public:
  explicit RunFileChecks(const BrowserTests& tests);

  void addTheAltoIRunsTo(CheckList& checks) const;

  void addTo(CheckList& checks) const;

};


#endif
