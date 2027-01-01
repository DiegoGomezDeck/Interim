#ifndef Room_hpp
#define Room_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "TestBuild.hpp"

#include <memory>
#include <string>


class Room {
public:
  static const std::string ROOM_PAGE;
  static const Device      WINDOW;
  static const std::string MUSIC_XMSMALL_ROOM;
  static const std::string TWO_STATIONS_ROOM;
  static const std::string XMSMALL_RUN;
  static const int         RUNNING_MILLIS = 3000;

private:
  static const std::string SCREEN_BOXES;
  static const std::string CYCLES;
  static const std::string MUSIC_XMSMALL_FILE;

  std::unique_ptr<Page> _page;

  static JSON labelled(const std::string& label, JSON run);

public:
  Room(const BrowserTests& tests, const std::string& query = MUSIC_XMSMALL_ROOM, const App::Routes& routes = {}, const App::InitScripts& initScripts = {}, const Device& device = WINDOW);

  Page& page() const;

  JSON statusOnceSettled() const;

  JSON screenBoxes() const;

  JSON cycles() const;

  bool runsAtOnePaceAfter(const JSON& cycles) const;

  void openSetup() const;

  void closeSetup() const;

  void clickTheMiddleOf(const JSON& box) const;

  void saveTheScreenOf(int machine, const std::string& file) const;

  void saveThePage(const std::string& file) const;

  void checkNoPageErrors(Report& report) const;

  static JSON musicAndXmsmall(const TestBuild& build);

  static std::string screenOf(int machine);

  static bool hasItsRuns(const TestBuild& build, const std::string& file);

  static bool skipsWithoutItsResources(Report& report, const Resources& resources, const std::string& what);

};


#endif
