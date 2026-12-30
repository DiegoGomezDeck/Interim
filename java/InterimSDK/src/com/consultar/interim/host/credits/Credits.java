package com.consultar.interim.host.credits;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Credits {

   // public Credits() { /* no implementation */ }

   public static String introduction() {
      return "The PROMs and disk packs that Interim runs are not part of it: they were written at Xerox PARC, and the people and sites below preserve and publish them. Follow the links to download the originals, on each site's own terms.";
   }

   public static List<Credit> all() {
      return new ArrayList<>(Arrays
            .asList(new Credit("Xerox PARC",
                  "Designed the Alto and wrote its microcode and its software, Smalltalk included. Paul McJones' guide tells who did what.",
                  "https://xeroxalto.computerhistory.org/xerox_alto_file_system_archive.html"),
                    new Credit("Computer History Museum",
                          "The Xerox PARC Alto file system archive: sources, documents, boot files and the CopyDisk images that several packs are built from. For private individuals and non-profit institutions.",
                          "https://xeroxalto.computerhistory.org/"),
                    new Credit("Computer History Museum: PARC archive",
                          "The Xerox PARC file system archive, a second one: the programs, sources, fonts, drawings and photographs that many packs are built from. Which ones is said below, where each pack comes from. For non-commercial use only.",
                          "https://xeroxparcarchive.computerhistory.org/"),
                    new Credit("Bitsavers: PROMs and packs",
                          "Al Kossow's archive: the PROM dumps of the Alto I and Alto II (firmware), disk pack images and the network boot games.",
                          "http://www.bitsavers.org/bits/Xerox/Alto/"),
                    new Credit("Bitsavers: manuals and schematics",
                          "The Alto Hardware Manual, the schematics, the software manuals and the PARC memos, scanned.",
                          "http://www.bitsavers.org/pdf/xerox/alto/"),
                    new Credit("alto_files",
                          "hsnaves' collection of disk packs, repaired ones among them, with the microcode sources and copies of the two archives above.",
                          "https://github.com/hsnaves/alto_files"),
                    new Credit("ContrAlto 2",
                          "Josh Dersch's Alto emulator, which Interim is compared with. It comes with PROMs and packs: Smalltalk-72, Smalltalk-76, Bravo X, games and the Spruce print server.",
                          "https://github.com/jdersch/Contralto2"),
                    new Credit("ContrAlto",
                          "The first ContrAlto, by the Living Computers: Museum + Labs, with a Smalltalk-76 pack for the Alto II XM and a blank Diablo 44 pack.",
                          "https://github.com/livingcomputermuseum/ContrAlto"),
                    new Credit("palo", "hsnaves' Alto tools. Its par builds packs from the museum's CopyDisk images and boot files.",
                          "https://github.com/hsnaves/palo"),
                    new Credit("altorb",
                          "An Alto emulator in Ruby, by its authors, who brought SHAZAM back: its menus, drawn again from a film of 1975, and the definitions and the correction of Smalltalk that it needs.",
                          "https://github.com/sumim/altorb")));
   }

   public void dispose() {
   }

}
