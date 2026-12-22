#ifndef RoomCatalogue_hpp
#define RoomCatalogue_hpp

#include "Room.hpp"
#include "RunFolder.hpp"

#include <string>
#include <vector>


class RoomCatalogue {
private:
  std::vector<std::string> _files;
  std::vector<Room>        _rooms;
  std::vector<std::string> _problems;

  void addAll(const RunFolder* folder);

  void add(const RunFolder* folder, const std::string& file);

public:
  explicit RoomCatalogue(const RunFolder* folder);

  int size() const;

  const std::string& file(int index) const;

  const Room& room(int index) const;

  const std::vector<std::string>& problems() const;

};


#endif
