package com.consultar.interim.host.room;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class CableLight {

   private ArrayList<DeviceWork> _transceivers;

   private boolean hasOneAt(DeviceWork work) {
      for (final DeviceWork transceiver : _transceivers) {
         if (transceiver == work) {
            return true;
         }
      }
      return false;
   }

   public CableLight(int machines) {
      _transceivers = new ArrayList<>();
      for (int machine = 0; machine < machines; machine++) {
         _transceivers.add(DeviceWork.IDLE);
      }
   }

   public final void show(int machine, DeviceWork transceiver) {
      _transceivers.set(SharedConversions.toIndex(machine), transceiver);
   }

   public final boolean isOn() {
      return hasOneAt(DeviceWork.TAKING_IN) || hasOneAt(DeviceWork.GIVING_OUT) || hasOneAt(DeviceWork.COLLIDING);
   }

   public final int color() {
      return hasOneAt(DeviceWork.COLLIDING) ? DrawingColors.CLASHING : DrawingColors.INCOMING;
   }

   public void dispose() {
   }

}
