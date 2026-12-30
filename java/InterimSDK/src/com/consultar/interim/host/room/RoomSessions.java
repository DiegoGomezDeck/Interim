package com.consultar.interim.host.room;

import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RoomSessions {

   private final ArrayList<InterimSession> _sessions;

   public RoomSessions(final List<InterimSession> sessions) {
      _sessions = new ArrayList<>(sessions);
   }

   public final List<FocusableMachine> focusable() {
      ArrayList<FocusableMachine> machines = new ArrayList<>();
      for (InterimSession session : _sessions) {
         machines.add(session);
      }
      return machines;
   }

   public final List<SteppedMachine> stepped() {
      ArrayList<SteppedMachine> machines = new ArrayList<>();
      for (InterimSession session : _sessions) {
         machines.add(session);
      }
      return machines;
   }

   public final List<CycledMachine> cycled() {
      ArrayList<CycledMachine> machines = new ArrayList<>();
      for (InterimSession session : _sessions) {
         machines.add(session);
      }
      return machines;
   }

   public final Integer haltedOne() {
      for (int index = 0; index < _sessions.size(); index++) {
         InterimSession session = _sessions.get(index);
         if (session.isHalted() && !session.isOff()) {
            return SharedConversions.toInt(index);
         }
      }
      return null;
   }

   public final void requireNoneHalted(final Room room) {
      final Integer halted = haltedOne();
      if (halted != null) {
         throw new IllegalStateException(room.machine(halted).label() + " has halted");
      }
   }

   public void dispose() {
   }

}
