#include "RunSession.hpp"

#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"


RunSession::RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host) :
  _packs(run, restricted),
  _session(proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), run.hasTridentBoard(), host)
{
  _packs.loadInto(&_session);
  if (run.printsOnDover()) {
    _session.connectDover();
  }
}

InterimSession* RunSession::session() {
  return &_session;
}

const InterimSession* RunSession::session() const {
  return &_session;
}

const DiskPackFile* RunSession::pack(DiskUnit unit) const {
  return _packs.pack(unit);
}

const TridentPackFile* RunSession::tridentPack(int drive) const {
  return _packs.tridentPack(drive);
}
