package com.consultar.interim.host.log;

import com.consultar.interim.host.room.SearchedText;
import com.consultar.interim.host.session.Speed;
import com.consultar.interim.host.session.SpeedText;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.SharedMath;
import com.consultar.interim.shared.TextPrefix;

public class LogText {

   private static String starts(final Room room, final String start) {
      return LogText.of("room " + LogText.quoted(room.name()) + " starts, " + String.valueOf(room.size()) + (room.size() == 1 ? " Alto" : " Altos")
            + ", from " + start);
   }

   private static String quoted(final String name) {
      return "\"" + name + "\"";
   }

   private static String rounded(double number) {
      return String.valueOf(SharedMath.roundToInt(number));
   }

   public static String of(final String event) {
      return GlobalMembersLogText.PREFIX + event;
   }

   public static String version(final String version) {
      final String line = TextPrefix.upTo(version, version.indexOf('\n'));
      return LogText.of(line.isEmpty() ? line : SearchedText.folded(line.substring(0, 0 + 1)) + line.substring(1));
   }

   public static String startsFromScratch(final Room room) {
      return LogText.starts(room, "scratch");
   }

   public static String startsFromSnapshot(final Room room, final String snapshot) {
      return LogText.starts(room, "the snapshot " + LogText.quoted(snapshot));
   }

   public static String notStarted(final String reason) {
      return LogText.of("room not started: " + reason);
   }

   public static String ready(final String alto, double millis) {
      return LogText.of(alto + " is ready in " + LogText.rounded(millis) + GlobalMembersLogText.MILLIS);
   }

   public static String slow(final Speed speed) {
      return LogText.of("room is slow: " + SpeedText.ratio(speed) + " real time");
   }

   public static String backToRealTime(double slowMillis) {
      return LogText.of("room is back to real time after " + LogText.rounded(slowMillis / GlobalMembersLogText.MILLIS_PER_SECOND) + " s");
   }

   public static String halted(final String alto, final String reason, long cycles) {
      return LogText.of(HaltText.of(alto, reason, cycles));
   }

   public static String hostWaited(double millis) {
      return LogText.of("the screen and the input waited for the Altos " + LogText.rounded(millis) + GlobalMembersLogText.MILLIS);
   }

   public static String snapshotSaved(final String snapshot) {
      return LogText.of("snapshot " + LogText.quoted(snapshot) + " saved");
   }

   public static String snapshotNotSaved(final String reason) {
      return LogText.of("snapshot not saved: " + reason);
   }

   public static String snapshotRefused(final String snapshot, final String reason) {
      return LogText.of("snapshot " + LogText.quoted(snapshot) + " refused: " + reason);
   }

   public static String peerJoined(final String address) {
      return LogText.of("peer " + address + " joined the cable");
   }

   public static String peerLeft(final String address) {
      return LogText.of("peer " + address + " left the cable");
   }

   public static String couldNotSendTo(final String peer) {
      return LogText.of("could not send a packet to " + peer);
   }

   public void dispose() {
   }

}
