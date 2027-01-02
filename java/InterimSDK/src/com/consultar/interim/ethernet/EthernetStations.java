package com.consultar.interim.ethernet;

public class EthernetStations {

   private EthernetHub          _hub;
   private EthernetStation[]    _stations = new EthernetStation[256];
   private EthernetHubPort[]    _ports    = new EthernetHubPort[256];
   private boolean[]            _running  = new boolean[256];
   private int                  _count;
   private OrderedEthernetTurns _ordered;
   private EthernetTurns        _turns;

   private void findRunning() {
      for (int station = 0; station < _count; station++) {
         _running[station] = !_stations[station].isHalted();
      }
   }

   public EthernetStations() {
      _hub     = new EthernetHub();
      _count   = 0;
      _ordered = new OrderedEthernetTurns();
      _turns   = _ordered;
   }

   public void dispose() {
      for (int station = 0; station < _count; station++) {
         if (_ports[station] != null) {
            _ports[station].dispose();
         }
      }
   }

   public final void add(EthernetStation station) {
      final EthernetHubPort port = new EthernetHubPort();
      _hub.plug(port);
      _stations[_count] = station;
      _ports[_count]    = port;
      _count++;
      station.plugInto(port);
   }

   public final void giveTurnsWith(EthernetTurns turns) {
      _turns = turns;
   }

   public final int size() {
      return _count;
   }

   public final void run(int cycles) {
      int left = cycles;
      findRunning();
      while (left > 0) {
         final int turn = left < EthernetHub.PROPAGATION_CYCLES ? left : EthernetHub.PROPAGATION_CYCLES;
         _turns.take(this, turn);
         _hub.endTurn(turn);
         left -= turn;
      }
   }

   public final void takeTurn(int station, int cycles) {
      final int cyclesToNextGain = new StationCrystal(station).cyclesToNextGain(_stations[station].cycles());
      for (int cycle = 0; cycle < cycles; cycle++) {
         if (_running[station]) {
            _stations[station].cycle();
            if (cycle == cyclesToNextGain) {
               _stations[station].cycle();
            }
         }
         _ports[station].cycle();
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
      return _hub.isSilent();
   }

   public final long cycles() {
      return _hub.cycles();
   }

}
