package com.consultar.interim.trident;

import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskRecord;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;

public class TridentDrive {

   public static final int   HEADER_WORDS                 = 2;
   public static final int   LABEL_WORDS                  = 10;
   public static final int   DATA_WORDS                   = 1024;
   private static final long TRACK_SEEK_NANOSECONDS       = 6000000;
   private static final long FULL_STROKE_SEEK_NANOSECONDS = 55000000;
   private static final int  FULL_STROKE_TRACKS           = 814;

   private Scheduler      _scheduler;
   private TridentSeekEnd _seekEnd;
   private DiskPack       _pack;
   private int            _cylinder;
   private int            _destinationCylinder;
   private boolean        _seeking;
   private int            _head;
   private boolean        _deviceCheck;
   private boolean        _headOverflow;

   private void seek(int cylinder) {
      if (!isLoaded() || cylinder >= _pack.geometry().cylinders()) {
         _deviceCheck = true;
         return;
      }
      if (cylinder == _cylinder && !_seeking) {
         return;
      }
      _seekEnd.connect(this);
      _scheduler.reschedule(_seekEnd, AltoTiming.clockTime(TridentDrive.seekNanoseconds(Math.abs(cylinder - _cylinder))));
      _destinationCylinder = cylinder;
      _seeking             = true;
   }

   public TridentDrive(Scheduler scheduler) {
      _scheduler           = scheduler;
      _seekEnd             = new TridentSeekEnd();
      _pack                = null;
      _cylinder            = 0;
      _destinationCylinder = 0;
      _seeking             = false;
      _head                = 0;
      _deviceCheck         = false;
      _headOverflow        = false;
   }

   public static long seekNanoseconds(int tracks) {
      return TridentDrive.TRACK_SEEK_NANOSECONDS
            + tracks * (TridentDrive.FULL_STROKE_SEEK_NANOSECONDS - TridentDrive.TRACK_SEEK_NANOSECONDS) / TridentDrive.FULL_STROKE_TRACKS;
   }

   public static int wordsOf(DiskRecord record) {
      if (record == DiskRecord.HEADER) {
         return TridentDrive.HEADER_WORDS;
      }
      if (record == DiskRecord.LABEL) {
         return TridentDrive.LABEL_WORDS;
      }
      return TridentDrive.DATA_WORDS;
   }

   public final void loadPack(DiskPack pack) {
      _pack     = pack;
      _cylinder = 0;
      _head     = 0;
   }

   public final boolean isLoaded() {
      return _pack != null;
   }

   public final boolean isNotOnline() {
      return !isLoaded();
   }

   public final boolean isNotReady() {
      return !isLoaded() || _seeking;
   }

   public final boolean hasDeviceCheck() {
      return _deviceCheck;
   }

   public final boolean hasHeadOverflow() {
      return _headOverflow;
   }

   public final int cylinder() {
      return _cylinder;
   }

   public final int head() {
      return _head;
   }

   public final void setCylinder(int cylinder) {
      if (isNotReady()) {
         _deviceCheck = true;
         return;
      }
      seek(cylinder);
   }

   public final void endSeek() {
      _cylinder = _destinationCylinder;
      _seeking  = false;
   }

   public final void setHead(int head) {
      if (!isLoaded()) {
         _deviceCheck = true;
         return;
      }
      if (head >= _pack.geometry().heads()) {
         _headOverflow = true;
         _deviceCheck  = true;
         return;
      }
      _head = head;
   }

   public final void advanceHead() {
      setHead(_head + 1);
   }

   public final void rezero() {
      _deviceCheck = false;
      _head        = 0;
      seek(0);
   }

   public final void resetDeviceCheck() {
      _deviceCheck = false;
   }

   public final void selectHead() {
      if (!isLoaded()) {
         _deviceCheck = true;
      }
   }

   public final void resetHeadRegister() {
      _head = 0;
   }

   public final void resetErrors() {
      _deviceCheck  = false;
      _headOverflow = false;
   }

   public final boolean startTransfer() {
      if (isNotReady()) {
         _deviceCheck = true;
      }
      return !isNotReady();
   }

   public final short read(int sector, DiskRecord record, int word) {
      return _pack.read(_cylinder, _head, sector, record, word);
   }

   public final void write(int sector, DiskRecord record, int word, short value) {
      _pack.write(_cylinder, _head, sector, record, word, value);
   }

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_seekEnd);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_cylinder);
      writer.writeInt(_destinationCylinder);
      writer.writeBool(_seeking);
      writer.writeInt(_head);
      writer.writeBool(_deviceCheck);
      writer.writeBool(_headOverflow);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _cylinder            = reader.readInt();
      _destinationCylinder = reader.readInt();
      _seeking             = reader.readBool();
      _head                = reader.readInt();
      _deviceCheck         = reader.readBool();
      _headOverflow        = reader.readBool();
      _seekEnd.connect(this);
   }

   public void dispose() {
   }

}
