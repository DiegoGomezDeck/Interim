#ifndef RoomSnapshot_hpp
#define RoomSnapshot_hpp

#include "Room.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <memory>
#include <string>
#include <vector>


class RoomSnapshot {
private:
  std::vector<MachineSnapshot> _machines;

  static std::string nameOf(size_t machine);

  static std::string countOf(int machines);

  static std::vector<unsigned char> checksumOf(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> blocksIn(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> bytesOf(const std::string& path);

  bool isOnlyOneOnItsAddress(size_t machine) const;

  std::string machineToldApart(size_t machine) const;

public:
  explicit RoomSnapshot(const std::vector<MachineSnapshot>& machines);

  explicit RoomSnapshot(const std::vector<unsigned char>& bytes);

  explicit RoomSnapshot(const std::string& path);

  std::vector<unsigned char> bytes() const;

  void writeTo(const std::string& path) const;

  std::vector<std::unique_ptr<FrameBuffer>> screens() const;

  std::string refusalFor(const Room& room) const;

  const std::vector<MachineSnapshot>& machinesFor(const Room& room) const;

};


#endif
