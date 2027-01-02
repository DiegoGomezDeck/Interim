package com.consultar.interim.trident;

import com.consultar.interim.disk.PackGeometry;
import com.consultar.interim.disk.SeekCurve;

public class TridentModel {

   public static final TridentModel T80                                  = new TridentModel(new SeekCurve(TridentModel.T80_SEEK_SETTLING_NANOSECONDS,
         TridentModel.T80_SEEK_NANOSECONDS_PER_ROOT_TRACK, TridentModel.T80_SEEK_NANOSECONDS_PER_TRACK));
   public static final TridentModel T300                                 = new TridentModel(new SeekCurve(TridentModel.T300_SEEK_SETTLING_NANOSECONDS,
         TridentModel.T300_SEEK_NANOSECONDS_PER_ROOT_TRACK, TridentModel.T300_SEEK_NANOSECONDS_PER_TRACK));
   private static final int         T80_HEADS                            = 5;
   private static final long        T80_SEEK_SETTLING_NANOSECONDS        = 4859250;
   private static final long        T300_SEEK_SETTLING_NANOSECONDS       = 4477906;
   private static final long        T80_SEEK_NANOSECONDS_PER_ROOT_TRACK  = 1118350;
   private static final long        T300_SEEK_NANOSECONDS_PER_ROOT_TRACK = 1513060;
   private static final long        T80_SEEK_NANOSECONDS_PER_TRACK       = 22400;
   private static final long        T300_SEEK_NANOSECONDS_PER_TRACK      = 9034;

   private final SeekCurve _seekCurve;

   public TridentModel(final SeekCurve seekCurve) {
      _seekCurve = seekCurve;
   }

   public static TridentModel of(final PackGeometry geometry) {
      return geometry.heads() > TridentModel.T80_HEADS ? TridentModel.T300 : TridentModel.T80;
   }

   public final long seekNanoseconds(int tracks) {
      return _seekCurve.nanoseconds(tracks);
   }

   public void dispose() {
   }

}
