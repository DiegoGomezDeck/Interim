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
#include "snapshots/MachineHardware.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <memory>
#include <string>


class RunSession {
private:
  const MachineHardware                 _hardware;
  const KeptPROMs                       _proms;
  const std::unique_ptr<const RunPacks> _packs;
  InterimSession                        _session;

  RunSession(const Run& run, const KeptPROMs& proms, std::unique_ptr<const RunPacks> packs, InterimSessionHost* host);

public:
  RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host);

  RunSession(const Run& run, const PROMImages* proms, const MachineSnapshot& snapshot, InterimSessionHost* host);

  RunSession(const RunSession&) = delete;

  RunSession& operator=(const RunSession&) = delete;

  InterimSession* session();

  const InterimSession* session() const;

  const DiskPackFile* pack(DiskUnit unit) const;

  const TridentPackFile* tridentPack(int drive) const;

  MachineSnapshot snapshot() const;

};


#endif
