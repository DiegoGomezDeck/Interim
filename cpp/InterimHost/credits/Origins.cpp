#include "Origins.hpp"


const std::string Origins::ALTO_FILES   = "alto_files";
const std::string Origins::BITSAVERS    = "Bitsavers: PROMs and packs";
const std::string Origins::CHM          = "Computer History Museum";
const std::string Origins::CONTRALTO    = "ContrAlto";
const std::string Origins::CONTRALTO_2  = "ContrAlto 2";
const std::string Origins::PARC_ARCHIVE = "Computer History Museum: PARC archive";

static const std::string DIABLO_PACKS      = "disks/diablo/";
static const std::string GOOD_PACKS        = "disks/diablo/good/";
static const std::string REPAIRED_PACKS    = "disks/diablo/repaired/";
static const std::string TRIDENT_PACKS     = "disks/trident/";
static const std::string CONTRALTO_2_PACKS = "contralto2/Disks/";
static const std::string FILES_OF_A_PACK   = "_/.index.html";
static const std::string ALTO_I            = "Alto I";
static const std::string ALTO_II_XM        = "Alto II XM";
static const std::string AS_IT_IS          = "The disk image, as it is there.";

static const std::string CHM_SITE          = "https://xeroxalto.computerhistory.org/";
static const std::string PARC_ARCHIVE_SITE = "https://xeroxparcarchive.computerhistory.org/";
static const std::string ALTO_FILES_SITE   = "https://github.com/hsnaves/alto_files/blob/04de73a891b9ff0d2f9b8d4824d3349e50c86ca5/";
static const std::string CONTRALTO_SITE    = "https://github.com/livingcomputermuseum/ContrAlto/blob/9d1cd933382458c38ab19830fcf66efb6d4fc5bf/Contralto/Disk/";
static const std::string CONTRALTO_2_DISKS = "https://github.com/jdersch/Contralto2/blob/e3681fbc30d129172b4c306aaee8c4e71ae1a458/Contralto/Disks/";
static const std::string CONTRALTO_2_ROMS  = "https://github.com/jdersch/Contralto2/tree/e3681fbc30d129172b4c306aaee8c4e71ae1a458/ContraltoLib/ROM/";
static const std::string GRAPEVINE         = PARC_ARCHIVE_SITE + "indigo/grapevine/.index.html";
static const std::string PYGMALION         = "https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries/alto/pygmalion";
static const std::string BLACKJACK         = "https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries/alto/blackjack";
static const std::string BOUNCE            = "https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries/alto/bounce";
static const std::string WOPR              = "https://github.com/DiegoGomezDeck/Interim/tree/main/bcpl/wopr";
static const std::string POPLAR            = "https://github.com/DiegoGomezDeck/Interim/tree/main/recoveries/alto/poplar";
static const std::string SIMPULAFNS        = "https://archive.computerhistory.org/resources/access/text/2024/02/102805414-05-01-acc.pdf";
static const std::string SPRUCE_SERVER     = "https://github.com/jdersch/Contralto2/blob/158729572672b2c39f45021a352ae6a5a37c71a2/Contralto/Disks/spruce-server.dsk";

std::string Origins::introduction() {
  return "Interim runs a copy of each of these packs and PROMs. This is where each one was taken from, and what was done to it. "
         "They are the work of Xerox PARC, not of Interim, and its license does not cover them.";
}

std::vector<Origin> Origins::packs() {
  return {
    fromContrAlto2("animation.dsk"),
    fromContrAlto2("bcpl.dsk"),
    fromContrAlto2("bravox54.dsk"),
    fromContrAlto2("diag.dsk"),
    fromContrAlto2("games.dsk"),
    fromContrAlto2("music.dsk"),
    fromContrAlto2("nonprog.dsk"),
    fromContrAlto2("xmsmall.dsk"),
    good("pygmalion.dsk", CONTRALTO_2, "Assembled by Interim: the Smalltalk-72 of animation.dsk, with Pygmalion, typed in from the listing in the thesis of David Canfield Smith, whose work it is, and changed by Interim to run.", PYGMALION),
    pack(DIABLO_PACKS + "shazam.dsk", CONTRALTO_2, "Made by Interim: the Smalltalk-72 of animation.dsk, whose drawing part an Alto compiles again with a correction of altorb, and SHAZAM, of the same disk, with the definitions and the menu pictures that altorb wrote and drew in the place of the lost ones. The movie of the basketball is of music.dsk.", CONTRALTO_2_DISKS + "animation.dsk"),
    good("simpulafns.dsk", CONTRALTO_2, "Assembled by Interim: the Smalltalk-72 of animation.dsk, with SIMPULAFNS, typed in from a listing of PARC of January 1977 that the Computer History Museum keeps, with three characters changed, and three lines of the Smalltalk-72 manual of 1976.", SIMPULAFNS),
    good("spruce-server.dsk", CONTRALTO_2, AS_IT_IS, SPRUCE_SERVER),
    pack(TRIDENT_PACKS + "spruce-server.dsk300", CONTRALTO_2, "The disk image, unzipped.", CONTRALTO_2_DISKS + "spruce-server-t300.zip"),
    fromContrAlto("diablo44-blank.dsk44"),
    fromContrAlto("xmst76.dsk44"),
    fromAltoFiles("allgames.dsk"),
    fromAltoFiles("bravox.dsk"),
    fromAltoFiles("Clark-Games.dsk"),
    fromAltoFiles("experimental.dsk"),
    good("blackjack.dsk", ALTO_FILES, "Assembled by Interim: the typeface Clarity14, from the Computer History Museum, and bjfont, the pictures of the cards, drawn by Interim in the place of the lost ones, on a copy of alto_files' games.dsk.", BLACKJACK),
    good("games-alto-files.dsk", ALTO_FILES, AS_IT_IS, ALTO_FILES_SITE + "disks/good/games.dsk"),
    fromAltoFiles("gamesb.dsk"),
    fromAltoFiles("gsl.dsk"),
    fromAltoFiles("Josh.dsk"),
    fromAltoFiles("os20.16.empty.dsk"),
    fromAltoFiles("st76.dsk"),
    fromAltoFiles("st80.dsk"),
    fromAltoFiles("tdisk4.dsk"),
    fromAltoFiles("tdisk8.dsk"),
    repairedByAltoFiles("os12.5.empty.dsk"),
    repairedByAltoFiles("st76boot.dsk"),
    repairedByAltoFiles("st76experiment.dsk"),
    fromBitsavers("animbkup.dsk", "lcm/animbkup.zip"),
    fromBitsavers("asprstlk.dsk", "asprstlk.dsk.Z"),
    fromBitsavers("diags.dsk", "chm/diags.zip"),
    fromBitsavers("maststlk.dsk", "maststlk.dsk.Z"),
    fromBitsavers("spruce-server-1.dsk", "lcm/spruce-server-dp0.dsk"),
    fromBitsavers("spruce-server-2.dsk", "lcm/spruce-server-dp1.dsk"),
    fromBitsavers("st80src.dsk", "st80src.dsk.Z"),
    pack(REPAIRED_PACKS + "stancsl.dsk", BITSAVERS, "The disk image, from alto_files' copy of Bitsavers, with a damaged sector of its Executive repaired from the museum's copy of that program.",
         ALTO_FILES_SITE + "bitsavers/disk_images/stancsl.dsk.Z"),
    assembledFrom("netboot-games.dsk44", BITSAVERS, "the boot files of the games in Alto_Netboot_Files.zip, from alto_files' copy of Bitsavers", ALTO_FILES_SITE + "bitsavers/Alto_Netboot_Files.zip"),
    convertedFromCHM("BcplProg.dsk", "Indigo/BasicDisks/BcplProg.BFS!13"),
    convertedFromCHM("BoggsIFSScavDisk.dsk", "Indigo/IFS/BoggsIFSScavDisk.copydisk!1"),
    convertedFromCHM("BravoX-BFS.dsk", "Indigo/BasicDisks/BravoX.BFS!2"),
    convertedFromCHM("IFS.dsk", "Indigo/BasicDisks/IFS.BFS!3"),
    good("Johnsson-3KRamTest-DP0.dsk", CHM, "Converted from the CopyDisk image Johnsson-3KRamTest-DP0.altodisk!1.", CHM_SITE + "Indigo/CSLCopyDisk/.index.html"),
    convertedFromCHM("Johnsson-3KRamTest-DP1.dsk", "Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1"),
    convertedFromCHM("Mesa5-DP0.dsk44", "Indigo/BasicDisks/Mesa5.bfs!1"),
    convertedFromCHM("Mesa5-DP1.dsk44", "Indigo/BasicDisks/Mesa5.bfs!1"),
    convertedFromCHM("MesaProg.dsk", "Indigo/BasicDisks/MesaProg.BFS!12"),
    convertedFromCHM("NonProg-BFS.dsk", "Indigo/BasicDisks/NonProg.BFS!16"),
    convertedFromCHM("OneDiskLily.dsk", "_cd8_/grapevine/onedisklily.bfs!1"),
    convertedFromCHM("ProofReader.dsk", "Indigo/BasicDisks/ProofReader.BFS!12"),
    copiedFromCHM("mesa6.dsk44", "Indigo/BasicDisks/Mesa6-14.bfs!4"),
    copiedFromCHM("st80-dec80.dsk44", "Indigo/BasicDisks/Smalltalk14.bfs!1"),
    assembledFrom("alto-boots.dsk44", CHM, "boot files, most of them of Io/Murray", CHM_SITE + "Io/Murray/.index.html"),
    assembledFrom("crumple.dsk", CHM, "Crumple, Bravo and three fonts, with a user.cm and a letter of Interim", CHM_SITE + "_cd8_/alto/.index.html"),
    assembledFrom("dds.dsk", CHM, "DDS, Bravo and three fonts, with a user.cm, four memos and two recipes of Interim", CHM_SITE + "_cd8_/alto/.index.html"),
    assembledFrom("ale.dsk", CHM, "ALE and Details.ale, the plan of a kitchen that came with it", CHM_SITE + "Ivy/Sweet/Alto/ALE/.index.html"),
    assembledFrom("fog.dsk", CHM, "Laurel 6 and Fog, with a Laurel.Profile, a fable and a speech of Lincoln", CHM_SITE + "Indigo/DMS/Laurel/6/.index.html"),
    assembledFrom("fred.dsk", CHM, "FRED, PrePress, Bravo and three fonts, with a user.cm of Interim", CHM_SITE + "_cd8_/alto/.index.html"),
    assembledFrom("gateway.dsk44", CHM, "the Alto Gateway, Mesa and the boot files of Io/Murray, with a configuration and a directory of names of Interim", CHM_SITE + "Ibis/AltoGateway/.index.html"),
    assembledFrom("gateway-display-off.dsk44", CHM, "the files of gateway.dsk44, with a configuration of Interim that turns the display off", CHM_SITE + "Ibis/AltoGateway/.index.html"),
    assembledFrom("gateway-indigo.dsk44", CHM, "the files of gateway-display-off.dsk44, with a directory of names of Interim that has Indigo", CHM_SITE + "Ibis/AltoGateway/.index.html"),
    assembledFrom("gateway-net-14.dsk44", CHM, "the files of gateway.dsk44, with a configuration of Interim that puts it on net 14", CHM_SITE + "Ibis/AltoGateway/.index.html"),
    good("menuedit.dsk", CHM, "Assembled by Interim: MenuEdit and three files it needs, with a program of Interim, on a copy of alto_files' bcpl.dsk.", CHM_SITE + "_cd8_/alto/.index.html"),
    good("messenger.dsk", CHM, "Assembled by Interim: Messenger and the DMT of Easter of 1981 from Bitsavers' Alto_Netboot_Files.zip, with a user.cm of Interim, on a copy of alto_files' diag.dsk.", CHM_SITE + "Io/Murray/.index.html"),
    good("office.dsk", CHM, "Assembled by Interim: a Laurel.Profile of Interim, with the printer and the tune of new mail, on a copy of alto_files' nonprog.dsk.", ALTO_FILES_SITE),
    assembledFrom("st76-boots.dsk44", CHM, "boot files of Smalltalk-76 and of two calendars", CHM_SITE + "Filene/Smalltalk-76/.index.html"),
    assembledFrom("viewdata.dsk", CHM, "ViewData, with a table of Interim for it to draw", CHM_SITE + "_cd8_/alto/.index.html"),
    pack(TRIDENT_PACKS + "ivy.dsk300", CHM, "Made by Interim: a blank pack that Xerox's own TFU and IFS, on IFS.dsk, certified and initialized, where the users of the demos were created and the documents of Poppy and the photographs, from the PARC archive, were stored.",
         CHM_SITE + "Indigo/BasicDisks/IFS.BFS!3" + FILES_OF_A_PACK),
    pack(TRIDENT_PACKS + "indigo.dsk300", CHM, "Made by Interim: a blank pack that Xerox's own TFU and IFS, on IFS.dsk, certified and initialized, where the files that NpDisk.cm, Xerox's list for a new disk, asks for were stored: from the museum's Alto archive, and from alto_files' nonprog.dsk the forms and the widths of the fonts.",
         CHM_SITE + "_cd8_/alto/.index.html"),
    assembledFrom("font-sampler.dsk", PARC_ARCHIVE, "PARC's font sampler and the widths of its fonts, with Bravo and ten fonts from the museum's Alto archive, and a page and a user.cm of Interim, on a copy of spruce-server.dsk without two of its documents", PARC_ARCHIVE_SITE + "indigo/fonts/.index.html"),
    assembledFrom("griffin.dsk", PARC_ARCHIVE, "Griffin, its fonts and its drawings", PARC_ARCHIVE_SITE + "indigo/griffin/.index.html"),
    assembledFrom("jam.dsk", PARC_ARCHIVE, "JaM, its font and its programs", PARC_ARCHIVE_SITE + "indigo/jam/.index.html"),
    assembledFrom("laurel-jam.dsk", PARC_ARCHIVE, "Laurel 6 and the JaM that runs in it, with a Laurel.Profile and a letter of Interim", PARC_ARCHIVE_SITE + "indigo/jam/laurel/.index.html"),
    assembledFrom("simmos.dsk", PARC_ARCHIVE, "SimMOS, JaM and the circuit bobrow.sim, with Mesa, and a shift register and the inputs of the circuit, of Interim", PARC_ARCHIVE_SITE + "indigo/da/simmos/.index.html"),
    assembledFrom("tajo.dsk", PARC_ARCHIVE, "SmallAltoTajo and Blow, with its list of chips, and Mesa", PARC_ARCHIVE_SITE + "indigo/dandelion/cpe/sddpromtools/.index.html"),
    assembledFrom("loom.dsk", PARC_ARCHIVE, "Loom and its pattern, with the RunMesa and the font of Mesa 5, and the Tools environment that the Chess.run of games.dsk has inside", PARC_ARCHIVE_SITE + "ivy/sweet/alto/13jun.dm!1_/.index.html"),
    assembledFrom("symmetry.dsk", PARC_ARCHIVE, "17 pages of symmetry patterns, with a command file of Interim, on a copy of spruce-server.dsk without two of its documents", PARC_ARCHIVE_SITE + "indigo/jds/escher/.index.html"),
    assembledFrom("kids.dsk", PARC_ARCHIVE, "Maze, Puzzle and Math, with Mesa and the widths of the fonts, and a list of words of Interim, on a copy of spruce-server.dsk without two of its documents", PARC_ARCHIVE_SITE + "ivy/sweet/kids/.index.html"),
    assembledFrom("laurel-programs.dsk", PARC_ARCHIVE, "Laurel 6.1, BASIC and Kal, with a Laurel.Profile of Interim", PARC_ARCHIVE_SITE + "indigo/dms/laurel/6.1/user/.index.html"),
    assembledFrom("laurel-grapevine.dsk", PARC_ARCHIVE, "Laurel 6.1, Maintain, NameMatch, RemoteTTY and Chat, with a Laurel.Profile of Interim", PARC_ARCHIVE_SITE + "indigo/dms/laurel/6.1/user/.index.html"),
    assembledFrom("ledger.dsk", PARC_ARCHIVE, "Ledger, with Mesa and Bravo, a user.cm and invented accounts of Interim", PARC_ARCHIVE_SITE + "ivy/sweet/alto/ledger/.index.html"),
    assembledFrom("poppy.dsk", PARC_ARCHIVE, "Poppy, its font and its documents", PARC_ARCHIVE_SITE + "ivy/poppy/.index.html"),
    assembledFrom("cholla.dsk", PARC_ARCHIVE, "Cholla and an original recipe of its furnaces, with a lot of wafers and a form invented for Interim", PARC_ARCHIVE_SITE + "cherry/cholla/2.0/c/.index.html"),
    good("sil.dsk", PARC_ARCHIVE, "Assembled by Interim: three drawings of the optical mouse, on a copy of the repaired stancsl.dsk, which has Sil.", PARC_ARCHIVE_SITE + "phylum/omouse/sil/.index.html"),
    assembledFrom("optical-mouse.dsk", PARC_ARCHIVE, "a drawing of the chip of the optical mouse and SIF, with the Icarus of the repaired stancsl.dsk", PARC_ARCHIVE_SITE + "phylum/omouse/.index.html"),
    assembledFrom("speech-chip.dsk", PARC_ARCHIVE, "the drawing of Synth, a chip for speech, with the Icarus of the repaired stancsl.dsk", PARC_ARCHIVE_SITE + "ivy/speech/synth/.index.html"),
    assembledFrom("network-watch.dsk", PARC_ARCHIVE, "GateControl and PupWatch", PARC_ARCHIVE_SITE + "indigo/portola/gatecontrol/.index.html"),
    assembledFrom("ugh.dsk", PARC_ARCHIVE, "UGH, and an outline of ours", PARC_ARCHIVE_SITE + "ivy/sweet/alto/.index.html"),
    pack(DIABLO_PACKS + "tex.dsk44", PARC_ARCHIVE, "Made by Interim: the sources of TeX in Mesa, with changes of ours in three files, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with the widths of the fonts of the Dover.", PARC_ARCHIVE_SITE + "cyan/tex/mesatex79sources/.index.html"),
    pack(DIABLO_PACKS + "mockingbird.dsk44", PARC_ARCHIVE, "Made by Interim: the sources of Mockingbird in Mesa, written for the Dorado, with changes of ours in three files to run on an Alto, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with the scores that came with it.", PARC_ARCHIVE_SITE + "_cd8_/mockingbird/.index.html"),
    pack(DIABLO_PACKS + "straw.dsk44", PARC_ARCHIVE, "Made by Interim: the sources of Straw in Mesa, with changes of ours in six files and five modules of ours, compiled and bound on an Alto by Xerox's own Mesa 6, from MesaProg.dsk, with two pages of PARC and a photograph of Interim.", PARC_ARCHIVE_SITE + "indigo/straw/.index.html"),
    pack(DIABLO_PACKS + "beads.dsk44", PARC_ARCHIVE, "Made by Interim: the sources of Beads in Mesa, with no change, compiled and bound on an Alto by Xerox's own Mesa 5, from Mesa5-DP0.dsk44 and Mesa5-DP1.dsk44, with four drawings of PARC.", PARC_ARCHIVE_SITE + "indigo/beads/.index.html"),
    pack(DIABLO_PACKS + "telesil.dsk44", PARC_ARCHIVE, "Made by Interim: the sources of TeleSil in Mesa, of 1977, adapted to a later Mesa, with changes of ours in seven files and seven modules of ours, compiled and bound on an Alto by Xerox's own Mesa 6, from mesa6.dsk44, with the pictures that came with it.", PARC_ARCHIVE_SITE + "indigo/telesil/.index.html"),
    good("grapevine-dp0.dsk", PARC_ARCHIVE, "Converted from the CopyDisk image PrimevalServer.bfs!1, of two drives: this is drive 0 of the Grapevine server Chelois, as it was found.", GRAPEVINE),
    good("grapevine-dp1.dsk", PARC_ARCHIVE, "Converted from the CopyDisk image PrimevalServer.bfs!1, of two drives: this is drive 1 of the Grapevine server Chelois, as it was found.", GRAPEVINE),
    good("grapevine-new-dp0.dsk", PARC_ARCHIVE, "Assembled by Interim: grapevine-dp0.dsk without the files of its registry index, queues and mailboxes, as the manual of Grapevine's administrators says for a new server.", GRAPEVINE),
    good("grapevine-first-dp0.dsk", PARC_ARCHIVE, "Assembled by Interim: grapevine-new-dp0.dsk with RegRestart.bcd, which Mesa's debugger needs to make the registry of the first server of a network.", GRAPEVINE),
    pack(DIABLO_PACKS + "poplar.dsk44", CHM, "Made by Interim: the listing of Poplar of July 1979, printed at PARC and copied from the pictures of its pages, with corrections in two modules and file access and small pieces of ours in the place of the lost ones, compiled and bound on an Alto by Xerox's own Mesa 5, from Mesa5-DP0.dsk44 and Mesa5-DP1.dsk44.", POPLAR),
    pack(DIABLO_PACKS + "bounce.dsk", PARC_ARCHIVE, "Made by Interim: the listing of BOUNCE, printed at PARC in June 1975 and copied from the pictures of its pages, with the process primitives in the sources of Gypsy and small pieces of ours in the place of the lost ones, compiled and joined on an Alto by Xerox's own BCPL, from bcpl.dsk.", BOUNCE),
    pack(DIABLO_PACKS + "wopr.dsk", PARC_ARCHIVE, "Made by Interim: WOPR, a new program of ours of 2027 that learns tic-tac-toe, compiled and joined on an Alto by Xerox's own BCPL, from bcpl.dsk.", WOPR),
    good("gypsy.dsk", PARC_ARCHIVE, "Assembled by Interim: the files of Gypsy, on a copy of ContrAlto 2's music.dsk, whose OS is of 1975.", PARC_ARCHIVE_SITE + "ivy/fiala/bitblt/mott/.index.html")
  };
}

std::vector<Origin> Origins::proms() {
  return {
    Origin(ALTO_II_XM, "PROMs of the Alto II XM", CONTRALTO_2,
           "The microcode PROMs U52 to U75, the constant PROMs C0 to C3 and the dispatch PROM ACSOURCE.OLD, as they are there. All but U70 are, byte for byte, dumps that Bitsavers has too.",
           CONTRALTO_2_ROMS + "AltoII"),
    Origin(ALTO_I, "PROMs of the Alto I", CONTRALTO_2,
           "The 32 microcode PROMs, the 4 constant PROMs and the dispatch PROM ACSOURCE.NEW, as they are there. All but ACSOURCE.NEW are, byte for byte, the dumps that Bitsavers has.",
           CONTRALTO_2_ROMS + "AltoI")
  };
}

std::vector<Origin> Origins::all() {
  std::vector<Origin>       origins = packs();
  const std::vector<Origin> proms   = Origins::proms();
  origins.insert(origins.end(), proms.begin(), proms.end());
  return origins;
}

std::vector<Origin> Origins::of(const Room& room) {
  const std::vector<Origin> known = all();
  std::vector<Origin>       origins;
  for (int machine = 0; machine < room.size(); machine++) {
    for (const std::string& pack : packsOf(room.machine(machine).run())) {
      addOnce(&origins, known, pack);
    }
  }
  for (int machine = 0; machine < room.size(); machine++) {
    const Run& run = room.machine(machine).run();
    if (!run.hasOwnROMs()) {
      addOnce(&origins, known, run.systemName());
    }
  }
  return origins;
}

std::vector<std::string> Origins::packsOf(const Run& run) {
  std::vector<std::string>       packs    = { run.drive0(), run.drive1() };
  const std::vector<std::string> tridents = run.tridents();
  packs.insert(packs.end(), tridents.begin(), tridents.end());
  return packs;
}

void Origins::addOnce(std::vector<Origin>* origins, const std::vector<Origin>& known, const std::string& path) {
  if (has(*origins, path)) {
    return;
  }
  for (const Origin& origin : known) {
    if (origin.path() == path) {
      origins->push_back(origin);
      return;
    }
  }
}

bool Origins::has(const std::vector<Origin>& origins, const std::string& path) {
  for (const Origin& origin : origins) {
    if (origin.path() == path) {
      return true;
    }
  }
  return false;
}

Origin Origins::pack(const std::string& path, const std::string& site, const std::string& account, const std::string& link) {
  return Origin(path, path.substr(path.rfind('/') + 1), site, account, link);
}

Origin Origins::good(const std::string& name, const std::string& site, const std::string& account, const std::string& link) {
  return pack(GOOD_PACKS + name, site, account, link);
}

Origin Origins::fromContrAlto2(const std::string& name) {
  return pack(CONTRALTO_2_PACKS + name, CONTRALTO_2, AS_IT_IS, CONTRALTO_2_DISKS + name);
}

Origin Origins::fromContrAlto(const std::string& name) {
  return good(name, CONTRALTO, AS_IT_IS, CONTRALTO_SITE + name);
}

Origin Origins::fromAltoFiles(const std::string& name) {
  return good(name, ALTO_FILES, AS_IT_IS, ALTO_FILES_SITE + "disks/good/" + name);
}

Origin Origins::repairedByAltoFiles(const std::string& name) {
  return pack(REPAIRED_PACKS + name, ALTO_FILES, "The disk image that alto_files repaired, as it is there.", ALTO_FILES_SITE + "disks/fixed/" + name);
}

Origin Origins::fromBitsavers(const std::string& name, const std::string& file) {
  return good(name, BITSAVERS, "The disk image, from alto_files' copy of Bitsavers.", ALTO_FILES_SITE + "bitsavers/disk_images/" + file);
}

Origin Origins::convertedFromCHM(const std::string& name, const std::string& image) {
  return good(name, CHM, "Converted from the CopyDisk image " + image.substr(image.rfind('/') + 1) + ".", CHM_SITE + image + FILES_OF_A_PACK);
}

Origin Origins::copiedFromCHM(const std::string& name, const std::string& image) {
  return good(name, CHM, "Assembled by Interim: the files of the CopyDisk image " + image.substr(image.rfind('/') + 1) + ", which is of 14 sectors, on a pack with the OS of alto_files' os20.16.empty.dsk.",
              CHM_SITE + image + FILES_OF_A_PACK);
}

Origin Origins::assembledFrom(const std::string& name, const std::string& site, const std::string& files, const std::string& link) {
  return good(name, site, "Assembled by Interim: " + files + ", on a pack with the OS of alto_files' os20.16.empty.dsk.", link);
}
