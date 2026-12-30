#ifndef RoomWithOwnROMs_hpp
#define RoomWithOwnROMs_hpp

#include "App.hpp"
#include "Page.hpp"
#include "TestBuild.hpp"

#include <string>
#include <vector>


class RoomWithOwnROMs {
private:
  static const std::string ROOM_FILE;
  static const std::string ROOM;
  static const std::string ONE_FOLDER;
  static const std::string OTHER_FOLDER;
  static const int         MICROCODE_PROM_BYTES = 1024;
  static const int         OTHER_PROM_BYTES     = 256;

  static App::Routes room();

  static void addROMs(App::Routes* routes, const std::string& folder);

  static std::vector<std::string> filesOf(const std::string& folder);

  static int bytesOf(const std::string& prom);

public:
  static const std::string QUERY;

  static App::Routes served();

  static App::Routes servedROMs();

  static App::Routes servedAsTheOnlyDemo(const TestBuild& build);

  static App::Routes withATruncatedOtherROM();

  static App::Routes withoutTheOtherROMs();

  static std::vector<std::string> files();

  static std::vector<std::string> romsFetchedBy(const Page& page);

};


#endif
