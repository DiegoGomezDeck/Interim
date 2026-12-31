package com.consultar.interim.host.room;

import com.consultar.interim.ethernet.EthernetStations;
import com.consultar.interim.ethernet.EthernetTurns;
import com.consultar.interim.host.session.MillisClock;
import com.consultar.interim.host.session.RealTimePacer;
import com.consultar.interim.timing.AltoTiming;
import java.util.ArrayList;
import java.util.List;

public class CableLane implements SteppedMachine {

   public static final long LONGEST_WAIT_CYCLES = AltoTiming.CYCLES_PER_SECOND;
   private static final int ONE_CYCLE           = 1;

   private final ArrayList<CycledMachine> _machines;
   private final MillisClock              _clock;
   private EthernetStations               _stations;
   private RealTimePacer                  _pacer;

   private List<CycledMachine> runningMachines() {
      ArrayList<CycledMachine> running = new ArrayList<>();
      for (CycledMachine machine : _machines) {
         if (!machine.isHalted()) {
            running.add(machine);
         }
      }
      return running;
   }

   public CableLane(final List<CycledMachine> machines, MillisClock clock) {
      _machines = new ArrayList<>(machines);
      _clock    = clock;
      _stations = new EthernetStations();
      _pacer    = new RealTimePacer();
      for (CycledMachine machine : _machines) {
         _stations.add(machine);
      }
   }

   // public CableLane(final CableLane unused1) { /* no implementation */ }

   // public final CableLane operator=(final CableLane unused1) { /* no implementation */ }

   public final void giveTurnsWith(EthernetTurns turns) {
      _stations.giveTurnsWith(turns);
   }

   @Override
   public void step() {
      final double              startMillis = _clock.nowMillis();
      final List<CycledMachine> running     = runningMachines();
      for (CycledMachine machine : running) {
         machine.startFrame(startMillis);
      }
      _stations.run(_pacer.cyclesFor(startMillis));
      for (CycledMachine machine : running) {
         machine.endFrame();
      }
   }

   @Override
   public boolean isHalted() {
      return _stations.isHalted();
   }

   public final long cycles() {
      return _stations.cycles();
   }

   public final void awaitSilence() {
      final long end = cycles() + CableLane.LONGEST_WAIT_CYCLES;
      while (!_stations.isCableSilent()) {
         if (cycles() == end) {
            throw new IllegalStateException("no snapshot: after one more second of Alto time there is still a packet on the Ethernet cable");
         }
         _stations.run(CableLane.ONE_CYCLE);
      }
   }

   public void dispose() {
   }

}
