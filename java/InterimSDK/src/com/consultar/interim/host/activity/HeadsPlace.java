package com.consultar.interim.host.activity;

import com.consultar.interim.activity.DiskActivity;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class HeadsPlace {

   private static final int CYLINDER_DIGITS = 3;
   private static final int SECTOR_DIGITS   = 2;

   public static List<String> of(final DiabloLights lights) {
      if (!lights.isLoaded()) {
         return new ArrayList<>(Arrays.asList("no pack"));
      }
      if (lights.cylinder() == DiskActivity.UNKNOWN) {
         return new ArrayList<>(Arrays.asList("loaded"));
      }
      return new ArrayList<>(Arrays.asList("cylinder " + RightAlignedDigits.of(String.valueOf(lights.cylinder()), HeadsPlace.CYLINDER_DIGITS),
                                           "head " + String.valueOf(lights.head()),
                                           "sector " + RightAlignedDigits.of(String.valueOf(lights.sector()), HeadsPlace.SECTOR_DIGITS)));
   }

   public void dispose() {
   }

}
