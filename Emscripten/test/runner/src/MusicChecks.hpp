#ifndef MusicChecks_hpp
#define MusicChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "CommittedFiles.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class MusicChecks {
private:
  struct Step {
    long long                cycle;
    std::string              shifted;
    std::vector<std::string> keys;
  };

  static const std::vector<std::string> MUSIC_TYPED;
  static const long long                MUSIC_SILENCE_CYCLE  = 520000000;
  static const int                      MUSIC_TIMEOUT_MILLIS = 600000;

  const BrowserTests&  _tests;
  const Resources      _resources;
  const CommittedFiles _runs;

  void testAppPlaysTheMusicRunAsItsHelpSays(Report& report) const;

  void testRoomPageHearsTheFocusedAltoOnly(Report& report) const;

  static std::vector<Step> musicSteps();

  static std::vector<std::string> keysEndingInLF(const std::string& command);

  static void typeTheStep(const Page& page, const Step& step);

public:
  explicit MusicChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
