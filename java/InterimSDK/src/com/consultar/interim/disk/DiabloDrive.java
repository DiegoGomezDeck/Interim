package com.consultar.interim.disk;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class DiabloDrive {

   public static final int    WORD_TIMES                      = DiabloModel44.WORD_TIMES;
   public static final int    HEADER_WORDS                    = 2;
   public static final int    LABEL_WORDS                     = 8;
   public static final int    DATA_WORDS                      = 256;
   private static final int   HEADER_SYNC                     = 44;
   private static final int   LABEL_SYNC                      = 58;
   private static final int   DATA_SYNC                       = 78;
   private static final short SYNC_WORD                       = (short) 1;
   private static final short CHECKSUM_SEED                   = (short) 0521;
   private static final short NO_WORD                         = (short) 0;
   private static final long  SEEK_SETTLING_NANOSECONDS       = 15000000;
   private static final long  SEEK_NANOSECONDS_PER_ROOT_TRACK = 8600000;
   private static final int   RECORDS                         = 3;
   private static final int   DIABLO_31_CYLINDERS             = 203;

   private final DiabloModel31 _model31;
   private final DiabloModel44 _model44;
   private DiskPack            _pack;
   private int                 _cylinder;
   private int                 _destinationCylinder;
   private boolean             _seeking;
   private int                 _head;
   private int                 _sector;
   private boolean             _modified;
   private int[]               _syncWordTimes = new int[3];
   private short[]             _words         = new short[359];

   private boolean isOnPack() {
      return _cylinder < cylinders();
   }

   private void loadSector() {
      if (!isLoaded()) {
         return;
      }
      clearWords();
      if (!isOnPack()) {
         return;
      }
      loadRecord(DiskRecord.HEADER);
      loadRecord(DiskRecord.LABEL);
      loadRecord(DiskRecord.DATA);
   }

   private void clearWords() {
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         _words[wordTime] = DiabloDrive.NO_WORD;
      }
   }

   private void loadRecord(DiskRecord record) {
      final int sync     = DiabloDrive.syncWordTime(record);
      final int words    = DiabloDrive.wordsOf(record);
      int       checksum = DiabloDrive.CHECKSUM_SEED & 0xFFFF;
      _syncWordTimes[record.getValue()] = sync;
      _words[sync]                      = DiabloDrive.SYNC_WORD;
      for (int index = 0; index < words; index++) {
         final short word = _pack.read(_cylinder, _head, _sector, record, words - 1 - index);
         _words[sync + 1 + index]  = word;
         checksum                 ^= word & 0xFFFF;
      }
      _words[sync + 1 + words] = Word16.fromInt(checksum);
   }

   private void commitSector() {
      if (!_modified) {
         return;
      }
      _modified = false;
      if (!isOnPack()) {
         return;
      }
      commitRecord(DiskRecord.HEADER);
      commitRecord(DiskRecord.LABEL);
      commitRecord(DiskRecord.DATA);
   }

   private void commitRecord(DiskRecord record) {
      final int sync  = _syncWordTimes[record.getValue()];
      final int words = DiabloDrive.wordsOf(record);
      for (int index = 0; index < words; index++) {
         _pack.write(_cylinder, _head, _sector, record, words - 1 - index, _words[sync + 1 + index]);
      }
   }

   private boolean isRecordWord(int wordTime) {
      return isRecordWordOf(wordTime, DiskRecord.HEADER) || isRecordWordOf(wordTime, DiskRecord.LABEL) || isRecordWordOf(wordTime, DiskRecord.DATA);
   }

   private boolean isRecordWordOf(int wordTime, DiskRecord record) {
      final int sync = _syncWordTimes[record.getValue()];
      return wordTime > sync && wordTime <= sync + 1 + DiabloDrive.wordsOf(record);
   }

   private static long squareRoot(long number) {
      long root = number;
      long next = (root + 1) / 2;
      while (next < root) {
         root = next;
         next = (root + number / root) / 2;
      }
      return root;
   }

   public DiabloDrive() {
      _model31             = new DiabloModel31();
      _model44             = new DiabloModel44();
      _pack                = null;
      _cylinder            = 0;
      _destinationCylinder = 0;
      _seeking             = false;
      _head                = 0;
      _sector              = 0;
      _modified            = false;
      for (int record = 0; record < DiabloDrive.RECORDS; record++) {
         _syncWordTimes[record] = DiabloDrive.syncWordTime(DiskRecord.forValue(record));
      }
      clearWords();
   }

   public static int syncWordTime(DiskRecord record) {
      if (record == DiskRecord.HEADER) {
         return DiabloDrive.HEADER_SYNC;
      }
      if (record == DiskRecord.LABEL) {
         return DiabloDrive.LABEL_SYNC;
      }
      return DiabloDrive.DATA_SYNC;
   }

   public static int wordsOf(DiskRecord record) {
      if (record == DiskRecord.HEADER) {
         return DiabloDrive.HEADER_WORDS;
      }
      if (record == DiskRecord.LABEL) {
         return DiabloDrive.LABEL_WORDS;
      }
      return DiabloDrive.DATA_WORDS;
   }

   public static long seekNanoseconds(int tracks) {
      return DiabloDrive.SEEK_SETTLING_NANOSECONDS
            + DiabloDrive.squareRoot(DiabloDrive.SEEK_NANOSECONDS_PER_ROOT_TRACK * DiabloDrive.SEEK_NANOSECONDS_PER_ROOT_TRACK * tracks);
   }

   public final void loadPack(DiskPack pack) {
      commitSector();
      _pack     = pack;
      _cylinder = 0;
      _head     = 0;
      _sector   = 0;
      loadSector();
   }

   public final boolean isLoaded() {
      return _pack != null;
   }

   public final int cylinders() {
      return _pack.geometry().cylinders();
   }

   public final DiabloModel model() {
      if (isLoaded() && cylinders() > DiabloDrive.DIABLO_31_CYLINDERS) {
         return _model44;
      }
      return _model31;
   }

   public final int cylinder() {
      return _cylinder;
   }

   public final void moveArmTo(int cylinder) {
      if (_cylinder == cylinder) {
         return;
      }
      commitSector();
      _cylinder = cylinder;
      loadSector();
   }

   public final void startSeek(int cylinder) {
      _destinationCylinder = cylinder;
      _seeking             = true;
   }

   public final boolean isSeeking() {
      return _seeking;
   }

   public final void endSeek() {
      moveArmTo(_destinationCylinder);
      _seeking = false;
   }

   public final void selectHead(int head) {
      if (_head == head) {
         return;
      }
      commitSector();
      _head = head;
      loadSector();
   }

   public final void selectSector(int sector) {
      commitSector();
      _sector = sector;
      loadSector();
   }

   public final short read(int wordTime) {
      return isLoaded() ? _words[wordTime] : DiabloDrive.NO_WORD;
   }

   public final void startRecord(DiskRecord record, int syncWordTime) {
      if (!isLoaded() || syncWordTime + 1 + DiabloDrive.wordsOf(record) >= DiabloDrive.WORD_TIMES) {
         return;
      }
      _syncWordTimes[record.getValue()] = syncWordTime;
      _words[syncWordTime]              = DiabloDrive.SYNC_WORD;
   }

   public final void write(int wordTime, short word) {
      if (!isLoaded() || wordTime >= DiabloDrive.WORD_TIMES) {
         return;
      }
      if (isRecordWord(wordTime)) {
         _words[wordTime] = word;
      }
      _modified = true;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt(_cylinder);
      writer.writeInt(_destinationCylinder);
      writer.writeBool(_seeking);
      writer.writeInt(_head);
      writer.writeInt(_sector);
      writer.writeBool(_modified);
      for (int record = 0; record < DiabloDrive.RECORDS; record++) {
         writer.writeInt(_syncWordTimes[record]);
      }
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         writer.writeWord(_words[wordTime]);
      }
   }

   public final void restoreFrom(SnapshotReader reader) {
      _cylinder            = reader.readInt();
      _destinationCylinder = reader.readInt();
      _seeking             = reader.readBool();
      _head                = reader.readInt();
      _sector              = reader.readInt();
      _modified            = reader.readBool();
      for (int record = 0; record < DiabloDrive.RECORDS; record++) {
         _syncWordTimes[record] = reader.readInt();
      }
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         _words[wordTime] = reader.readWord();
      }
   }

   public void dispose() {
   }

}
