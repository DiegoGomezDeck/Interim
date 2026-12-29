#ifndef RoomSessions_hpp
#define RoomSessions_hpp

#include "Room.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "session/InterimSession.hpp"

#include <optional>
#include <vector>


class RoomSessions {
private:
  const std::vector<InterimSession*> _sessions;

public:
  explicit RoomSessions(const std::vector<InterimSession*>& sessions);

  std::vector<FocusableMachine*> focusable() const;

  std::vector<SteppedMachine*> stepped() const;

  std::vector<CycledMachine*> cycled() const;

  std::optional<int> haltedOne() const;

  void requireNoneHalted(const Room& room) const;

};


#endif
