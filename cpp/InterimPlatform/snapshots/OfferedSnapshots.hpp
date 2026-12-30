#ifndef OfferedSnapshots_hpp
#define OfferedSnapshots_hpp

#include "NamedSnapshot.hpp"
#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "files/InstalledPROMs.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <memory>
#include <string>
#include <vector>


class OfferedSnapshots {
private:
  const Room                       _room;
  const std::string                _restricted;
  const OriginalPacks              _packs;
  const InstalledPROMs             _proms;
  const std::vector<NamedSnapshot> _snapshots;
  std::vector<std::string>         _refusals;

public:
  OfferedSnapshots(const Room& room, const std::string& restricted, const OriginalPacks& packs, const InstalledPROMs& proms, const ResourceFiles* files);

  int size() const;

  const NamedSnapshot& snapshot(int index) const;

  std::string file(int index) const;

  bool isRefused(int index) const;

  const std::string& refusal(int index) const;

  std::unique_ptr<RoomSnapshot> open(int index);

};


#endif
