package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunText {

   private static final String IVY_PACK               = "ivy.dsk300";
   private static final String INDIGO_PACK            = "indigo.dsk300";
   private static final String TEX_PACK               = "tex.dsk44";
   private static final String MOCKINGBIRD_PACK       = "mockingbird.dsk44";
   private static final String STRAW_PACK             = "straw.dsk44";
   private static final String BEADS_PACK             = "beads.dsk44";
   private static final String SHAZAM_PACK            = "shazam.dsk";
   private static final String POPLAR_PACK            = "poplar.dsk44";
   private static final String BOUNCE_PACK            = "bounce.dsk";
   private static final String WOPR_PACK              = "wopr.dsk";
   private static final String FETCH_RESOURCES        = "./fetch-resources.sh";
   private static final String BUILD_IVY_PACK         = "./build-ivy-pack.sh";
   private static final String BUILD_INDIGO_PACK      = "./build-indigo-pack.sh";
   private static final String BUILD_TEX_PACK         = "./build-tex-pack.sh";
   private static final String BUILD_MOCKINGBIRD_PACK = "./build-mockingbird-pack.sh";
   private static final String BUILD_STRAW_PACK       = "./build-straw-pack.sh";
   private static final String BUILD_BEADS_PACK       = "./build-beads-pack.sh";
   private static final String BUILD_SHAZAM_PACK      = "./build-shazam-pack.sh";
   private static final String BUILD_POPLAR_PACK      = "./build-poplar-pack.sh";
   private static final String BUILD_BOUNCE_PACK      = "./build-bounce-pack.sh";
   private static final String BUILD_WOPR_PACK        = "./build-wopr-pack.sh";

   private static String fileOf(final String path) {
      return path.substring(path.lastIndexOf('/') + 1);
   }

   private static String namesOf(final List<String> packs) {
      String files = "";
      for (int index = 0; index < SharedConversions.toInt(packs.size()); index++) {
         files += (index == 0 ? "" : ", ") + RunText.fileOf(packs.get(SharedConversions.toIndex(index)));
      }
      return files;
   }

   private static String scriptFor(final String pack) {
      if (Objects.equals(RunText.fileOf(pack), RunText.IVY_PACK)) {
         return RunText.BUILD_IVY_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.INDIGO_PACK)) {
         return RunText.BUILD_INDIGO_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.TEX_PACK)) {
         return RunText.BUILD_TEX_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.MOCKINGBIRD_PACK)) {
         return RunText.BUILD_MOCKINGBIRD_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.STRAW_PACK)) {
         return RunText.BUILD_STRAW_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.BEADS_PACK)) {
         return RunText.BUILD_BEADS_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.SHAZAM_PACK)) {
         return RunText.BUILD_SHAZAM_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.POPLAR_PACK)) {
         return RunText.BUILD_POPLAR_PACK;
      }
      if (Objects.equals(RunText.fileOf(pack), RunText.BOUNCE_PACK)) {
         return RunText.BUILD_BOUNCE_PACK;
      }
      return Objects.equals(RunText.fileOf(pack), RunText.WOPR_PACK) ? RunText.BUILD_WOPR_PACK : RunText.FETCH_RESOURCES;
   }

   private static boolean makesOneOf(final String script, final List<String> packs) {
      for (int index = 0; index < SharedConversions.toInt(packs.size()); index++) {
         if (Objects.equals(RunText.scriptFor(packs.get(SharedConversions.toIndex(index))), script)) {
            return true;
         }
      }
      return false;
   }

   private static String withScript(final String scripts, final String script, final List<String> packs) {
      if (!RunText.makesOneOf(script, packs)) {
         return scripts;
      }
      return scripts.isEmpty() ? script : scripts + ", then " + script;
   }

   private static String scriptsFor(final List<String> packs) {
      final String fetch       = RunText.withScript("", RunText.FETCH_RESOURCES, packs);
      final String ivy         = RunText.withScript(fetch, RunText.BUILD_IVY_PACK, packs);
      final String indigo      = RunText.withScript(ivy, RunText.BUILD_INDIGO_PACK, packs);
      final String tex         = RunText.withScript(indigo, RunText.BUILD_TEX_PACK, packs);
      final String mockingbird = RunText.withScript(tex, RunText.BUILD_MOCKINGBIRD_PACK, packs);
      final String straw       = RunText.withScript(mockingbird, RunText.BUILD_STRAW_PACK, packs);
      final String beads       = RunText.withScript(straw, RunText.BUILD_BEADS_PACK, packs);
      final String shazam      = RunText.withScript(beads, RunText.BUILD_SHAZAM_PACK, packs);
      final String poplar      = RunText.withScript(shazam, RunText.BUILD_POPLAR_PACK, packs);
      final String bounce      = RunText.withScript(poplar, RunText.BUILD_BOUNCE_PACK, packs);
      return RunText.withScript(bounce, RunText.BUILD_WOPR_PACK, packs);
   }

   public static String builtWithout(final List<String> packs) {
      return "the app was built without " + RunText.namesOf(packs);
   }

   public static String missingPacks(final List<String> packs) {
      return "The app was built without " + RunText.namesOf(packs) + ".\n\nRun " + RunText.scriptsFor(packs)
            + " and, when it ends, build the app again.";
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
