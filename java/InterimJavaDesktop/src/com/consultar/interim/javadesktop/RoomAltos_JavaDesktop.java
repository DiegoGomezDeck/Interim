package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.audio.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

public class RoomAltos_JavaDesktop {

   private final List<InterimMachine_JavaDesktop> _machines = new ArrayList<>();
   private final List<LaterAltoView_JavaDesktop>  _views    = new ArrayList<>();
   private final List<RunSession>                 _runs     = new ArrayList<>();
   private final RunningRoom                      _running;
   private final RunningRoomCommands_JavaDesktop  _commands;
   private final RoomSnapshotCommands_JavaDesktop _snapshots;

   public RoomAltos_JavaDesktop(final RunArgument_JavaDesktop argument, final AudioSink speaker, final RoomClock clock, final FrameTimers_JavaDesktop timers) {
      final Room room = argument.room();
      for (int machine = 0; machine < room.size(); machine++) {
         addMachine(argument, machine, clock);
      }
      final RoomRunner runner = RoomRunners_JavaDesktop.of(room, timers);
      _running   = new RunningRoom(room, List.copyOf(_machines), speaker, clock, runner.lock(), runner);
      _commands  = new RunningRoomCommands_JavaDesktop(room, List.copyOf(_machines), _running, runner.lock());
      _snapshots = new RoomSnapshotCommands_JavaDesktop(argument, new RoomSnapshots(room, runner.lock(), runner, new RunSessions(_runs)));
   }

   private void addMachine(final RunArgument_JavaDesktop argument, final int index, final RoomClock clock) {
      final Room                       room    = argument.room();
      final RoomMachine                placed  = room.machine(index);
      final InterimMachine_JavaDesktop machine = new InterimMachine_JavaDesktop(clock, placed.label());
      final LaterAltoView_JavaDesktop  view    = new LaterAltoView_JavaDesktop();
      final RunSession                 run     = argument.start().sessionOf(room, index, argument.proms().of(placed.run()), machine);
      machine.showIn(view, run.session());
      _machines.add(machine);
      _views.add(view);
      _runs.add(run);
   }

   public int size() {
      return _machines.size();
   }

   public InterimMachine_JavaDesktop machine(final int machine) {
      return _machines.get(machine);
   }

   public List<AltoScreen> screens() {
      final List<AltoScreen> screens = new ArrayList<>();
      for (final InterimMachine_JavaDesktop machine : _machines) {
         screens.add(machine.session().screen());
      }
      return screens;
   }

   public void showIn(final int machine, final AltoView_JavaDesktop view) {
      _views.get(machine).showIn(view);
   }

   public RunningRoom running() {
      return _running;
   }

   public RoomCommands_JavaDesktop commands() {
      return _commands;
   }

   public SnapshotCommands_JavaDesktop snapshots() {
      return _snapshots;
   }

}
