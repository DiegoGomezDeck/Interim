#ifndef EntranceChecks_hpp
#define EntranceChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "Page.hpp"
#include "Report.hpp"

#include <memory>
#include <string>
#include <vector>


class EntranceChecks {
private:
  static const std::string              LOBBY;
  static const std::string              ENTER;
  static const std::string              IS_READY;
  static const std::string              IS_OPEN;
  static const std::string              IS_GONE;
  static const std::string              SHOWN;
  static const std::string              FITS;
  static const std::string              BLOCK_THE_STORAGE;
  static const std::vector<std::string> ADDRESSES;

  const BrowserTests& _tests;

  std::unique_ptr<Page> openPublic(const std::string& address, const Device& device = Device::window(1280, 800), const App::Routes& routes = {}) const;

  std::unique_ptr<Page> newPublicPage(const Device& device, const App::Routes& routes = {}) const;

  static bool isAsked(const Page& page);

  static void enter(const Page& page);

  static void checkNoPageErrors(Report& report, const Page& page);

  void testEveryPublicPageAsksFirst(Report& report) const;

  void testAVisitorEntersOnlyOnce(Report& report) const;

  void testARoomFetchesNothingToRunBeforeTheVisitorEnters(Report& report) const;

  void testOnlyItsButtonOpensTheWay(Report& report) const;

  void testAVisitorWhoseBrowserKeepsNothingEntersToo(Report& report) const;

  void testFitsInEveryWindow(Report& report) const;

  void testSaysItWhenItsTextDoesNotCome(Report& report) const;

  void testACopyThatIsNotPublicAsksNothing(Report& report) const;

public:
  explicit EntranceChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
