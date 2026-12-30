package com.consultar.interim.host.lobby;

import com.consultar.interim.host.room.LobbyIcon;
import com.consultar.interim.host.room.LobbyIcons;
import com.consultar.interim.host.room.RoomText;
import com.consultar.interim.shared.Background;
import com.consultar.interim.shared.ResourceFiles;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunText;
import java.util.ArrayList;
import java.util.List;

public class LobbyCard {

   private final Room                 _room;
   private final int                  _altoCount;
   private final ArrayList<LobbyIcon> _icons;
   private final ArrayList<String>    _missingPacks;
   private final String               _screenshot;

   private LobbyCard(final Room room, int altoCount, final String folder, final String restricted, ResourceFiles files) {
      _room         = room;
      _altoCount    = altoCount;
      _icons        = new ArrayList<>(LobbyIcons.of(room, room.snapshotsIn(restricted, files)));
      _missingPacks = new ArrayList<>(room.missingPacksIn(restricted, files));
      _screenshot   = room.hasScreenshotIn(folder, files) ? room.screenshotIn(folder) : "";
   }

   public static LobbyCard ofRoom(final Room room, final String folder, final String restricted, ResourceFiles files) {
      return new LobbyCard(room, room.size(), folder, restricted, files);
   }

   public static LobbyCard ofRun(final Room run, final String folder, final String restricted, ResourceFiles files) {
      return new LobbyCard(run, GlobalMembersLobbyCard.NOT_COUNTED, folder, restricted, files);
   }

   public final String name() {
      return _room.name();
   }

   public final String description() {
      return _room.description();
   }

   @Override
   public String toString() {
      return description();
   }

   public final int altoCount() {
      return _altoCount;
   }

   public final String altos() {
      return _altoCount == GlobalMembersLobbyCard.NOT_COUNTED ? "" : RoomText.altos(_room);
   }

   public final List<LobbyIcon> icons() {
      return _icons;
   }

   public final String backportLabel() {
      return _room.backportLabel();
   }

   public final String entry() {
      return _room.entry();
   }

   public final Background background() {
      return _room.background();
   }

   public final boolean isAvailable() {
      return _missingPacks.isEmpty();
   }

   public final String note() {
      return isAvailable() ? "" : RunText.notInTheApp(_missingPacks);
   }

   public final String explanation() {
      return isAvailable() ? "" : RunText.missingPacks(_missingPacks);
   }

   public final boolean hasScreenshot() {
      return !_screenshot.isEmpty();
   }

   public final String screenshot() {
      return _screenshot;
   }

   public void dispose() {
   }

}
