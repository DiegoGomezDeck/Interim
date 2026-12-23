#ifndef ReferenceSnapshot_hpp
#define ReferenceSnapshot_hpp

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/ReferenceSnapshotBytes.hpp"
#include "files/Inflater.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <zlib.h>


class ReferenceSnapshot {
private:
  static const int SAVED_CYCLES = 150000;
  static const int LATER_CYCLES = 120000;
  static const int PACK_BYTES   = 203 * 24 * 534;
  static const int PATTERN_STEP = 99991;
  static const int HEX_RADIX    = 16;

  static std::string folder() {
    return (std::filesystem::temp_directory_path() / "InterimTests-ReferenceSnapshot").string();
  }

  static void savePack() {
    std::filesystem::create_directories(folder());
    std::vector<char> image((size_t) PACK_BYTES);
    for (size_t byte = 0; byte < image.size(); byte += PATTERN_STEP) {
      image[byte] = (char) byte;
    }
    std::ofstream(folder() + "/reference.dsk", std::ios::binary).write(image.data(), (std::streamsize) image.size());
  }

  static std::string goneOn(const MachineSnapshot& saved) {
    const PROMImagesFake proms = AltoIIPROMImagesFake::running();
    std::ostringstream   out;
    MillisClockFake      clock;
    ConsoleSessionHost   host(&clock, out);
    RunSession           session(file().room().machine(0).run(), &proms, saved, &host);
    session.session()->machine()->run(LATER_CYCLES);
    return contentOf(RoomSnapshot({ session.snapshot() }));
  }

public:
  static constexpr const char* CONTENT = "hardware 518 b8c84778\nstate 891556 db7b659e\ndrive 0 2601648 c6df0ee9\n";

  static RoomFile file() {
    return RoomFile("rooms/reference.json", R"json({"name": "Reference", "machines": [{"label": "Alto", "hostAddress": "123", "controlRAM": "1K", "drive0": "reference.dsk"}]})json");
  }

  static RoomSnapshot savedHere() {
    const PROMImagesFake proms = AltoIIPROMImagesFake::running();
    std::ostringstream   out;
    MillisClockFake      clock;
    ConsoleSessionHost   host(&clock, out);
    savePack();
    RunSession session(file().room().machine(0).run(), &proms, folder(), &host);
    std::filesystem::remove_all(folder());
    session.session()->machine()->run(SAVED_CYCLES);
    return RoomSnapshot({ session.snapshot() }).withRoomFile(file());
  }

  static RoomSnapshot savedByNative() {
    const std::string          hex(ReferenceSnapshotBytes::HEX);
    std::vector<unsigned char> bytes;
    for (size_t digit = 0; digit < hex.size(); digit += 2) {
      bytes.push_back((unsigned char) std::stoi(hex.substr(digit, 2), nullptr, HEX_RADIX));
    }
    return RoomSnapshot(bytes);
  }

  static std::string contentOf(const RoomSnapshot& snapshot) {
    std::ostringstream content;
    const NamedBlocks  blocks(snapshot.machinesFor(file().room())[0].bytes());
    for (const std::string& name : { "hardware", "state", "drive 0" }) {
      const std::vector<unsigned char> bytes = Inflater::inflated(blocks.at(name));
      content << name << " " << bytes.size() << " " << std::hex << crc32(0, bytes.data(), (unsigned int) bytes.size()) << std::dec << "\n";
    }
    return content.str();
  }

  static std::string goneOnFrom(const RoomSnapshot& snapshot) {
    return goneOn(snapshot.machinesFor(file().room())[0]);
  }

};


#endif
