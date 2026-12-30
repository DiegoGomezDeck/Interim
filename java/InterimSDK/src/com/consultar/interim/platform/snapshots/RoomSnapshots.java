package com.consultar.interim.platform.snapshots;

import com.consultar.interim.host.room.RoomLock;
import com.consultar.interim.host.room.RoomRunner;
import com.consultar.interim.host.room.RoomSessions;
import com.consultar.interim.platform.running.RunSessions;
import com.consultar.interim.shared.Room;

public class RoomSnapshots {

   private final Room        _room;
   private final RoomLock    _lock;
   private final RoomRunner  _runner;
   private final RunSessions _runSessions;

   public RoomSnapshots(final Room room, RoomLock lock, RoomRunner runner, final RunSessions runSessions) {
      _room        = room;
      _lock        = lock;
      _runner      = runner;
      _runSessions = new RunSessions(runSessions);
   }

   public final RoomSnapshot take() {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         new RoomSessions(_runSessions.sessions()).requireNoneHalted(_room);
         _runner.awaitSilence();
         return _runSessions.snapshot();
      }
      finally {
         locked.unlock();
      }
   }

   public void dispose() {
   }

}
