#ifndef AltoViewerChecks_hpp
#define AltoViewerChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Route.hpp"

#include <memory>
#include <string>


class AltoViewerChecks {
private:
  static const std::string ADDRESS;
  static const std::string TEXTURES;
  static const std::string COLORS;
  static const std::string ALTO;
  static const std::string DOVER;
  static const std::string DOUBT;
  static const std::string SHOWS;
  static const std::string TELLS;
  static const std::string PRESSED;
  static const std::string LAYOUT;

  const BrowserTests& _tests;

  std::shared_ptr<Route> viewerPage() const;

  std::unique_ptr<Page> open(const std::shared_ptr<Route>& textures, const std::shared_ptr<Route>& colors, const Device& device = Device::window(1280, 800), const std::string& address = ADDRESS) const;

  static std::shared_ptr<Route> compressed(const std::string& model);

  static bool shows(const Page& page, const std::string& model);

  static bool tells(const Page& page, const std::string& status);

  void testTheModelWithTexturesOpensFirst(Report& report) const;

  void testAButtonChangesTheModel(Report& report) const;

  void testEachMachineHasItsModel(Report& report) const;

  void testAnAddressOpensItsMachine(Report& report) const;

  void testThePageSaysWhatIsNotKnown(Report& report) const;

  void testTheLastButtonPressedWins(Report& report) const;

  void testAModelThatDoesNotLoadIsTold(Report& report) const;

  void testThePageFitsAPhone(Report& report) const;

public:
  explicit AltoViewerChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
