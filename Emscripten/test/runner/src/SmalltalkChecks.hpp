#ifndef SmalltalkChecks_hpp
#define SmalltalkChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class SmalltalkChecks {
private:
  struct Smalltalk80 {
    std::string file;
    std::string pack;
    std::string command;
    long long   cycle;
    std::string screenshot;
  };

  static const std::string              MASTSTLK_COMMAND;
  static const long long                ST80_CYCLE          = 230000000;
  static const std::vector<Smalltalk80> SMALLTALK_80_RUNS;
  static const int                      ST80_TIMEOUT_MILLIS = 600000;
  static const App::Rows                BELOW_SMALLTALK_80;
  static const std::string              SMALLTALK_80_STATE;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppRunsSmalltalk80WithThe3KControlRAM(Report& report) const;

  void testAppRunsSmalltalk80OfTheRun(Report& report, const Smalltalk80& smalltalk80) const;

  static JSON loadSmalltalk80(const App& app, const std::string& command, long long cycle);

public:
  explicit SmalltalkChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

  static bool doesNotRunSmalltalk80(const JSON& loaded);

};


#endif
