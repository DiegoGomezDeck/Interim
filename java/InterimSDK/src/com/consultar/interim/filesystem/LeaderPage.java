package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskAddress;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskRecord;

public class LeaderPage {

   private static final int CREATED_HIGH = 0;
   private static final int CREATED_LOW  = 1;
   private static final int WRITTEN_HIGH = 2;
   private static final int WRITTEN_LOW  = 3;
   private static final int NAME         = 6;
   private static final int BYTE_BITS    = 8;
   private static final int BYTE_MASK    = 0xFF;
   private static final int DOT          = '.';

   private DiskPack  _pack;
   private final int _vda;

   private short dataWord(int word) {
      final DiskAddress address = DiskAddress.fromVDA(_vda);
      return _pack.read(address.cylinder(), address.head(), address.sector(), DiskRecord.DATA, word);
   }

   private int nameByte(int index) {
      final short word = dataWord(LeaderPage.NAME + index / 2);
      if (index % 2 == 0) {
         return (word & 0xFFFF) >> LeaderPage.BYTE_BITS;
      }
      return word & 0xFFFF & LeaderPage.BYTE_MASK;
   }

   private int bcplLength() {
      return nameByte(0);
   }

   private boolean endsInDot() {
      return bcplLength() > 0 && nameByte(bcplLength()) == LeaderPage.DOT;
   }

   public LeaderPage(DiskPack pack, final DiskAddress address) {
      _pack = pack;
      _vda  = address.vda();
   }

   public final AltoTime created() {
      return new AltoTime(dataWord(LeaderPage.CREATED_HIGH), dataWord(LeaderPage.CREATED_LOW));
   }

   public final AltoTime written() {
      return new AltoTime(dataWord(LeaderPage.WRITTEN_HIGH), dataWord(LeaderPage.WRITTEN_LOW));
   }

   public final int nameLength() {
      return endsInDot() ? bcplLength() - 1 : bcplLength();
   }

   public final int nameCharacter(int index) {
      return nameByte(index + 1);
   }

   public void dispose() {
   }

}
