#ifndef OriginalPacks_hpp
#define OriginalPacks_hpp

#include "Room.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "snapshots/PackChanges.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <string>
#include <vector>


class OriginalPacks {
private:
  const std::string _restricted;

  static std::string fileOf(const Run& run, DiskUnit unit);

  static bool isHere(const std::string& source);

  static std::string nameOf(const std::string& source);

  static void requireHere(const std::string& source);

  static void change(PackImage* original, const PackChanges& changes, const std::string& source);

  std::string sourceOf(const Run& run, DiskUnit unit) const;

  void takeOutOf(MachineSnapshot* machine, const Run& run) const;

  void putBackIn(MachineSnapshot* machine, const Run& run) const;

public:
  explicit OriginalPacks(const std::string& restricted);

  static std::vector<std::string> neededBy(const RoomSnapshot& snapshot, const Room& room);

  RoomSnapshot takenOutOf(const RoomSnapshot& snapshot, const Room& room) const;

  RoomSnapshot putBackIn(const RoomSnapshot& snapshot, const Room& today) const;

};


#endif
