package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunText {

   private static final String IVY_PACK        = "ivy.dsk300";
   private static final String FETCH_RESOURCES = "./fetch-resources.sh";
   private static final String BUILD_IVY_PACK  = "./build-ivy-pack.sh";

   private static String pack(int unit, final String path) {
      final String file = path.isEmpty() ? "none" : RunText.fileOf(path);
      return "drive " + String.valueOf(unit) + ": " + file;
   }

   private static String fileOf(final String path) {
      return path.substring(path.lastIndexOf('/') + 1);
   }

   private static String scriptsFor(final List<String> packs) {
      boolean isIvyMissing     = false;
      boolean isAnotherMissing = false;
      for (int index = 0; index < SharedConversions.toInt(packs.size()); index++) {
         final boolean isIvy = Objects.equals(RunText.fileOf(packs.get(SharedConversions.toIndex(index))), RunText.IVY_PACK);
         isIvyMissing     = isIvyMissing || isIvy;
         isAnotherMissing = isAnotherMissing || !isIvy;
      }
      if (isIvyMissing && isAnotherMissing) {
         return RunText.FETCH_RESOURCES + ", then " + RunText.BUILD_IVY_PACK;
      }
      return isIvyMissing ? RunText.BUILD_IVY_PACK : RunText.FETCH_RESOURCES;
   }

   public static List<String> details(final Run run) {
      ArrayList<String> details = new ArrayList<>();
      details.add(run.systemName());
      details.add(run.controlRAM() + " control RAM");
      details.add(RunText.pack(0, run.drive0()));
      if (run.hasDrive1()) {
         details.add(RunText.pack(1, run.drive1()));
      }
      return details;
   }

   public static String missingPacks(final List<String> packs) {
      String files = "";
      for (int index = 0; index < SharedConversions.toInt(packs.size()); index++) {
         files += (index == 0 ? "" : ", ") + RunText.fileOf(packs.get(SharedConversions.toIndex(index)));
      }
      return "The app was built without " + files + ".\n\nRun " + RunText.scriptsFor(packs) + " and, when it ends, build the app again.";
   }

   public static String notInTheApp(final List<String> packs) {
      return "Not in the app: " + RunText.scriptsFor(packs) + ", then build again";
   }

   public static String notOnTheServer(final String pack) {
      ArrayList<String> packs = new ArrayList<>();
      packs.add(pack);
      return "Run " + RunText.scriptsFor(packs) + " and then ./serve-wasm.sh again.";
   }

   public void dispose() {
   }

}
