package com.consultar.altoalan.ethernet;

public class EthernetHub {

   private static final int MAX_PORTS = 256;

   private EthernetHubPort[] _ports = new EthernetHubPort[256];
   private int               _portCount;

   public EthernetHub() {
      _portCount = 0;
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

   public final void carry(final EthernetPacket packet, EthernetHubPort sender) {
      for (int port = 0; port < _portCount; port++) {
         if (_ports[port] != sender) {
            _ports[port].deliver(packet);
         }
      }
   }

   public void dispose() {
   }

}
