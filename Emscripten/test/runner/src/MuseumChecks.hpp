#ifndef MuseumChecks_hpp
#define MuseumChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "Page.hpp"
#include "Report.hpp"

#include <memory>
#include <string>


class MuseumChecks {
private:
  static const std::string ADDRESS;
  static const std::string IS_SHOWN;
  static const std::string IS_THE_LOBBY;
  static const std::string PICTURES_ARE_LOADED;
  static const std::string SHOWN;

  const BrowserTests& _tests;

  std::unique_ptr<Page> open(const std::string& address, const std::string& ready, const Device& device = Device::window(1280, 800)) const;

  static void checkNoPageErrors(Report& report, const Page& page);

  void testTheLobbyLeadsToTheMuseumAndBack(Report& report) const;

  void testTheTextAboutInterimLeadsToTheMuseum(Report& report) const;

  void testTheMuseumShowsItsPiecesWithTheirPictures(Report& report) const;

  void testTheMuseumLeadsToTheEncyclopedia(Report& report) const;

public:
  explicit MuseumChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
