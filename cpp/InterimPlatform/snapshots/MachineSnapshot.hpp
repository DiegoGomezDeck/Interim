#ifndef MachineSnapshot_hpp
#define MachineSnapshot_hpp

#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFile.hpp"
#include "session/InterimSession.hpp"
#include "session/PrintTray.hpp"
#include "snapshots/KeptPROMs.hpp"
#include "snapshots/MachineHardware.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "snapshots/PackChanges.hpp"

#include <memory>
#include <string>
#include <vector>


class MachineSnapshot {
private:
  NamedBlocks     _blocks;
  MachineHardware _hardware;

  static MachineHardware hardwareIn(const NamedBlocks& blocks);

  static std::string nameOf(DiskUnit unit);

  static std::string nameOfTrident(int drive);

  static std::string changesOf(const std::string& pack);

  static std::string nameOfSheet(int page);

  void addSheets(const PrintTray& tray);

  void putBackSheets(InterimSession* session) const;

  void addChanges(const std::string& pack, const PackChanges& changes);

  std::unique_ptr<PackChanges> changesIn(const std::string& pack) const;

public:
  MachineSnapshot(const MachineHardware& hardware, const InterimSession& session);

  explicit MachineSnapshot(const std::vector<unsigned char>& bytes);

  void addPack(DiskUnit unit, const DiskPackFile& pack);

  void addTridentPack(int drive, const TridentPackFile& pack);

  void keepOnlyChangesOf(DiskUnit unit, const DiskPackFile& original);

  void keepOnlyChangesOfTrident(int drive, const TridentPackFile& original);

  std::unique_ptr<PackChanges> changesOf(DiskUnit unit) const;

  std::unique_ptr<PackChanges> changesOfTrident(int drive) const;

  void addPROMs(const KeptPROMs& proms);

  void removePROMs();

  bool hasPROMs() const;

  KeptPROMs promsOr(const PROMImages& installed) const;

  const MachineHardware& hardware() const;

  std::unique_ptr<DiskPackFile> pack(DiskUnit unit) const;

  std::unique_ptr<TridentPackFile> tridentPack(int drive) const;

  std::unique_ptr<FrameBuffer> screen() const;

  void restore(InterimSession* session) const;

  std::vector<unsigned char> bytes() const;

};


#endif
