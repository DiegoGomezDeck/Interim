#ifndef RunSession_hpp
#define RunSession_hpp

#include "Run.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "running/RunPacks.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "snapshots/KeptPROMs.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <string>


class RunSession {
private:
  const Run       _run;
  std::string     _drive0;
  std::string     _drive1;
  const KeptPROMs _proms;
  RunPacks        _packs;
  InterimSession  _session;

  void fit(const Run& run);

public:
  RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host);

  RunSession(const Run& run, const PROMImages* proms, const MachineSnapshot& snapshot, InterimSessionHost* host);

  RunSession(const RunSession&) = delete;

  RunSession& operator=(const RunSession&) = delete;

  InterimSession* session();

#ifdef C_CODE
  const InterimSession* session() const;
#endif

  void changePack(DiskUnit unit, const std::string& path);

  const DiskPackFile* pack(DiskUnit unit) const;

  const TridentPackFile* tridentPack(int drive) const;

  MachineSnapshot snapshot() const;

};


#endif
