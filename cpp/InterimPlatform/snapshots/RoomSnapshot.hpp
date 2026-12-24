#ifndef RoomSnapshot_hpp
#define RoomSnapshot_hpp

#include "Room.hpp"
#include "help/SnapshotNotes.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "snapshots/RoomFile.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>


class RoomSnapshot {
private:
  std::vector<MachineSnapshot> _machines;
  std::optional<RoomFile>      _roomFile;
  SnapshotNotes                _notes;

  static std::string nameOf(size_t machine);

  static std::string countOf(int machines);

  static std::optional<RoomFile> roomFileIn(const NamedBlocks& blocks);

  static SnapshotNotes notesIn(const NamedBlocks& blocks);

  static std::string textIn(const NamedBlocks& blocks, const std::string& name);

  static std::string textOf(const std::vector<unsigned char>& block);

  static std::vector<unsigned char> blockOf(const std::string& text);

  static std::vector<unsigned char> checksumOf(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> blocksIn(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> bytesOf(const std::string& path);

  bool opensInItsOwnRoom() const;

  Room atTheSavedAddress(const Room& room) const;

  bool isOnlyOneOnItsAddress(size_t machine) const;

  std::string machineToldApart(size_t machine) const;

public:
  explicit RoomSnapshot(const std::vector<MachineSnapshot>& machines);

  explicit RoomSnapshot(const std::vector<unsigned char>& bytes);

  explicit RoomSnapshot(const std::string& path);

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

  std::vector<std::unique_ptr<FrameBuffer>> screens() const;

  bool hasPROMs() const;

  void requirePROMs(const PROMImages& installed) const;

  std::string refusalFor(const Room& room) const;

  const std::vector<MachineSnapshot>& machinesFor(const Room& room) const;

};


#endif
