#ifndef EncyclopediaChecks_hpp
#define EncyclopediaChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"

#include <map>
#include <memory>
#include <string>


class EncyclopediaChecks {
private:
  static const std::string HAS_A_TITLE;
  static const std::string SHOWN;
  static const std::string PICTURES_ARE_LOADED;
  static const std::string STORIES_ON_THE_CARDS;
  static const std::string FILTERED;
  static const std::string STORY_IN_THE_DESCRIPTION;
  static const std::string STORY_IN_THE_HEADER;
  static const std::string LOOK;
  static const std::string EXPECTED_LOOK;
  static const std::string LIST;
  static const std::string PYGMALION;
  static const std::string PEOPLE;
  static const std::map<std::string, std::string> PAGES_OF_PERSONS;

  const BrowserTests& _tests;

  std::unique_ptr<Page> open(const std::string& address, const Device& device = Device::window(1280, 800)) const;

  static void checkNoPageErrors(Report& report, const Page& page);

  void testTheLobbyLeadsToTheEncyclopediaAndBack(Report& report) const;

  void testAPhoneHasTheEncyclopediaInTheHeaderOfTheLobby(Report& report) const;

  void testAnEntryShowsItsStoryWithItsPictures(Report& report) const;

  void testThePageOfThePeopleOffersNoDemoInItsHeader(Report& report) const;
  void testThePageOfAPersonShowsTheScreensOfTheirDemos(Report& report) const;

  void testThePagesAreBlackAndWhiteOnBeigeWithALightBlueTab(Report& report) const;

  void testAnEntryNobodyWroteIsTheList(Report& report) const;

  void testTheCardOfADemoWithAnEntryLeadsToItsStory(Report& report) const;

  void testTheHelpOfADemoWithAnEntryLeadsToItsStory(Report& report) const;

  void testTheHeaderOfADemoLeadsToItsStoryOnlyWhenItHasOne(Report& report) const;

public:
  explicit EncyclopediaChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
