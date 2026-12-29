#include "RunSession.hpp"

#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"

#include <utility>


RunSession::RunSession(const Run& run, const KeptPROMs& proms, std::unique_ptr<const RunPacks> packs, InterimSessionHost* host) :
  _hardware(run),
  _proms(proms),
  _packs(std::move(packs)),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), _hardware.boards(), host)
{
  _packs->loadInto(&_session);
  if (run.playsAudioDAC()) {
    _session.plugAudioDAC();
  }
  if (run.hasLoudspeaker()) {
    _session.plugLoudspeaker();
  }
  if (run.printsOnHyType()) {
    _session.plugHyTypePrinter();
  }
}

RunSession::RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host) :
  RunSession(run, KeptPROMs(SystemName::named(run.systemName()), *proms), std::make_unique<const RunPacks>(run, restricted), host)
{
  if (!run.startsByItself()) {
    _session.powerOff();
  }
}

RunSession::RunSession(const Run& run, const PROMImages* proms, const MachineSnapshot& snapshot, InterimSessionHost* host) :
  RunSession(run, snapshot.promsOr(*proms), std::make_unique<const RunPacks>(snapshot), host)
{
  snapshot.restore(&_session);
}

InterimSession* RunSession::session() {
  return &_session;
}

const InterimSession* RunSession::session() const {
  return &_session;
}

const DiskPackFile* RunSession::pack(DiskUnit unit) const {
  return _packs->pack(unit);
}

const TridentPackFile* RunSession::tridentPack(int drive) const {
  return _packs->tridentPack(drive);
}

MachineSnapshot RunSession::snapshot() const {
  MachineSnapshot snapshot(_hardware, _session);
  _packs->saveIn(&snapshot);
  snapshot.addPROMs(_proms);
  return snapshot;
}
