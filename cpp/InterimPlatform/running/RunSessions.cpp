#include "RunSessions.hpp"


RunSessions::RunSessions(const RunSessions& that) :
  _runSessions(that._runSessions)
{
}

RunSessions::RunSessions(const std::vector<RunSession*>& runSessions) :
  _runSessions(runSessions)
{
}

std::vector<InterimSession*> RunSessions::sessions() const {
  std::vector<InterimSession*> sessions;
  for (RunSession* runSession : _runSessions) {
    sessions.push_back(runSession->session());
  }
  return sessions;
}

RoomSnapshot RunSessions::snapshot() const {
  std::vector<MachineSnapshot> machines;
  for (RunSession* runSession : _runSessions) {
    runSession->session()->deliverPrintedPages();
    machines.push_back(runSession->snapshot());
  }
  return RoomSnapshot(machines);
}
