package com.consultar.interim.host.credits;

import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class Origins {

   private static final String ALTO_FILES   = "alto_files";
   private static final String BITSAVERS    = "Bitsavers: PROMs and packs";
   private static final String CHM          = "Computer History Museum";
   private static final String CONTRALTO    = "ContrAlto";
   private static final String CONTRALTO_2  = "ContrAlto 2";
   private static final String PARC_ARCHIVE = "Computer History Museum: PARC archive";

   private static Origin pack(final String path, final String site, final String account, final String link) {
      return new Origin(path, path.substring(path.lastIndexOf('/') + 1), site, account, link);
   }

   private static Origin good(final String name, final String site, final String account, final String link) {
      return Origins.pack(GlobalMembersOrigins.GOOD_PACKS + name, site, account, link);
   }

   private static Origin fromContrAlto2(final String name) {
      return Origins.pack(GlobalMembersOrigins.CONTRALTO_2_PACKS + name, Origins.CONTRALTO_2, GlobalMembersOrigins.AS_IT_IS,
                          GlobalMembersOrigins.CONTRALTO_2_DISKS + name);
   }

   private static Origin fromContrAlto(final String name) {
      return Origins.good(name, Origins.CONTRALTO, GlobalMembersOrigins.AS_IT_IS, GlobalMembersOrigins.CONTRALTO_SITE + name);
   }

   private static Origin fromAltoFiles(final String name) {
      return Origins.good(name, Origins.ALTO_FILES, GlobalMembersOrigins.AS_IT_IS, GlobalMembersOrigins.ALTO_FILES_SITE + "disks/good/" + name);
   }

   private static Origin repairedByAltoFiles(final String name) {
      return Origins.pack(GlobalMembersOrigins.REPAIRED_PACKS + name, Origins.ALTO_FILES, "The disk image that alto_files repaired, as it is there.",
                          GlobalMembersOrigins.ALTO_FILES_SITE + "disks/fixed/" + name);
   }

   private static Origin fromBitsavers(final String name, final String file) {
      return Origins.good(name, Origins.BITSAVERS, "The disk image, from alto_files' copy of Bitsavers.",
                          GlobalMembersOrigins.ALTO_FILES_SITE + "bitsavers/disk_images/" + file);
   }

   private static Origin convertedFromCHM(final String name, final String image) {
      return Origins.good(name, Origins.CHM, "Converted from the CopyDisk image " + image.substring(image.lastIndexOf('/') + 1) + ".",
                          GlobalMembersOrigins.CHM_SITE + image + GlobalMembersOrigins.FILES_OF_A_PACK);
   }

   private static Origin copiedFromCHM(final String name, final String image) {
      return Origins.good(name, Origins.CHM,
                          "Assembled by Interim: the files of the CopyDisk image " + image.substring(image.lastIndexOf('/') + 1)
                                + ", which is of 14 sectors, on a pack with the OS of alto_files' os20.16.empty.dsk.",
                          GlobalMembersOrigins.CHM_SITE + image + GlobalMembersOrigins.FILES_OF_A_PACK);
   }

   private static Origin assembledFrom(final String name, final String site, final String files, final String link) {
      return Origins.good(name, site, "Assembled by Interim: " + files + ", on a pack with the OS of alto_files' os20.16.empty.dsk.", link);
   }

   private static List<String> packsOf(final Run run) {
      ArrayList<String>       packs    = new ArrayList<>(Arrays.asList(run.drive0(), run.drive1()));
      final ArrayList<String> tridents = new ArrayList<>(run.tridents());
      packs.addAll(tridents);
      return packs;
   }

   private static boolean has(final List<Origin> origins, final String path) {
      for (final Origin origin : origins) {
         if (Objects.equals(origin.path(), path)) {
            return true;
         }
      }
      return false;
   }

   private static void addOnce(List<Origin> origins, final List<Origin> known, final String path) {
      if (Origins.has(origins, path)) {
         return;
      }
      for (final Origin origin : known) {
         if (Objects.equals(origin.path(), path)) {
            origins.add(origin);
            return;
         }
      }
   }

   // public Origins() { /* no implementation */ }

   public static String introduction() {
      return "Interim runs a copy of each of these packs and PROMs. This is where each one was taken from, and what was done to it. They are the work of Xerox PARC, not of Interim, and its license does not cover them.";
   }

   public static List<Origin> packs() {
      return new ArrayList<>(Arrays
            .asList(Origins.fromContrAlto2("animation.dsk"), Origins.fromContrAlto2("bcpl.dsk"), Origins.fromContrAlto2("bravox54.dsk"),
                    Origins.fromContrAlto2("diag.dsk"), Origins.fromContrAlto2("games.dsk"), Origins.fromContrAlto2("music.dsk"),
                    Origins.fromContrAlto2("nonprog.dsk"), Origins.fromContrAlto2("xmsmall.dsk"),
                    Origins
                          .good("pygmalion.dsk", Origins.CONTRALTO_2,
                                "Assembled by Interim: the Smalltalk-72 of animation.dsk, with Pygmalion, typed in from the listing in the thesis of David Canfield Smith, whose work it is, and changed by Interim to run.",
                                GlobalMembersOrigins.PYGMALION),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "shazam.dsk", Origins.CONTRALTO_2,
                                "Made by Interim: the Smalltalk-72 of animation.dsk, whose drawing part an Alto compiles again with a correction of altorb, and SHAZAM, of the same disk, with the definitions and the menu pictures that altorb wrote and drew in the place of the lost ones. The movie of the basketball is of music.dsk.",
                                GlobalMembersOrigins.CONTRALTO_2_DISKS + "animation.dsk"),
                    Origins
                          .good("simpulafns.dsk", Origins.CONTRALTO_2,
                                "Assembled by Interim: the Smalltalk-72 of animation.dsk, with SIMPULAFNS, typed in from a listing of PARC of January 1977 that the Computer History Museum keeps, with three characters changed, and three lines of the Smalltalk-72 manual of 1976.",
                                GlobalMembersOrigins.SIMPULAFNS),
                    Origins.good("spruce-server.dsk", Origins.CONTRALTO_2, GlobalMembersOrigins.AS_IT_IS, GlobalMembersOrigins.SPRUCE_SERVER),
                    Origins.pack(GlobalMembersOrigins.TRIDENT_PACKS + "spruce-server.dsk300", Origins.CONTRALTO_2, "The disk image, unzipped.",
                                 GlobalMembersOrigins.CONTRALTO_2_DISKS + "spruce-server-t300.zip"),
                    Origins.fromContrAlto("diablo44-blank.dsk44"), Origins.fromContrAlto("xmst76.dsk44"), Origins.fromAltoFiles("allgames.dsk"),
                    Origins.fromAltoFiles("bravox.dsk"), Origins.fromAltoFiles("Clark-Games.dsk"), Origins.fromAltoFiles("experimental.dsk"),
                    Origins
                          .good("blackjack.dsk", Origins.ALTO_FILES,
                                "Assembled by Interim: the typeface Clarity14, from the Computer History Museum, and bjfont, the pictures of the cards, drawn by Interim in the place of the lost ones, on a copy of alto_files' games.dsk.",
                                GlobalMembersOrigins.BLACKJACK),
                    Origins.good("games-alto-files.dsk", Origins.ALTO_FILES, GlobalMembersOrigins.AS_IT_IS,
                                 GlobalMembersOrigins.ALTO_FILES_SITE + "disks/good/games.dsk"),
                    Origins.fromAltoFiles("gamesb.dsk"), Origins.fromAltoFiles("gsl.dsk"), Origins.fromAltoFiles("Josh.dsk"),
                    Origins.fromAltoFiles("os20.16.empty.dsk"), Origins.fromAltoFiles("st76.dsk"), Origins.fromAltoFiles("st80.dsk"),
                    Origins.fromAltoFiles("tdisk4.dsk"), Origins.fromAltoFiles("tdisk8.dsk"), Origins.repairedByAltoFiles("os12.5.empty.dsk"),
                    Origins.repairedByAltoFiles("st76boot.dsk"), Origins.repairedByAltoFiles("st76experiment.dsk"),
                    Origins.fromBitsavers("animbkup.dsk", "lcm/animbkup.zip"), Origins.fromBitsavers("asprstlk.dsk", "asprstlk.dsk.Z"),
                    Origins.fromBitsavers("diags.dsk", "chm/diags.zip"), Origins.fromBitsavers("maststlk.dsk", "maststlk.dsk.Z"),
                    Origins.fromBitsavers("spruce-server-1.dsk", "lcm/spruce-server-dp0.dsk"),
                    Origins.fromBitsavers("spruce-server-2.dsk", "lcm/spruce-server-dp1.dsk"), Origins.fromBitsavers("st80src.dsk", "st80src.dsk.Z"),
                    Origins
                          .pack(GlobalMembersOrigins.REPAIRED_PACKS + "stancsl.dsk", Origins.BITSAVERS,
                                "The disk image, from alto_files' copy of Bitsavers, with a damaged sector of its Executive repaired from the museum's copy of that program.",
                                GlobalMembersOrigins.ALTO_FILES_SITE + "bitsavers/disk_images/stancsl.dsk.Z"),
                    Origins.assembledFrom("netboot-games.dsk44", Origins.BITSAVERS,
                                          "the boot files of the games in Alto_Netboot_Files.zip, from alto_files' copy of Bitsavers",
                                          GlobalMembersOrigins.ALTO_FILES_SITE + "bitsavers/Alto_Netboot_Files.zip"),
                    Origins.convertedFromCHM("BcplProg.dsk", "Indigo/BasicDisks/BcplProg.BFS!13"),
                    Origins.convertedFromCHM("BoggsIFSScavDisk.dsk", "Indigo/IFS/BoggsIFSScavDisk.copydisk!1"),
                    Origins.convertedFromCHM("BravoX-BFS.dsk", "Indigo/BasicDisks/BravoX.BFS!2"),
                    Origins.convertedFromCHM("IFS.dsk", "Indigo/BasicDisks/IFS.BFS!3"),
                    Origins.good("Johnsson-3KRamTest-DP0.dsk", Origins.CHM, "Converted from the CopyDisk image Johnsson-3KRamTest-DP0.altodisk!1.",
                                 GlobalMembersOrigins.CHM_SITE + "Indigo/CSLCopyDisk/.index.html"),
                    Origins.convertedFromCHM("Johnsson-3KRamTest-DP1.dsk", "Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1"),
                    Origins.convertedFromCHM("Mesa5-DP0.dsk44", "Indigo/BasicDisks/Mesa5.bfs!1"),
                    Origins.convertedFromCHM("Mesa5-DP1.dsk44", "Indigo/BasicDisks/Mesa5.bfs!1"),
                    Origins.convertedFromCHM("MesaProg.dsk", "Indigo/BasicDisks/MesaProg.BFS!12"),
                    Origins.convertedFromCHM("NonProg-BFS.dsk", "Indigo/BasicDisks/NonProg.BFS!16"),
                    Origins.convertedFromCHM("OneDiskLily.dsk", "_cd8_/grapevine/onedisklily.bfs!1"),
                    Origins.convertedFromCHM("ProofReader.dsk", "Indigo/BasicDisks/ProofReader.BFS!12"),
                    Origins.copiedFromCHM("mesa6.dsk44", "Indigo/BasicDisks/Mesa6-14.bfs!4"),
                    Origins.copiedFromCHM("st80-dec80.dsk44", "Indigo/BasicDisks/Smalltalk14.bfs!1"),
                    Origins.assembledFrom("alto-boots.dsk44", Origins.CHM, "boot files, most of them of Io/Murray",
                                          GlobalMembersOrigins.CHM_SITE + "Io/Murray/.index.html"),
                    Origins.assembledFrom("crumple.dsk", Origins.CHM, "Crumple, Bravo and three fonts, with a user.cm and a letter of Interim",
                                          GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins.assembledFrom("dds.dsk", Origins.CHM, "DDS, Bravo and three fonts, with a user.cm, four memos and two recipes of Interim",
                                          GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins.assembledFrom("ale.dsk", Origins.CHM, "ALE and Details.ale, the plan of a kitchen that came with it",
                                          GlobalMembersOrigins.CHM_SITE + "Ivy/Sweet/Alto/ALE/.index.html"),
                    Origins.assembledFrom("fog.dsk", Origins.CHM, "Laurel 6 and Fog, with a Laurel.Profile, a fable and a speech of Lincoln",
                                          GlobalMembersOrigins.CHM_SITE + "Indigo/DMS/Laurel/6/.index.html"),
                    Origins.assembledFrom("fred.dsk", Origins.CHM, "FRED, PrePress, Bravo and three fonts, with a user.cm of Interim",
                                          GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins
                          .assembledFrom("gateway.dsk44", Origins.CHM,
                                         "the Alto Gateway, Mesa and the boot files of Io/Murray, with a configuration and a directory of names of Interim",
                                         GlobalMembersOrigins.CHM_SITE + "Ibis/AltoGateway/.index.html"),
                    Origins.assembledFrom("gateway-display-off.dsk44", Origins.CHM,
                                          "the files of gateway.dsk44, with a configuration of Interim that turns the display off",
                                          GlobalMembersOrigins.CHM_SITE + "Ibis/AltoGateway/.index.html"),
                    Origins.assembledFrom("gateway-indigo.dsk44", Origins.CHM,
                                          "the files of gateway-display-off.dsk44, with a directory of names of Interim that has Indigo",
                                          GlobalMembersOrigins.CHM_SITE + "Ibis/AltoGateway/.index.html"),
                    Origins.assembledFrom("gateway-net-14.dsk44", Origins.CHM,
                                          "the files of gateway.dsk44, with a configuration of Interim that puts it on net 14",
                                          GlobalMembersOrigins.CHM_SITE + "Ibis/AltoGateway/.index.html"),
                    Origins
                          .good("menuedit.dsk", Origins.CHM,
                                "Assembled by Interim: MenuEdit and three files it needs, with a program of Interim, on a copy of alto_files' bcpl.dsk.",
                                GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins
                          .good("messenger.dsk", Origins.CHM,
                                "Assembled by Interim: Messenger and the DMT of Easter of 1981 from Bitsavers' Alto_Netboot_Files.zip, with a user.cm of Interim, on a copy of alto_files' diag.dsk.",
                                GlobalMembersOrigins.CHM_SITE + "Io/Murray/.index.html"),
                    Origins
                          .good("office.dsk", Origins.CHM,
                                "Assembled by Interim: a Laurel.Profile of Interim, with the printer and the tune of new mail, on a copy of alto_files' nonprog.dsk.",
                                GlobalMembersOrigins.ALTO_FILES_SITE),
                    Origins.assembledFrom("st76-boots.dsk44", Origins.CHM, "boot files of Smalltalk-76 and of two calendars",
                                          GlobalMembersOrigins.CHM_SITE + "Filene/Smalltalk-76/.index.html"),
                    Origins.assembledFrom("viewdata.dsk", Origins.CHM, "ViewData, with a table of Interim for it to draw",
                                          GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.TRIDENT_PACKS + "ivy.dsk300", Origins.CHM,
                                "Made by Interim: a blank pack that Xerox's own TFU and IFS, on IFS.dsk, certified and initialized, where the users of the demos were created and the documents of Poppy and the photographs, from the PARC archive, were stored.",
                                GlobalMembersOrigins.CHM_SITE + "Indigo/BasicDisks/IFS.BFS!3" + GlobalMembersOrigins.FILES_OF_A_PACK),
                    Origins
                          .pack(GlobalMembersOrigins.TRIDENT_PACKS + "indigo.dsk300", Origins.CHM,
                                "Made by Interim: a blank pack that Xerox's own TFU and IFS, on IFS.dsk, certified and initialized, where the files that NpDisk.cm, Xerox's list for a new disk, asks for were stored: from the museum's Alto archive, and from alto_files' nonprog.dsk the forms and the widths of the fonts.",
                                GlobalMembersOrigins.CHM_SITE + "_cd8_/alto/.index.html"),
                    Origins
                          .assembledFrom("font-sampler.dsk", Origins.PARC_ARCHIVE,
                                         "PARC's font sampler and the widths of its fonts, with Bravo and ten fonts from the museum's Alto archive, and a page and a user.cm of Interim, on a copy of spruce-server.dsk without two of its documents",
                                         GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/fonts/.index.html"),
                    Origins.assembledFrom("griffin.dsk", Origins.PARC_ARCHIVE, "Griffin, its fonts and its drawings",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/griffin/.index.html"),
                    Origins.assembledFrom("jam.dsk", Origins.PARC_ARCHIVE, "JaM, its font and its programs",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/jam/.index.html"),
                    Origins.assembledFrom("laurel-jam.dsk", Origins.PARC_ARCHIVE,
                                          "Laurel 6 and the JaM that runs in it, with a Laurel.Profile and a letter of Interim",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/jam/laurel/.index.html"),
                    Origins
                          .assembledFrom("simmos.dsk", Origins.PARC_ARCHIVE,
                                         "SimMOS, JaM and the circuit bobrow.sim, with Mesa, and a shift register and the inputs of the circuit, of Interim",
                                         GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/da/simmos/.index.html"),
                    Origins.assembledFrom("tajo.dsk", Origins.PARC_ARCHIVE, "SmallAltoTajo and Blow, with its list of chips, and Mesa",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/dandelion/cpe/sddpromtools/.index.html"),
                    Origins
                          .assembledFrom("loom.dsk", Origins.PARC_ARCHIVE,
                                         "Loom and its pattern, with the RunMesa and the font of Mesa 5, and the Tools environment that the Chess.run of games.dsk has inside",
                                         GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/sweet/alto/13jun.dm!1_/.index.html"),
                    Origins
                          .assembledFrom("symmetry.dsk", Origins.PARC_ARCHIVE,
                                         "17 pages of symmetry patterns, with a command file of Interim, on a copy of spruce-server.dsk without two of its documents",
                                         GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/jds/escher/.index.html"),
                    Origins
                          .assembledFrom("kids.dsk", Origins.PARC_ARCHIVE,
                                         "Maze, Puzzle and Math, with Mesa and the widths of the fonts, and a list of words of Interim, on a copy of spruce-server.dsk without two of its documents",
                                         GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/sweet/kids/.index.html"),
                    Origins.assembledFrom("laurel-programs.dsk", Origins.PARC_ARCHIVE, "Laurel 6.1, BASIC and Kal, with a Laurel.Profile of Interim",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/dms/laurel/6.1/user/.index.html"),
                    Origins.assembledFrom("laurel-grapevine.dsk", Origins.PARC_ARCHIVE,
                                          "Laurel 6.1, Maintain, NameMatch, RemoteTTY and Chat, with a Laurel.Profile of Interim",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/dms/laurel/6.1/user/.index.html"),
                    Origins.assembledFrom("ledger.dsk", Origins.PARC_ARCHIVE,
                                          "Ledger, with Mesa and Bravo, a user.cm and invented accounts of Interim",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/sweet/alto/ledger/.index.html"),
                    Origins.assembledFrom("poppy.dsk", Origins.PARC_ARCHIVE, "Poppy, its font and its documents",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/poppy/.index.html"),
                    Origins.assembledFrom("cholla.dsk", Origins.PARC_ARCHIVE,
                                          "Cholla and an original recipe of its furnaces, with a lot of wafers and a form invented for Interim",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "cherry/cholla/2.0/c/.index.html"),
                    Origins.good("sil.dsk", Origins.PARC_ARCHIVE,
                                 "Assembled by Interim: three drawings of the optical mouse, on a copy of the repaired stancsl.dsk, which has Sil.",
                                 GlobalMembersOrigins.PARC_ARCHIVE_SITE + "phylum/omouse/sil/.index.html"),
                    Origins.assembledFrom("optical-mouse.dsk", Origins.PARC_ARCHIVE,
                                          "a drawing of the chip of the optical mouse and SIF, with the Icarus of the repaired stancsl.dsk",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "phylum/omouse/.index.html"),
                    Origins.assembledFrom("speech-chip.dsk", Origins.PARC_ARCHIVE,
                                          "the drawing of Synth, a chip for speech, with the Icarus of the repaired stancsl.dsk",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/speech/synth/.index.html"),
                    Origins.assembledFrom("network-watch.dsk", Origins.PARC_ARCHIVE, "GateControl and PupWatch",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/portola/gatecontrol/.index.html"),
                    Origins.assembledFrom("ugh.dsk", Origins.PARC_ARCHIVE, "UGH, and an outline of ours",
                                          GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/sweet/alto/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "tex.dsk44", Origins.PARC_ARCHIVE,
                                "Made by Interim: the sources of TeX in Mesa, with changes of ours in three files, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with the widths of the fonts of the Dover.",
                                GlobalMembersOrigins.PARC_ARCHIVE_SITE + "cyan/tex/mesatex79sources/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "mockingbird.dsk44", Origins.PARC_ARCHIVE,
                                "Made by Interim: the sources of Mockingbird in Mesa, written for the Dorado, with changes of ours in three files to run on an Alto, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with the scores that came with it.",
                                GlobalMembersOrigins.PARC_ARCHIVE_SITE + "_cd8_/mockingbird/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "straw.dsk44", Origins.PARC_ARCHIVE,
                                "Made by Interim: the sources of Straw in Mesa, with changes of ours in six files and five modules of ours, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with two pages of PARC and a photograph of Interim.",
                                GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/straw/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "beads.dsk44", Origins.PARC_ARCHIVE,
                                "Made by Interim: the sources of Beads in Mesa, with no change, compiled and bound on an Alto by Xerox's own Mesa 5, from Mesa5-DP0.dsk44 and Mesa5-DP1.dsk44, with four drawings of PARC.",
                                GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/beads/.index.html"),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "telesil.dsk44", Origins.PARC_ARCHIVE,
                                "Made by Interim: the sources of TeleSil in Mesa, of 1977, adapted to a later Mesa, with changes of ours in seven files and seven modules of ours, compiled and bound on an Alto by Xerox's own Mesa 6, from mesa6.dsk44, with the pictures that came with it.",
                                GlobalMembersOrigins.PARC_ARCHIVE_SITE + "indigo/telesil/.index.html"),
                    Origins
                          .good("grapevine-dp0.dsk", Origins.PARC_ARCHIVE,
                                "Converted from the CopyDisk image PrimevalServer.bfs!1, of two drives: this is drive 0 of the Grapevine server Chelois, as it was found.",
                                GlobalMembersOrigins.GRAPEVINE),
                    Origins
                          .good("grapevine-dp1.dsk", Origins.PARC_ARCHIVE,
                                "Converted from the CopyDisk image PrimevalServer.bfs!1, of two drives: this is drive 1 of the Grapevine server Chelois, as it was found.",
                                GlobalMembersOrigins.GRAPEVINE),
                    Origins
                          .good("grapevine-new-dp0.dsk", Origins.PARC_ARCHIVE,
                                "Assembled by Interim: grapevine-dp0.dsk without the files of its registry index, queues and mailboxes, as the manual of Grapevine's administrators says for a new server.",
                                GlobalMembersOrigins.GRAPEVINE),
                    Origins
                          .good("grapevine-first-dp0.dsk", Origins.PARC_ARCHIVE,
                                "Assembled by Interim: grapevine-new-dp0.dsk with RegRestart.bcd, which Mesa's debugger needs to make the registry of the first server of a network.",
                                GlobalMembersOrigins.GRAPEVINE),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "poplar.dsk44", Origins.CHM,
                                "Made by Interim: the listing of Poplar of July 1979, printed at PARC and copied from the pictures of its pages, with corrections in two modules and file access and small pieces of ours in the place of the lost ones, compiled and bound on an Alto by Xerox's own Mesa 5, from Mesa5-DP0.dsk44 and Mesa5-DP1.dsk44.",
                                GlobalMembersOrigins.POPLAR),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "bounce.dsk", Origins.PARC_ARCHIVE,
                                "Made by Interim: the listing of BOUNCE, printed at PARC in June 1975 and copied from the pictures of its pages, with the process primitives in the sources of Gypsy and small pieces of ours in the place of the lost ones, compiled and joined on an Alto by Xerox's own BCPL, from bcpl.dsk.",
                                GlobalMembersOrigins.BOUNCE),
                    Origins
                          .pack(GlobalMembersOrigins.DIABLO_PACKS + "wopr.dsk", Origins.PARC_ARCHIVE,
                                "Made by Interim: WOPR, a new program of ours of 2027 that learns tic-tac-toe, compiled and joined on an Alto by Xerox's own BCPL, from bcpl.dsk.",
                                GlobalMembersOrigins.WOPR),
                    Origins.good("gypsy.dsk", Origins.PARC_ARCHIVE,
                                 "Assembled by Interim: the files of Gypsy, on a copy of ContrAlto 2's music.dsk, whose OS is of 1975.",
                                 GlobalMembersOrigins.PARC_ARCHIVE_SITE + "ivy/fiala/bitblt/mott/.index.html")));
   }

   public static List<Origin> proms() {
      return new ArrayList<>(Arrays
            .asList(new Origin(GlobalMembersOrigins.ALTO_II_XM, "PROMs of the Alto II XM", Origins.CONTRALTO_2,
                  "The microcode PROMs U52 to U75, the constant PROMs C0 to C3 and the dispatch PROM ACSOURCE.OLD, as they are there. All but U70 are, byte for byte, dumps that Bitsavers has too.",
                  GlobalMembersOrigins.CONTRALTO_2_ROMS + "AltoII"),
                    new Origin(GlobalMembersOrigins.ALTO_I, "PROMs of the Alto I", Origins.CONTRALTO_2,
                          "The 32 microcode PROMs, the 4 constant PROMs and the dispatch PROM ACSOURCE.NEW, as they are there. All but ACSOURCE.NEW are, byte for byte, the dumps that Bitsavers has.",
                          GlobalMembersOrigins.CONTRALTO_2_ROMS + "AltoI")));
   }

   public static List<Origin> all() {
      List<Origin>       origins = Origins.packs();
      final List<Origin> proms   = Origins.proms();
      origins.addAll(proms);
      return origins;
   }

   public static List<Origin> of(final Room room) {
      final List<Origin> known   = Origins.all();
      ArrayList<Origin>  origins = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         for (final String pack : Origins.packsOf(room.machine(machine).run())) {
            Origins.addOnce(origins, known, pack);
         }
      }
      for (int machine = 0; machine < room.size(); machine++) {
         final Run run = room.machine(machine).run();
         if (!run.hasOwnROMs()) {
            Origins.addOnce(origins, known, run.systemName());
         }
      }
      return origins;
   }

   public void dispose() {
   }

}
