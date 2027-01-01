#ifndef RoomFile_hpp
#define RoomFile_hpp

#include "Room.hpp"

#include <string>


class RoomFile {
private:
  std::string _demo;
  std::string _json;

  static std::string folderOf(const std::string& path);

  static std::string nameIn(const std::string& path);

  static bool isAName(const std::string& part);

public:
  RoomFile(const std::string& demo, const std::string& json);

  static RoomFile at(const std::string& path, const std::string& json);

  const std::string& demo() const;

  const std::string& json() const;

  bool isReadable() const;

  Room room() const;

  RoomFile withSetup(const SetupValues& setup) const;

};


#endif
