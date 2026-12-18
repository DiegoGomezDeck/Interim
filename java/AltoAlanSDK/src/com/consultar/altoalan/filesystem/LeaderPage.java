package com.consultar.altoalan.filesystem;

import com.consultar.altoalan.disk.DiskPack;
import com.consultar.altoalan.disk.DiskRecord;

public class LeaderPage {

   private static final int CREATED_HIGH = 0;
   private static final int CREATED_LOW  = 1;
   private static final int WRITTEN_HIGH = 2;
   private static final int WRITTEN_LOW  = 3;
   private static final int NAME         = 6;
   private static final int BYTE_BITS    = 8;
   private static final int BYTE_MASK    = 0xFF;
   private static final int DOT          = '.';

   private DiskPack          _pack;
   private final DiskAddress _address;

   private short dataWord(int word) {
      return _pack.read(_address.cylinder(), _address.head(), _address.sector(), DiskRecord.DATA, word);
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

   private void BABEL_CANT_CONVERT_14() {
      BABEL_CANT_CONVERT("LeaderPage.hpp:32: A copy of DiskAddress with its implicit copy constructor (Java has none): use a const DiskAddress&, or write the copy constructor");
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
