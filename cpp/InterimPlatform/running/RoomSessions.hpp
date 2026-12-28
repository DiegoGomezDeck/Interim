#ifndef RoomSessions_hpp
#define RoomSessions_hpp

#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <optional>
#include <vector>


class RoomSessions {
private:
  const std::vector<RunSession*> _sessions;

  template <typename Machine>
  std::vector<Machine*> machines() const {
    std::vector<Machine*> machines;
    for (RunSession* session : _sessions) {
      machines.push_back(session->session());
    }
    return machines;
  }

public:
  explicit RoomSessions(const std::vector<RunSession*>& sessions);

  std::vector<FocusableMachine*> focusable() const;

  std::vector<SteppedMachine*> stepped() const;

  std::vector<CycledMachine*> cycled() const;

  std::optional<int> haltedOne() const;

  RoomSnapshot snapshot() const;

};


#endif
