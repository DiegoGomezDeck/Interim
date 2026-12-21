#include "RunPacks.hpp"


RunPacks::RunPacks(const Run& run, const std::string& restricted) :
  _pack0(run.hasDrive0() ? new DiskPackFile(run.drive0In(restricted)) : NULL),
  _pack1(run.hasDrive1() ? new DiskPackFile(run.drive1In(restricted)) : NULL)
{
}

void RunPacks::loadInto(InterimSession* session) const {
  load(session, DiskUnit::DP0, _pack0.get());
  load(session, DiskUnit::DP1, _pack1.get());
}

void RunPacks::load(InterimSession* session, DiskUnit unit, DiskPackFile* pack) {
  if (pack != NULL) {
    session->loadPack(unit, pack);
  }
}
