#ifndef MachineHardware_hpp
#define MachineHardware_hpp

#include "Run.hpp"
#include "disk/PackGeometry.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoBoards.hpp"
#include "trident/TridentController.hpp"

#include <string>
#include <vector>


class MachineHardware {
private:
  static const int DIABLO_DRIVES  = 2;
  static const int TRIDENT_DRIVES = TridentController::DRIVES;

  std::string              _systemName;
  std::string              _controlRAM;
  int                      _hostAddress;
  AltoBoards               _boards;
  std::vector<std::string> _diabloPacks;
  std::vector<std::string> _tridentPacks;

  static std::string diabloPackOf(const std::string& image);

  static std::string tridentPackOf(const std::string& source);

  static std::string packIn(const std::string& drive, const std::string& pack);

  std::vector<std::string> features() const;

public:
  explicit MachineHardware(const Run& run);

  explicit MachineHardware(SnapshotReader* reader);

  void saveTo(SnapshotWriter* writer) const;

  const std::string& systemName() const;

  std::string hostAddress() const;

  const AltoBoards& boards() const;

  const PackGeometry& tridentGeometry(int drive) const;

  std::string differenceFrom(const MachineHardware& room) const;

};


#endif
