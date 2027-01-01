#include "RunSession.hpp"

#include "session/RunAssembly.hpp"
#include "session/SystemName.hpp"


RunSession::RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host) :
  _hardware(run),
  _proms(SystemName::named(run.systemName()), *proms),
  _packs(run, restricted),
  _session(RunAssembly::sessionOf(run, &_proms, host))
{
  fit(run);
  RunAssembly::startFromScratch(run, &_session);
}

RunSession::RunSession(const Run& run, const PROMImages* proms, const MachineSnapshot& snapshot, InterimSessionHost* host) :
  _hardware(run),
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

const DiskPackFile* RunSession::pack(DiskUnit unit) const {
  return _packs.pack(unit);
}

const TridentPackFile* RunSession::tridentPack(int drive) const {
  return _packs.tridentPack(drive);
}

MachineSnapshot RunSession::snapshot() const {
  MachineSnapshot snapshot(_hardware, _session);
  _packs.saveIn(&snapshot);
  snapshot.addPROMs(_proms);
  return snapshot;
}
