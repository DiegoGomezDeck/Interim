package com.consultar.interim.ethernet;

import com.consultar.interim.timing.CycleClock;
import com.consultar.interim.words.Word16;

public class EthernetHub implements CycleClock {

   public static final int    MAX_PORTS          = 256;
   public static final int    PROPAGATION_CYCLES = 1000;
   private static final int   NO_PORT            = -1;
   private static final short NO_WORD            = (short) 0;

   private EthernetHubPort[] _ports = new EthernetHubPort[256];
   private int               _portCount;
   private long              _cycles;
   private int               _signalling;
   private int               _heard;
   private boolean           _garbled;
   private boolean           _cut;
   private long              _wordBoundary;

   private void carrySent() {
      final long unknown = _cycles + EthernetHub.PROPAGATION_CYCLES;
      for (long cycle = nextArrival(); cycle < unknown; cycle = nextArrival()) {
         carryArrivalsAt(cycle);
      }
   }

   private long nextArrival() {
      long next = EthernetCableQueue.NEVER;
      for (int port = 0; port < _portCount; port++) {
         final long arrival = _ports[port].sent().nextCycle();
         if (arrival < next) {
            next = arrival;
         }
      }
      return next;
   }

   private void carryArrivalsAt(long cycle) {
      carryWords(cycle);
      endSignals(cycle);
      startSignals(cycle);
      endGarbledSignals(cycle);
   }

   private void carryWords(long cycle) {
      for (int port = 0; port < _portCount; port++) {
         if (hasSent(port, EthernetCableEvent.PACKET_WORD, cycle)) {
            final short word = _ports[port].sent().nextWord();
            _ports[port].sent().removeNext();
            if (port == _heard && !_garbled) {
               _wordBoundary = cycle;
               tellOthers(port, cycle, EthernetCableEvent.PACKET_WORD, word);
            }
         }
      }
   }

   private void endSignals(long cycle) {
      for (int port = 0; port < _portCount; port++) {
         if (hasSent(port, EthernetCableEvent.SIGNAL_ENDED, cycle)) {
            endSignal(port, cycle);
         }
         else if (hasSent(port, EthernetCableEvent.SIGNAL_CUT, cycle)) {
            _cut = port == _heard;
            endSignal(port, cycle);
         }
      }
   }

   private void endSignal(int port, long cycle) {
      _ports[port].sent().removeNext();
      _signalling--;
      tellOthers(port, cycle, EthernetCableEvent.SIGNAL_ENDED, EthernetHub.NO_WORD);
      if (port == _heard && !_garbled) {
         endPacket(cycle);
      }
   }

   private void startSignals(long cycle) {
      int starting = 0;
      int starter  = EthernetHub.NO_PORT;
      for (int port = 0; port < _portCount; port++) {
         if (hasSent(port, EthernetCableEvent.SIGNAL_STARTED, cycle)) {
            _ports[port].sent().removeNext();
            tellOthers(port, cycle, EthernetCableEvent.SIGNAL_STARTED, EthernetHub.NO_WORD);
            starting++;
            starter = port;
         }
      }
      _signalling += starting;
      if (starting == 1 && _heard == EthernetHub.NO_PORT && !_garbled) {
         _heard        = starter;
         _cut          = false;
         _wordBoundary = cycle + EthernetTiming.BIT_CYCLES;
         tellOthers(starter, cycle, EthernetCableEvent.PACKET_STARTED, EthernetHub.NO_WORD);
      }
      else if (starting > 0) {
         _garbled = true;
      }
   }

   private void endGarbledSignals(long cycle) {
      if (_garbled && _signalling == 0) {
         if (_heard != EthernetHub.NO_PORT) {
            endPacket(cycle);
         }
         _garbled = false;
      }
   }

   private void endPacket(long cycle) {
      tellOthers(_heard, cycle, EthernetCableEvent.PACKET_ENDED, Word16.fromInt(packetEndAt(cycle).getValue()));
      _heard = EthernetHub.NO_PORT;
   }

   private EthernetPacketEnd packetEndAt(long cycle) {
      if (!_cut && !_garbled) {
         return EthernetPacketEnd.WHOLE;
      }
      final boolean onWordBoundary = (cycle - _wordBoundary) % EthernetTiming.WORD_CYCLES == 0;
      return onWordBoundary ? EthernetPacketEnd.BAD_CRC : EthernetPacketEnd.INCOMPLETE;
   }

   private boolean hasSent(int port, EthernetCableEvent event, long cycle) {
      final EthernetCableQueue sent = _ports[port].sent();
      return sent.isDueAt(cycle) && sent.nextEvent() == event;
   }

   private void tellOthers(int sender, long cycle, EthernetCableEvent event, short word) {
      for (int port = 0; port < _portCount; port++) {
         if (port != sender) {
            _ports[port].arriving().add(cycle, event, word);
         }
      }
   }

   public EthernetHub() {
      _portCount    = 0;
      _cycles       = 0;
      _signalling   = 0;
      _heard        = EthernetHub.NO_PORT;
      _garbled      = false;
      _cut          = false;
      _wordBoundary = 0;
      for (int port = 0; port < EthernetHub.MAX_PORTS; port++) {
         _ports[port] = null;
      }
   }

   public final void plug(EthernetHubPort port) {
      if (_portCount == EthernetHub.MAX_PORTS) {
         throw new RuntimeException("no free port on the hub");
      }
      if (!isSilent()) {
         throw new RuntimeException("a port is plugged into the hub while a packet is on the cable");
      }
      port.pluggedAt(_cycles);
      _ports[_portCount] = port;
      _portCount++;
   }

   @Override
   public long cycles() {
      return _cycles;
   }

   public final void endTurn(int cycles) {
      _cycles += cycles;
      carrySent();
      for (int port = 0; port < _portCount; port++) {
         _ports[port].hearArrived();
      }
   }

   public final boolean isSilent() {
      for (int port = 0; port < _portCount; port++) {
         if (!_ports[port].isSilent()) {
            return false;
         }
      }
      return true;
   }

   public void dispose() {
   }

}
