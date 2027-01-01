package com.consultar.interim.platform.snapshots;

import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RoomJSON;
import com.consultar.interim.shared.SetupJSON;
import com.consultar.interim.shared.SetupValues;
import java.util.Objects;

public class RoomFile {

   private String _demo;
   private String _json;

   private static String folderOf(final String path) {
      final int separator = path.lastIndexOf(GlobalMembersRoomFile.SEPARATOR);
      return separator == -1 ? "" : path.substring(0, 0 + separator);
   }

   private static String nameIn(final String path) {
      final int separator = path.lastIndexOf(GlobalMembersRoomFile.SEPARATOR);
      return separator == -1 ? path : path.substring(separator + 1);
   }

   private static boolean isAName(final String part) {
      return !part.isEmpty() && !Objects.equals(part, ".") && !Objects.equals(part, "..");
   }

   public RoomFile(final String demo, final String json) {
      _demo = demo;
      _json = json;
   }

   public static RoomFile at(final String path, final String json) {
      final String folder = RoomFile.nameIn(RoomFile.folderOf(path));
      final String name   = RoomFile.nameIn(path);
      if (!RoomFile.isAName(name)) {
         return new RoomFile(GlobalMembersRoomFile.UNNAMED, json);
      }
      return new RoomFile(RoomFile.isAName(folder) ? folder + GlobalMembersRoomFile.SEPARATOR + name : name, json);
   }

   public final String demo() {
      return _demo;
   }

   public final String json() {
      return _json;
   }

   public final boolean isReadable() {
      try {
         room();
         return true;
      }
      catch (final IllegalArgumentException ignored1) {
         return false;
      }
   }

   public final Room room() {
      return RoomJSON.read(RoomFile.nameIn(_demo), _json);
   }

   public final RoomFile withSetup(final SetupValues setup) {
      return new RoomFile(_demo, SetupJSON.putIn(_json, setup));
   }

   public void dispose() {
   }

}
