package com.consultar.interim.ethernet;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.Scheduler;

public class PacketTransceiver implements EthernetTransceiver {

   private final Scheduler             _scheduler;
   private NoPacketEncapsulation       _noEncapsulation;
   private PacketEncapsulation         _encapsulation;
   private EthernetTransceiverObserver _observer;
   private EthernetPacketArrival       _packetArrival;
   private PacketWordArrival           _wordArrival;
   private EthernetPacket              _outgoingPacket;
   private EthernetPacket              _incomingPacket;
   private int                         _incomingWord;
   private boolean                     _carrier;

   public PacketTransceiver(Scheduler scheduler) {
      _scheduler       = scheduler;
      _noEncapsulation = new NoPacketEncapsulation();
      _encapsulation   = _noEncapsulation;
      _observer        = null;
      _packetArrival   = new EthernetPacketArrival();
      _wordArrival     = new PacketWordArrival();
      _outgoingPacket  = new EthernetPacket();
      _incomingPacket  = new EthernetPacket();
      _incomingWord    = 0;
      _carrier         = false;
   }

   @Override
   public void attach(EthernetTransceiverObserver observer) {
      _observer = observer;
   }

   public final void connect(PacketEncapsulation encapsulation) {
      _encapsulation = encapsulation;
      _encapsulation.registerReceiver(_packetArrival);
   }

   public final void connectEvents() {
      _packetArrival.connect(this);
      _wordArrival.connect(this);
   }

   public final void registerEvents() {
      _scheduler.add("Ethernet word arrival", _wordArrival);
   }

   @Override
   public boolean carrier() {
      return _carrier;
   }

   @Override
   public void transmit(short word) {
      _outgoingPacket.append(word);
   }

   @Override
   public void endTransmission() {
      _outgoingPacket.removeLast();
      _encapsulation.send(_outgoingPacket);
      _outgoingPacket.clear();
   }

   @Override
   public void abortTransmission() {
      _outgoingPacket.clear();
   }

   public final void packetArrived(final EthernetPacket packet) {
      if (_carrier) {
         return;
      }
      _incomingPacket.copyFrom(packet);
      _incomingPacket.append(EthernetPacket.UNCOMPUTED_CHECKSUM);
      _incomingWord = 0;
      _carrier      = true;
      _observer.carrierStarted();
      _scheduler.schedule(_wordArrival, EthernetTiming.FIRST_WORD_NANOSECONDS);
   }

   public final void wordArrived() {
      _observer.wordReceived(_incomingPacket.word(_incomingWord));
      _incomingWord++;
      if (_incomingWord < _incomingPacket.length()) {
         _scheduler.schedule(_wordArrival, EthernetTiming.WORD_NANOSECONDS);
      }
      else {
         _carrier = false;
         _observer.carrierEnded(EthernetPacketEnd.WHOLE);
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("outgoing packet");
      _outgoingPacket.saveTo(writer);
      writer.closeSection();
      writer.openSection("incoming packet");
      _incomingPacket.saveTo(writer);
      writer.closeSection();
      writer.writeInt("incomingWord", _incomingWord);
      writer.writeBool("carrier", _carrier);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("outgoing packet");
      _outgoingPacket.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("incoming packet");
      _incomingPacket.restoreFrom(reader);
      reader.closeSection();
      _incomingWord = reader.readInt("incomingWord", _incomingWord);
      _carrier      = reader.readBool("carrier", _carrier);
   }

   public void dispose() {
   }

}
