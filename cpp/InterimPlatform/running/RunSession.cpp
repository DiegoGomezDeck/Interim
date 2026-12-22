#include "RunSession.hpp"

#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"
#include "system/AltoBoards.hpp"


RunSession::RunSession(const Run& run, const PROMImages* proms, const std::string& restricted, InterimSessionHost* host) :
  _packs(run, restricted),
  _session(proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), AltoBoards(run.hasTridentBoard(), run.printsOnDover()), host)
{
  _packs.loadInto(&_session);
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
