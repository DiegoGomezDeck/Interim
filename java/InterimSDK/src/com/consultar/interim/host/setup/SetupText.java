package com.consultar.interim.host.setup;

import com.consultar.interim.shared.SetupSetting;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Objects;

public class SetupText {

   private static final String SNAPSHOT = "snapshot";
   private static final String DEMO     = "demo";

   private final String _proposer;

   private SetupText(final String proposer) {
      _proposer = proposer;
   }

   private static String capitalized(final String word) {
      return Objects.equals(word, SetupText.SNAPSHOT) ? "Snapshot" : "Demo";
   }

   public static SetupText ofASnapshot() {
      return new SetupText(SetupText.SNAPSHOT);
   }

   public static SetupText ofADemo() {
      return new SetupText(SetupText.DEMO);
   }

   public static String title() {
      return "Setup";
   }

   public static String lookAndSound() {
      return "Look and sound";
   }

   public static String nothingRuns() {
      return "Nothing runs until START.";
   }

   public static String start() {
      return "START";
   }

   public static String done() {
      return "Done";
   }

   public static String skip() {
      return "Skip Setup next time";
   }

   public static String aboutSkipping(boolean choosesAStart) {
      return choosesAStart ? "The room runs as soon as you choose a start" : "This demo starts at once";
   }

   public static String wordLabel(final String word) {
      final ArrayList<String> words  = new ArrayList<>(Arrays.asList(SetupSetting.ON, SetupSetting.OFF, "screen", "keyboard", "whole", "room",
                                                                     "black", "gray", "white", "beige", "dither", "none"));
      final ArrayList<String> labels = new ArrayList<>(
            Arrays.asList("on", "off", "Screen", "With keyboard", "Whole Alto", "Original", "Black", "Gray", "White", "Beige", "Dither", "None"));
      for (int index = 0; index < SharedConversions.toInt(words.size()); index++) {
         if (Objects.equals(words.get(SharedConversions.toIndex(index)), word)) {
            return labels.get(SharedConversions.toIndex(index));
         }
      }
      return word;
   }

   public final String origin(SetupOrigin origin) {
      if (origin == SetupOrigin.YOURS) {
         return "Yours";
      }
      if (origin == SetupOrigin.PROPOSED) {
         return "As this " + _proposer + " proposes";
      }
      return origin == SetupOrigin.LAST_DEMO ? "As in your last demo" : "";
   }

   public final String comesWith() {
      return "This " + _proposer + " comes with ";
   }

   public final String differences(int differences) {
      return differences == 1 ? "1 setting that is not yours" : String.valueOf(differences) + " settings that are not yours";
   }

   public final String yoursAreKept() {
      return "Yours are kept unless you take them.";
   }

   public final String take() {
      return "Use the " + _proposer + "\u2019s";
   }

   public static String takeYoursBack() {
      return "Back to yours";
   }

   public final String proposed(final RoomSetup setup, final String setting) {
      return setup.differs(setting) ? SetupText.capitalized(_proposer) + ": " + SetupText.wordLabel(setup.proposal().word(setting)) : "";
   }

   public final String staysOff() {
      return "Off, as in your last demo. This one proposes it on.";
   }

   public void dispose() {
   }

}
