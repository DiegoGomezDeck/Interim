#ifndef IsolationChecks_hpp
#define IsolationChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Page.hpp"
#include "Report.hpp"

#include <memory>
#include <string>


class IsolationChecks {
private:
  static const std::string LOBBY;
  static const std::string ROOM;
  static const std::string WORKER;
  static const std::string HAS_ENTERED;
  static const std::string HAS_A_WORKER;
  static const std::string IS_ISOLATED;
  static const std::string AS_WEBKIT;

  const BrowserTests& _tests;

  std::unique_ptr<Page> newVisitor(const App::Routes& routes) const;

  App::Routes staticHost(const std::string& attribute) const;

  static bool runs(const Page& page);

  static long timesFetched(const Page& page, const std::string& file);

  static JSON seen(const Page& page);

  static JSON expected(bool isIsolated, bool hasThreads, int timesOpened);

  static void checkRoom(Report& report, const std::string& name, const Page& page, const JSON& expected);

  void testALinkToARoomIsolatesItselfOnce(Report& report) const;

  void testTheLobbyIsolatesTheRoomsOpenedFromIt(Report& report) const;

  void testARoomRunsWhereItCannotIsolateItself(Report& report) const;

  void testWebKitGetsNoWorker(Report& report) const;

  void testAPageThatNeedsNoWorkerHasNone(Report& report) const;

public:
  explicit IsolationChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
