package com.consultar.interim.host.room;

import com.consultar.interim.audio.AudioSink;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.input.Pointer;
import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunCommand;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RunningRoom {

   private final Room                      _room;
   private final ArrayList<RunningMachine> _machines;
   private final RoomSessions              _sessions;
   private final RoomClock                 _clock;
   private final RoomLock                  _lock;
   private final RoomRunner                _runner;
   private RoomFocus                       _focus;
   private LockedMachineFocus              _lockedFocus;
   private MachineFocuses                  _focuses;
   private RoomPacks                       _packs;
   private RoomStage                       _stage;
   private LockedRoomPointer               _pointer;
   private RoomInput                       _input;

   private static RoomSessions sessionsOf(final List<RunningMachine> machines) {
      ArrayList<InterimSession> sessions = new ArrayList<>();
      for (RunningMachine machine : machines) {
         sessions.add(machine.session());
      }
      return new RoomSessions(sessions);
   }

   private void start() {
      if (_stage.focused() != null) {
         _focus.focus(_stage.focused());
      }
      _stage.wire(_packs.wiring());
      _runner.start(_sessions.stepped(), _sessions.cycled(), _clock);
   }

   public RunningRoom(final Room room, final List<RunningMachine> machines, RoomClock clock, RoomLock lock, RoomRunner runner) {
      _room        = room;
      _machines    = new ArrayList<>(machines);
      _sessions    = RunningRoom.sessionsOf(machines);
      _clock       = clock;
      _lock        = lock;
      _runner      = runner;
      _focus       = new RoomFocus(_sessions.focusable());
      _lockedFocus = new LockedMachineFocus(_focus, lock);
      _focuses     = new MachineFocuses(_lockedFocus);
      _packs       = new RoomPacks(room);
      _stage       = new RoomStage(_focuses, room.size(), GlobalMembersRunningRoom.ALTO_SCREEN);
      _pointer     = new LockedRoomPointer(_focus, lock);
      _input       = new RoomInput(_focus, lock);
      start();
   }

   public RunningRoom(final Room room, final List<RunningMachine> machines, AudioSink speaker, RoomClock clock, RoomLock lock, RoomRunner runner) {
      _room        = room;
      _machines    = new ArrayList<>(machines);
      _sessions    = RunningRoom.sessionsOf(machines);
      _clock       = clock;
      _lock        = lock;
      _runner      = runner;
      _focus       = new RoomFocus(_sessions.focusable(), speaker);
      _lockedFocus = new LockedMachineFocus(_focus, lock);
      _focuses     = new MachineFocuses(_lockedFocus);
      _packs       = new RoomPacks(room);
      _stage       = new RoomStage(_focuses, room.size(), GlobalMembersRunningRoom.ALTO_SCREEN);
      _pointer     = new LockedRoomPointer(_focus, lock);
      _input       = new RoomInput(_focus, lock);
      start();
   }

   public void dispose() {
      switchOff();
   }

   // public RunningRoom(final RunningRoom unused1) { /* no implementation */ }

   // public final RunningRoom operator=(final RunningRoom unused1) { /* no implementation */ }

   public final void step() {
      if (_input.hasMotion()) {
         _pointer.yieldMouse();
      }
      _input.handOverMotion();
      _runner.frame();
   }

   public final void switchOff() {
      _runner.stop();
   }

   public final void pause() {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         _focus.pause();
         _clock.pause();
      }
      finally {
         locked.unlock();
      }
   }

   public final void resume() {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         for (RunningMachine machine : _machines) {
            machine.session().missPackets();
         }
         _focus.resume();
         _clock.resume();
      }
      finally {
         locked.unlock();
      }
   }

   public final boolean isPaused() {
      return _clock.isPaused();
   }

   public final void powerOff(int machine) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         final RunningMachine off = _machines.get(SharedConversions.toIndex(machine));
         off.session().powerOff();
         off.showPower(false);
      }
      finally {
         locked.unlock();
      }
   }

   public final void powerOn(int machine) {
      final RoomLock locked = _lock;
      locked.lock();
      try {
         final RunningMachine on = _machines.get(SharedConversions.toIndex(machine));
         on.session().powerOn();
         on.showPower(true);
      }
      finally {
         locked.unlock();
      }
   }

   public final void startAgain(int machine) {
      if (!_machines.get(SharedConversions.toIndex(machine)).session().isOff()) {
         powerOff(machine);
      }
      powerOn(machine);
   }

   public final void showPack(int machine, DiskUnit unit, final String pack) {
      _packs.change(machine, unit, pack);
      _stage.wire(_packs.wiring());
   }

   public final void followFocus(MachineFocus follower) {
      _focuses.add(follower);
      if (_stage.focused() != null) {
         follower.focus(_stage.focused());
      }
   }

   public final RoomStage stage() {
      return _stage;
   }

   public final int shownMachine() {
      final Integer focused = _stage.focused();
      return focused != null ? focused : 0;
   }

   public final List<RunCommand> offeredCommands() {
      if (_stage.focused() == null) {
         return new ArrayList<>();
      }
      return new ArrayList<>(_room.machine(shownMachine()).run().commands());
   }

   public final RoomInput input() {
      return _input;
   }

   public final Pointer pointer() {
      return _pointer;
   }

}
