#include "RunSession.hpp"

#include "session/RunAssembly.hpp"
#include "session/SystemName.hpp"
#include "snapshots/MachineHardware.hpp"


RunSession::RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host) :
  _run(run),
  _drive0(run.drive0()),
  _drive1(run.drive1()),
  _proms(SystemName::named(run.systemName()), *proms),
  _packs(run, restricted),
  _session(RunAssembly::sessionOf(run, &_proms, host))
{
  fit(run);
  RunAssembly::startFromScratch(run, &_session);
}

RunSession::RunSession(const Run& run, const PROMImages* proms, const MachineSnapshot& snapshot, InterimSessionHost* host) :
  _run(run),
  _drive0(run.drive0()),
  _drive1(run.drive1()),
  _proms(snapshot.promsOr(*proms)),
  _packs(snapshot),
  _session(RunAssembly::sessionOf(run, &_proms, host))
{
  fit(run);
  snapshot.restore(&_session);
}

void RunSession::fit(const Run& run) {
  _packs.loadInto(&_session);
  RunAssembly::plugDevicesOf(run, &_session);
  RunAssembly::holdBootKeysOf(run, &_session);
}

InterimSession* RunSession::session() {
  return &_session;
}

#ifdef C_CODE
const InterimSession* RunSession::session() const {
  return &_session;
}
#endif

void RunSession::changePack(DiskUnit unit, const std::string& path) {
  _packs.change(unit, path, &_session);
  if (unit == DiskUnit::DP0) {
    _drive0 = path;
  }
  else {
    _drive1 = path;
  }
}

const DiskPackFile* RunSession::pack(DiskUnit unit) const {
  return _packs.pack(unit);
}

const TridentPackFile* RunSession::tridentPack(int drive) const {
  return _packs.tridentPack(drive);
}

MachineSnapshot RunSession::snapshot() const {
  MachineSnapshot snapshot(MachineHardware(_run.withPacks(_drive0, _drive1)), _session);
  _packs.saveIn(&snapshot);
  snapshot.addPROMs(_proms);
  return snapshot;
}
