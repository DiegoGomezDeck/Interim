#ifndef RunFileChecks_hpp
#define RunFileChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "CommittedFiles.hpp"
#include "Report.hpp"

#include <map>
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
  static const std::vector<std::string>                          GAMES_PACK_COMMANDS;
  static const std::vector<std::string>                          ANIMATION_COMMANDS;
  static const std::map<std::string, std::vector<std::string>>   TYPED_COMMANDS;
  static const std::string                                       SHIFT_LF;
  static const size_t                                            COMMITTED_RUN_COUNT = 104;

  const CommittedFiles _runs;

  void testCommittedFilesSayWhatTheyAreAndWhatToDo(Report& report) const;

  void testTheMusicRunIsAnAltoIAndSaysWhatToType(Report& report) const;

  void testTheAnimationRunIsAnAltoIAndSaysWhatToType(Report& report) const;

  void testCommittedFilesMarkTheirCommands(Report& report) const;

  void testCommittedFilesGiveTheCommandsTheirHelpNames(Report& report) const;

  void testCommittedFilesFeatureAFew(Report& report) const;

  void testCommittedFilesNameTheirScreenshots(Report& report) const;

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
