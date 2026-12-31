package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class SoundWaves {

   private static final double LEAST_REACH      = 22;
   private static final double REACH_OF_A_FRAME = 0.55;

   private PagePoint           _centre;
   private double              _nearest;
   private double              _farthest;
   private ArrayList<PageRect> _covers;

   private SoundWaves() {
      _centre   = new PagePoint(0, 0);
      _nearest  = 0;
      _farthest = 0;
      _covers   = new ArrayList<>();
   }

   public static final double LINE = 2.5;

   public SoundWaves(final PageRect device, final PagePoint centre, final List<PageRect> covers) {
      _centre   = centre;
      _nearest  = Math.min(device.width(), device.height()) / 2;
      _farthest = _nearest + Math.max(SoundWaves.LEAST_REACH, SoundWaves.REACH_OF_A_FRAME * Math.max(device.width(), device.height()));
      _covers   = new ArrayList<>(covers);
   }

   public static SoundWaves none() {
      return new SoundWaves();
   }

   public final PagePoint centre() {
      return _centre;
   }

   public final double nearest() {
      return _nearest;
   }

   public final double farthest() {
      return _farthest;
   }

   public final List<PageRect> covers() {
      return _covers;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof SoundWaves)) {
         return false;
      }
      final SoundWaves other = (SoundWaves) object;
      return _centre.equals(other._centre) && _nearest == other._nearest && _farthest == other._farthest && _covers.equals(other._covers);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_centre);
      hash = 31 * hash + Double.hashCode(_nearest + 0.0);
      hash = 31 * hash + Double.hashCode(_farthest + 0.0);
      hash = 31 * hash + Objects.hashCode(_covers);
      return hash;
   }

   public void dispose() {
   }

}
