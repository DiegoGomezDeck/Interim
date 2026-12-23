package com.consultar.interim.ethernet;

public class EthernetStations {

   private EthernetHub       _hub;
   private EthernetStation[] _stations = new EthernetStation[256];
   private EthernetHubPort[] _ports    = new EthernetHubPort[256];
   private boolean[]         _running  = new boolean[256];
   private int               _count;

   private void findRunning() {
      for (int station = 0; station < _count; station++) {
         _running[station] = !_stations[station].isHalted();
      }
   }

   private void cycle() {
      for (int station = 0; station < _count; station++) {
         if (_running[station]) {
            _stations[station].cycle();
         }
      }
      _hub.cycle();
   }

   public EthernetStations() {
      _hub   = new EthernetHub();
      _count = 0;
   }

   public void dispose() {
      for (int station = 0; station < _count; station++) {
         if (_ports[station] != null) {
            _ports[station].dispose();
         }
      }
   }

   public final void add(EthernetStation station) {
      final EthernetHubPort port = new EthernetHubPort(_hub);
      _hub.plug(port);
      _stations[_count] = station;
      _ports[_count]    = port;
      _count++;
      station.plugInto(port);
   }

   public final void run(int cycles) {
      findRunning();
      for (int ran = 0; ran < cycles; ran++) {
         cycle();
      }
   }

   public final boolean isHalted() {
      for (int station = 0; station < _count; station++) {
         if (!_stations[station].isHalted()) {
            return false;
         }
      }
      return true;
   }

   public final boolean isCableSilent() {
      for (int station = 0; station < _count; station++) {
         if (_ports[station].isTransmitting() || _ports[station].isSignallingAt(_hub.cycles())) {
            return false;
         }
      }
      return true;
   }

   public final long cycles() {
      return _hub.cycles();
   }

}
