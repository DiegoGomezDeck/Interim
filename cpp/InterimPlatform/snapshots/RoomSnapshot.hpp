#ifndef RoomSnapshot_hpp
#define RoomSnapshot_hpp

#include "Room.hpp"
#include "files/InstalledPROMs.hpp"
#include "help/SnapshotNotes.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "snapshots/RoomFile.hpp"

#include <optional>
#include <stddef.h>
#include <string>
#include <vector>


class RoomSnapshot {
private:
  const std::vector<MachineSnapshot> _machines;
  const std::optional<RoomFile>      _roomFile;
  const SnapshotNotes                _notes;

  static std::string nameOf(size_t machine);

  static std::string countOf(int machines);

  static std::optional<RoomFile> roomFileIn(const NamedBlocks& blocks);

  static SnapshotNotes notesIn(const NamedBlocks& blocks);

  static std::string textIn(const NamedBlocks& blocks, const std::string& name);

  static std::vector<MachineSnapshot> machinesIn(const NamedBlocks& blocks);

  static std::vector<unsigned char> checksumOf(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> blocksIn(const std::vector<unsigned char>& bytes);

  explicit RoomSnapshot(const NamedBlocks& blocks);

  RoomSnapshot(const std::vector<MachineSnapshot>& machines, const std::optional<RoomFile>& roomFile, const SnapshotNotes& notes);

  bool opensInItsOwnRoom() const;

  Room atTheSavedAddress(const Room& room) const;

  bool isOnlyOneOnItsAddress(size_t machine) const;

  std::string machineToldApart(size_t machine) const;

public:
  RoomSnapshot(const RoomSnapshot& that);

  explicit RoomSnapshot(const std::vector<MachineSnapshot>& machines);

  explicit RoomSnapshot(const std::string& path);

  static RoomSnapshot from(const std::vector<unsigned char>& bytes);

  static RoomSnapshot ofLanes(const Room& room, const std::vector<RoomSnapshot>& lanes);

  RoomSnapshot withRoomFile(const RoomFile& file) const;

  RoomSnapshot withNotes(const SnapshotNotes& notes) const;

  RoomSnapshot withMachines(const std::vector<MachineSnapshot>& machines) const;

  RoomSnapshot withoutPROMs() const;

  const SnapshotNotes& notes() const;

  const RoomFile& roomFile() const;

  RoomFile roomFileOr(const RoomFile& today) const;

  Room roomOr(const Room& today) const;

  std::vector<unsigned char> bytes() const;

  void writeTo(const std::string& path) const;

  int size() const;

  void restoreScreen(int machine, FrameBuffer* screen) const;

  bool hasPROMs() const;

  void requirePROMs(const Room& today, const InstalledPROMs& installed) const;

  std::string refusalFor(const Room& room) const;

  const std::vector<MachineSnapshot>& machinesFor(const Room& room) const;

};


#endif
