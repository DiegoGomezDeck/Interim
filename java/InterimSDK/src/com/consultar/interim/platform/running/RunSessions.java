package com.consultar.interim.platform.running;

import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.platform.snapshots.MachineSnapshot;
import com.consultar.interim.platform.snapshots.RoomSnapshot;
import java.util.ArrayList;
import java.util.List;

public class RunSessions {

   private final ArrayList<RunSession> _runSessions;

   public RunSessions(final RunSessions that) {
      _runSessions = new ArrayList<>(that._runSessions);
   }

   public RunSessions(final List<RunSession> runSessions) {
      _runSessions = new ArrayList<>(runSessions);
   }

   public final List<InterimSession> sessions() {
      ArrayList<InterimSession> sessions = new ArrayList<>();
      for (RunSession runSession : _runSessions) {
         sessions.add(runSession.session());
      }
      return sessions;
   }

   public final RoomSnapshot snapshot() {
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      for (RunSession runSession : _runSessions) {
         runSession.session().deliverPrintedPages();
         machines.add(runSession.snapshot());
      }
      return new RoomSnapshot(machines);
   }

   public void dispose() {
   }

}
