#include "StartFromScratch.hpp"


StartFromScratch::StartFromScratch(const std::string& restricted) :
  _restricted(restricted)
{
}

RunSession StartFromScratch::sessionOf(const Room& room, int machine, const PROMImages* proms, InterimSessionHost* host) const {
  return RunSession(room.machine(machine).run(), proms, _restricted, host);
}

bool StartFromScratch::isFromScratch() const {
  return true;
}
