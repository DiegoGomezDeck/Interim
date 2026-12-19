package com.consultar.interim.filesystem;

import com.consultar.interim.disk.DiskAddress;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.words.Word16Field;

public class SysDir {

   private static final int         LEADER_VDA      = 1;
   private static final int         FILE_TYPE       = 1;
   private static final int         LEADER_VDA_WORD = 5;
   private static final Word16Field TYPE            = new Word16Field(10, 6);
   private static final Word16Field LENGTH          = new Word16Field(0, 10);

   private DiskPack  _pack;
   private FileWords _words;
   private boolean   _hasNext;
   private boolean   _isAtEnd;
   private int       _nextLeaderVDA;

   private void findNextFile() {
      _hasNext = false;
      while (!_hasNext && !_isAtEnd && _words.hasNext()) {
         readEntry();
      }
   }

   private void readEntry() {
      final short header = _words.next();
      final int   length = SysDir.LENGTH.extractFrom(header);
      _isAtEnd = length == 0;
      for (int word = 1; word < length && _words.hasNext(); word++) {
         final short value = _words.next();
         if (word == SysDir.LEADER_VDA_WORD) {
            _nextLeaderVDA = value & 0xFFFF;
            _hasNext       = SysDir.TYPE.extractFrom(header) == SysDir.FILE_TYPE;
         }
      }
   }

   public SysDir(DiskPack pack) {
      _pack          = pack;
      _words         = new FileWords(pack, DiskAddress.fromVDA(SysDir.LEADER_VDA));
      _hasNext       = false;
      _isAtEnd       = false;
      _nextLeaderVDA = 0;
      findNextFile();
   }

   public final boolean hasNext() {
      return _hasNext;
   }

   public final AltoFile next() {
      final AltoFile file = new AltoFile(_pack, DiskAddress.fromVDA(_nextLeaderVDA));
      findNextFile();
      return file;
   }

   public void dispose() {
   }

}
