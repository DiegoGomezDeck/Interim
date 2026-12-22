package com.consultar.interim.disk;

public class PackGeometry {

   public static final PackGeometry T80  = new PackGeometry(815, 5, 9);
   public static final PackGeometry T300 = new PackGeometry(815, 19, 9);

   private int _cylinders;
   private int _heads;
   private int _sectors;

   public PackGeometry(int cylinders, int heads, int sectors) {
      _cylinders = cylinders;
      _heads     = heads;
      _sectors   = sectors;
   }

   public final int cylinders() {
      return _cylinders;
   }

   public final int heads() {
      return _heads;
   }

   public final int sectors() {
      return _sectors;
   }

   public final int sectorIndex(int cylinder, int head, int sector) {
      return (cylinder * _heads + head) * _sectors + sector;
   }

   public final int sectorCount() {
      return _cylinders * _heads * _sectors;
   }

   public void dispose() {
   }

}
