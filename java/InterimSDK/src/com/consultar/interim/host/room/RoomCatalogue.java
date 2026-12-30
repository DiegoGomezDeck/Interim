package com.consultar.interim.host.room;

import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RoomJSON;
import com.consultar.interim.shared.RunCatalogue;
import com.consultar.interim.shared.RunFolder;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RoomCatalogue {

   private ArrayList<String> _files;
   private ArrayList<Room>   _rooms;
   private ArrayList<String> _problems;

   private void addAll(RunFolder folder) {
      for (final String file : RunCatalogue.catalogueFiles(folder)) {
         add(folder, file);
      }
   }

   private void add(RunFolder folder, final String file) {
      try {
         _rooms.add(RoomJSON.read(file, folder.text(file)));
         _files.add(file);
      }
      catch (final RuntimeException refused) {
         _problems.add(refused.getMessage());
      }
   }

   public RoomCatalogue(RunFolder folder) {
      _files    = new ArrayList<>();
      _rooms    = new ArrayList<>();
      _problems = new ArrayList<>();
      try {
         addAll(folder);
      }
      catch (final RuntimeException unlisted) {
         _problems.add(unlisted.getMessage());
      }
   }

   public final int size() {
      return SharedConversions.toInt(_rooms.size());
   }

   public final String file(int index) {
      return _files.get(SharedConversions.toIndex(index));
   }

   public final Room room(int index) {
      return _rooms.get(SharedConversions.toIndex(index));
   }

   public final List<String> problems() {
      return _problems;
   }

   public void dispose() {
   }

}
