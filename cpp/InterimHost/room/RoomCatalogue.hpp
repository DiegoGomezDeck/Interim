#ifndef RoomCatalogue_hpp
#define RoomCatalogue_hpp

#include "Room.hpp"
#include "RunCatalogue.hpp"
#include "RunFolder.hpp"

#include <string>
#include <vector>


class RoomCatalogue {
private:
  std::vector<std::string> _files;
  std::vector<Room>        _rooms;
  std::vector<std::string> _problems;

  void addAll(const RunFolder* folder, const RunCatalogue* runs);

  void add(const RunFolder* folder, const std::string& file, const RunCatalogue* runs);

public:
  RoomCatalogue(const RunFolder* folder, const RunCatalogue* runs);

  int size() const;

  const std::string& file(int index) const;

  const Room& room(int index) const;

  const std::vector<std::string>& problems() const;

};


#endif
