#ifndef MachineSnapshot_hpp
#define MachineSnapshot_hpp

#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "dover/PrintedPage.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFile.hpp"
#include "session/InterimSession.hpp"
#include "session/PrintTray.hpp"
#include "snapshots/KeptPROMs.hpp"
#include "snapshots/MachineHardware.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "snapshots/PackChanges.hpp"

#include <string>
#include <vector>


class MachineSnapshot {
private:
  NamedBlocks     _blocks;
  MachineHardware _hardware;

  static std::vector<unsigned char> savedBy(const MachineHardware& hardware);

  static std::vector<unsigned char> savedBy(const InterimSession& session);

  static std::vector<unsigned char> savedBy(const PrintedPage& sheet);

  static MachineHardware hardwareIn(const NamedBlocks& blocks);

  static std::string nameOf(DiskUnit unit);

  static std::string nameOfTrident(int drive);

  static std::string changesOf(const std::string& pack);

  static std::string nameOfSheet(int page);

  void addSheets(const PrintTray& tray);

  void putBackSheets(InterimSession* session) const;

  static void putBackSheet(const std::vector<unsigned char>& compressed, InterimSession* session);

  void addChanges(const std::string& pack, const PackChanges& changes);

  PackChanges changesIn(const std::string& pack) const;

public:
  MachineSnapshot(const MachineHardware& hardware, const InterimSession& session);

  MachineSnapshot(const MachineSnapshot& that);

  explicit MachineSnapshot(const std::vector<unsigned char>& bytes);

  void addPack(DiskUnit unit, const DiskPackFile& pack);

  void addTridentPack(int drive, const TridentPackFile& pack);

  void keepOnlyChangesOf(DiskUnit unit, const DiskPackFile& original);

  void keepOnlyChangesOfTrident(int drive, const TridentPackFile& original);

  bool hasChangesOf(DiskUnit unit) const;

  bool hasChangesOfTrident(int drive) const;

  PackChanges changesOf(DiskUnit unit) const;

  PackChanges changesOfTrident(int drive) const;

  void addPROMs(const KeptPROMs& proms);

  void removePROMs();

  bool hasPROMs() const;

  KeptPROMs promsOr(const PROMImages& installed) const;

  const MachineHardware& hardware() const;

  bool hasPack(DiskUnit unit) const;

  bool hasTridentPack(int drive) const;

  DiskPackFile* createPack(DiskUnit unit) const;

  TridentPackFile* createTridentPack(int drive) const;

  void restoreScreen(FrameBuffer* screen) const;

  void restore(InterimSession* session) const;

  std::vector<unsigned char> bytes() const;

};


#endif
