package com.consultar.interim.disk;

public class DiabloModel {

   public static final int         MODEL_44_WORD_TIMES                      = 359;
   public static final DiabloModel MODEL_31                                 = new DiabloModel(DiabloModel.MODEL_31_CYLINDERS,
         DiabloModel.MODEL_31_SECTOR_NANOSECONDS, DiabloModel.MODEL_31_WORD_NANOSECONDS, new SeekCurve(DiabloModel.MODEL_31_SEEK_SETTLING_NANOSECONDS,
               DiabloModel.MODEL_31_SEEK_NANOSECONDS_PER_ROOT_TRACK, DiabloModel.SEEK_NANOSECONDS_PER_TRACK));
   public static final DiabloModel MODEL_44                                 = new DiabloModel(DiabloModel.MODEL_44_CYLINDERS,
         DiabloModel.MODEL_44_SECTOR_NANOSECONDS, DiabloModel.MODEL_44_WORD_NANOSECONDS, new SeekCurve(DiabloModel.MODEL_44_SEEK_SETTLING_NANOSECONDS,
               DiabloModel.MODEL_44_SEEK_NANOSECONDS_PER_ROOT_TRACK, DiabloModel.SEEK_NANOSECONDS_PER_TRACK));
   private static final int        MODEL_31_WORD_TIMES                      = 347;
   private static final int        MODEL_31_CYLINDERS                       = 203;
   private static final int        MODEL_44_CYLINDERS                       = 406;
   private static final long       MODEL_31_SECTOR_NANOSECONDS              = 3333333;
   private static final long       MODEL_44_SECTOR_NANOSECONDS              = 2083333;
   private static final long       MODEL_31_WORD_NANOSECONDS                = DiabloModel.MODEL_31_SECTOR_NANOSECONDS
         / DiabloModel.MODEL_31_WORD_TIMES;
   private static final long       MODEL_44_WORD_NANOSECONDS                = 5800;
   private static final long       MODEL_31_SEEK_SETTLING_NANOSECONDS       = 15000000;
   private static final long       MODEL_44_SEEK_SETTLING_NANOSECONDS       = 8000000;
   private static final long       MODEL_31_SEEK_NANOSECONDS_PER_ROOT_TRACK = 8600000;
   private static final long       MODEL_44_SEEK_NANOSECONDS_PER_ROOT_TRACK = 3000000;
   private static final long       SEEK_NANOSECONDS_PER_TRACK               = 0;

   private final int       _cylinders;
   private final long      _sectorNanoseconds;
   private final long      _wordNanoseconds;
   private final SeekCurve _seekCurve;

   public DiabloModel(int cylinders, long sectorNanoseconds, long wordNanoseconds, final SeekCurve seekCurve) {
      _cylinders         = cylinders;
      _sectorNanoseconds = sectorNanoseconds;
      _wordNanoseconds   = wordNanoseconds;
      _seekCurve         = seekCurve;
   }

   public final int cylinders() {
      return _cylinders;
   }

   public final long sectorNanoseconds() {
      return _sectorNanoseconds;
   }

   public final long wordNanoseconds() {
      return _wordNanoseconds;
   }

   public final long seekNanoseconds(int tracks) {
      return _seekCurve.nanoseconds(tracks);
   }

   public void dispose() {
   }

}
