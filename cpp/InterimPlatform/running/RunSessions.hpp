#ifndef RunSessions_hpp
#define RunSessions_hpp

#include "running/RunSession.hpp"
#include "session/InterimSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <vector>


class RunSessions {
private:
  const std::vector<RunSession*> _runSessions;

public:
  RunSessions(const RunSessions& that);

  explicit RunSessions(const std::vector<RunSession*>& runSessions);

  std::vector<InterimSession*> sessions() const;

  RoomSnapshot snapshot() const;

};


#endif
