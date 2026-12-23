package com.consultar.interim.ethernet;

import com.consultar.interim.timing.CycleClock;

public class EthernetHub implements CycleClock {

   public static final int MAX_PORTS          = 256;
   public static final int PROPAGATION_CYCLES = 1;

   private EthernetHubPort[] _ports = new EthernetHubPort[256];
   private int               _portCount;
   private long              _cycles;
   private EthernetHubPort   _heard;
   private boolean           _garbled;
   private boolean           _busy;

   private void carryWords() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port].hasWordAt(_cycles)) {
            final short word = _ports[port].takeWord();
            if (_ports[port] == _heard && !_garbled) {
               carryWordToReceivers(word);
            }
         }
      }
   }

   private void endHeardSignal() {
      if (_heard != null && !_garbled && _heard.endsSignalAt(_cycles)) {
         endCarrierAtReceivers();
         _heard = null;
      }
   }

   private void hearNewSignals() {
      int             starting = 0;
      EthernetHubPort starter  = null;
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port].startsSignalAt(_cycles)) {
            starting++;
            starter = _ports[port];
         }
      }
      if (starting == 1 && _heard == null && !_garbled) {
         _heard = starter;
         startCarrierAtReceivers();
      }
      else if (starting > 0) {
         _garbled = true;
      }
   }

   private void endGarbledSignals() {
      if (_garbled && !isAnyPortSignalling()) {
         _garbled = false;
         if (_heard != null) {
            endCarrierAtReceivers();
            _heard = null;
         }
      }
   }

   private void detectCollisions() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port].isTransmitting() && carrierAt(_ports[port])) {
            _ports[port].collisionDetected();
         }
      }
   }

   private boolean isAnyPortSignalling() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port].isSignallingAt(_cycles)) {
            return true;
         }
      }
      return false;
   }

   private boolean isAnyPortBusy() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port].isBusyAt(_cycles)) {
            return true;
         }
      }
      return false;
   }

   private void startCarrierAtReceivers() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port] != _heard) {
            _ports[port].carrierStarted();
         }
      }
   }

   private void carryWordToReceivers(short word) {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port] != _heard) {
            _ports[port].wordReceived(word);
         }
      }
   }

   private void endCarrierAtReceivers() {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port] != _heard) {
            _ports[port].carrierEnded();
         }
      }
   }

   public EthernetHub() {
      _portCount = 0;
      _cycles    = 0;
      _heard     = null;
      _garbled   = false;
      _busy      = false;
      for (int port = 0; port < EthernetHub.MAX_PORTS; port++) {
         _ports[port] = null;
      }
   }

   public final void plug(EthernetHubPort port) {
      if (_portCount == EthernetHub.MAX_PORTS) {
         throw new RuntimeException("no free port on the hub");
      }
      _ports[_portCount] = port;
      _portCount++;
   }

   @Override
   public long cycles() {
      return _cycles;
   }

   public final void cycle() {
      _cycles++;
      if (!_busy) {
         return;
      }
      carryWords();
      endHeardSignal();
      hearNewSignals();
      endGarbledSignals();
      detectCollisions();
      _busy = isAnyPortBusy();
   }

   public final void transmissionStarted() {
      _busy = true;
   }

   public final boolean isBusy() {
      return _busy;
   }

   public final boolean carrierAt(EthernetHubPort port) {
      for (int other = 0; other < _portCount; other++) {
         if (_ports[other] != port && _ports[other].isSignallingAt(_cycles)) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
