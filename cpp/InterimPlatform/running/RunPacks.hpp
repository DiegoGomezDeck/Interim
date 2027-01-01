#ifndef RunPacks_hpp
#define RunPacks_hpp

#include "Run.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFiles.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <string>
#include <vector>


class RunPacks {
private:
  DiskPackFile*    _pack0;
  DiskPackFile*    _pack1;
  TridentPackFiles _tridentPacks;

  explicit RunPacks(const std::vector<std::string>& tridents);

  static void load(InterimSession* session, DiskUnit unit, DiskPackFile* pack);

  static void save(DiskUnit unit, const DiskPackFile* pack, MachineSnapshot* snapshot);

  void loadTridentPacksInto(InterimSession* session) const;

public:
  RunPacks(const Run& run, const std::string& restricted);

  explicit RunPacks(const MachineSnapshot& snapshot);

  ~RunPacks();

  RunPacks(const RunPacks&) = delete;

  RunPacks& operator=(const RunPacks&) = delete;

  void loadInto(InterimSession* session) const;

  void change(DiskUnit unit, const std::string& path, InterimSession* session);

  void saveIn(MachineSnapshot* snapshot) const;

  const DiskPackFile* pack(DiskUnit unit) const;

  const TridentPackFile* tridentPack(int drive) const;

};


#endif
