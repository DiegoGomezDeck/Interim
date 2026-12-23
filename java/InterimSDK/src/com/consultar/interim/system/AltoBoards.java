package com.consultar.interim.system;

public class AltoBoards {

   private final boolean _trident;
   private final boolean _orbit;

   public static AltoBoards none() {
      return new AltoBoards(false, false);
   }

   public static AltoBoards withTrident() {
      return new AltoBoards(true, false);
   }

   public static AltoBoards withOrbit() {
      return new AltoBoards(false, true);
   }

   public static AltoBoards withTridentAndOrbit() {
      return new AltoBoards(true, true);
   }

   public AltoBoards(boolean trident, boolean orbit) {
      _trident = trident;
      _orbit   = orbit;
   }

   public final boolean hasTrident() {
      return _trident;
   }

   public final boolean hasOrbit() {
      return _orbit;
   }

   public void dispose() {
   }

}
