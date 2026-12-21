package com.consultar.interim.disk;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class DiabloDrive {

   public static final int    WORD_TIMES                      = 347;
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

   private DiskPack _pack;
   private int      _cylinder;
   private int      _destinationCylinder;
   private boolean  _seeking;
   private int      _head;
   private int      _sector;
   private boolean  _modified;
   private short[]  _words = new short[347];

   private void loadSector() {
      if (!isLoaded()) {
         return;
      }
      loadRecord(DiskRecord.HEADER);
      loadRecord(DiskRecord.LABEL);
      loadRecord(DiskRecord.DATA);
   }

   private void loadRecord(DiskRecord record) {
      final int sync     = DiabloDrive.syncWordTime(record);
      final int words    = DiabloDrive.wordsOf(record);
      int       checksum = DiabloDrive.CHECKSUM_SEED & 0xFFFF;
      _words[sync] = DiabloDrive.SYNC_WORD;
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
      commitRecord(DiskRecord.HEADER);
      commitRecord(DiskRecord.LABEL);
      commitRecord(DiskRecord.DATA);
   }

   private void commitRecord(DiskRecord record) {
      final int sync  = DiabloDrive.syncWordTime(record);
      final int words = DiabloDrive.wordsOf(record);
      for (int index = 0; index < words; index++) {
         _pack.write(_cylinder, _head, _sector, record, words - 1 - index, _words[sync + 1 + index]);
      }
   }

   private static boolean isRecordWord(int wordTime) {
      return DiabloDrive.isRecordWordOf(wordTime, DiskRecord.HEADER) || DiabloDrive.isRecordWordOf(wordTime, DiskRecord.LABEL)
            || DiabloDrive.isRecordWordOf(wordTime, DiskRecord.DATA);
   }

   private static boolean isRecordWordOf(int wordTime, DiskRecord record) {
      final int sync = DiabloDrive.syncWordTime(record);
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
      _pack                = null;
      _cylinder            = 0;
      _destinationCylinder = 0;
      _seeking             = false;
      _head                = 0;
      _sector              = 0;
      _modified            = false;
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         _words[wordTime] = DiabloDrive.NO_WORD;
      }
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
      return _pack.cylinders();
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

   public final void write(int wordTime, short word) {
      if (!isLoaded() || wordTime >= DiabloDrive.WORD_TIMES) {
         return;
      }
      if (DiabloDrive.isRecordWord(wordTime)) {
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
      for (int wordTime = 0; wordTime < DiabloDrive.WORD_TIMES; wordTime++) {
         _words[wordTime] = reader.readWord();
      }
   }

   public void dispose() {
   }

}
