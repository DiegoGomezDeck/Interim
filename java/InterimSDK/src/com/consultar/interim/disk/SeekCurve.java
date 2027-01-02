package com.consultar.interim.disk;

public class SeekCurve {

   private final long _settlingNanoseconds;
   private final long _nanosecondsPerRootTrack;
   private final long _nanosecondsPerTrack;

   private static long squareRoot(long number) {
      long root = number;
      long next = (root + 1) / 2;
      while (next < root) {
         root = next;
         next = (root + number / root) / 2;
      }
      return root;
   }

   public SeekCurve(long settlingNanoseconds, long nanosecondsPerRootTrack, long nanosecondsPerTrack) {
      _settlingNanoseconds     = settlingNanoseconds;
      _nanosecondsPerRootTrack = nanosecondsPerRootTrack;
      _nanosecondsPerTrack     = nanosecondsPerTrack;
   }

   public final long nanoseconds(int tracks) {
      return _settlingNanoseconds + SeekCurve.squareRoot(_nanosecondsPerRootTrack * _nanosecondsPerRootTrack * tracks)
            + _nanosecondsPerTrack * tracks;
   }

   public void dispose() {
   }

}
