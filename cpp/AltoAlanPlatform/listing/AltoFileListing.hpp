#ifndef AltoFileListing_hpp
#define AltoFileListing_hpp

#include "filesystem/AltoFile.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "filesystem/AltoTime.hpp"
#include "filesystem/LeaderPage.hpp"

#include <ostream>
#include <string>


class AltoFileListing {
private:
  static std::string nameOf(const LeaderPage& leader);

  static std::string iso8601Of(const AltoTime& time);

  static std::string line(const AltoFile& file);

public:
  static void write(const AltoFileSystem& fileSystem, std::ostream& out);

};


#endif
