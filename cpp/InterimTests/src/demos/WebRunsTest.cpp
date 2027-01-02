#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "RunJSON.hpp"
#include "RunTopic.hpp"
#include "demos/CommittedRuns.hpp"
#include "files/RunFolderFiles.hpp"

#include <algorithm>
#include <cctype>
#include <map>
#include <set>
#include <string>
#include <vector>


TEST_CASE("RunCatalogue reads every run the web launcher offers, with no problem") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  CHECK(catalogue.size() > 0);
  for (size_t index = 0; index < catalogue.problems().size(); index++) {
    FAIL_CHECK(catalogue.problems()[index]);
  }
}

static const std::string EXECUTIVE_HELP = "Executive: `?` lists the files and, as `Name.~`, its own commands; type a program name to run it; ESC completes a name, `?` after part of one lists the matches; `Type file`, `Copy new _ old`, `Rename old new`, `Delete file`.";

TEST_CASE("Every web run that boots into the Alto Executive ends its help with the Executive's commands (Executive User's Guide, version 11), and the runs that boot elsewhere do not: bravox boots straight into Bravo X, animation, animbkup, chrisrock, fbrand3, feasting, gypsy, music, pygmalion, sampling-music, score-editor, shazam, simpulafns and twang boot the 1975 OS, whose command processor is the file command, with no Name.~ commands, and pi and prime-sieve boot no disk") {
  const std::set<std::string> elsewhere = {"bravox.json", "animation.json", "animbkup.json", "chrisrock.json", "fbrand3.json", "feasting.json", "gypsy.json", "music.json", "pi.json", "prime-sieve.json", "pygmalion.json", "sampling-music.json", "score-editor.json", "shazam.json", "simpulafns.json", "twang.json"};
  const RunFolderFiles        folder(CommittedRuns::runFolder());
  const RunCatalogue          catalogue(&folder);
  size_t                      found     = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run&        run       = catalogue.run(index);
    const std::string help      = run.help();
    const bool        explained = help.size() >= EXECUTIVE_HELP.size() && help.compare(help.size() - EXECUTIVE_HELP.size(), EXECUTIVE_HELP.size(), EXECUTIVE_HELP) == 0;
    INFO(run.file() << ": " << help);
    if (elsewhere.count(run.file()) > 0) {
      found++;
      CHECK(help.find("`Name.~`") == std::string::npos);
    }
    else {
      CHECK(explained);
    }
  }
  CHECK(found == elsewhere.size());
}

TEST_CASE("The web runs featured are the ones chosen for the Highlights of the lobby") {
  const RunFolderFiles  folder(CommittedRuns::runFolder());
  const RunCatalogue    catalogue(&folder);
  std::set<std::string> featured;
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.run(index).featured()) {
      featured.insert(catalogue.run(index).file());
    }
  }
  CHECK(featured == std::set<std::string>{"animation.json", "astro-roids.json", "bravo.json", "bravox.json", "dali-clock.json", "draw.json", "griffin.json", "gypsy.json", "jam.json", "keytest.json", "missile-command.json", "music.json", "pinball.json", "poppy.json", "pygmalion.json", "smalltalk-74.json", "st80-maststlk.json", "star-wars.json", "xmsmall.json"});
}

TEST_CASE("RunCatalogue reads the web's xmsmall run as the iOS app boots it: the Executive and Smalltalk-76 from xmsmall.dsk on the 1K control RAM") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  bool                 found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == "xmsmall.json") {
      found = true;
      CHECK(run.drive0() == "contralto2/Disks/xmsmall.dsk");
      CHECK(run.controlRAM() == "1K");
      CHECK(run.systemName() == "Alto II XM");
      CHECK_FALSE(run.hasDrive1());
    }
  }
  CHECK(found);
}

TEST_CASE("RunCatalogue reads the web's gateway run as the Mesa Alto Gateway needs it: an Alto II XM with the 3K control RAM, whose Ethernet host address 1 is the one its parameter file gives, booting gateway.dsk44, not featured") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  bool                 found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == "gateway.json") {
      found = true;
      CHECK(run.systemName() == "Alto II XM");
      CHECK(run.controlRAM() == "3K");
      CHECK(run.hostAddress() == 01);
      CHECK(run.drive0() == "disks/diablo/good/gateway.dsk44");
      CHECK_FALSE(run.hasDrive1());
      CHECK_FALSE(run.featured());
    }
  }
  CHECK(found);
}

TEST_CASE("RunCatalogue reads the web's cable run as the iOS app plugs it into its Ethernet cable: the diagnostics pack, which has FTP, on the UDP cable with no host address of its own, so each device proposes one, not featured") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  bool                 found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == "cable-diag.json") {
      found = true;
      CHECK(run.hostAddress() == 042);
      CHECK(run.isOnUDPCable());
      CHECK(run.drive0() == "contralto2/Disks/diag.dsk");
      CHECK(run.controlRAM() == "1K");
      CHECK(run.systemName() == "Alto II XM");
      CHECK_FALSE(run.hasDrive1());
      CHECK_FALSE(run.featured());
    }
  }
  CHECK(found);
}

static const std::vector<std::string> GAMES_PACK_COMMANDS = {"aclock", "BootFrom AstroRoids.boot", "BattleShip", "breakout", "calculator", "Chess", "clock", "cutie", "dali", "dance", "equinox", "Fly", "BootFrom galaxian.boot", "Go9", "Invaders", "kal", "kal60", "kinetic4", "Life", "Life64", "MasterMind", "maze", "mazewar", "missile", "MugShot", "othello", "pacman7", "BootFrom Petal.Boot", "Pinball", "Pinball-easy", "polygons", "pool", "ppong", "rubic", "SpaceWar", "StarWars", "Trek"};

static bool startsPinball(const Run& run) {
  for (const RunCommand& command : run.commands()) {
    if (command.label().rfind("Pin", 0) == 0) {
      return true;
    }
  }
  return false;
}

TEST_CASE("The web runs with a command that starts Pinball, at least one, have a loudspeaker plugged into their Alto's utility port, where Pinball sounds") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  int                  pinballs = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    CAPTURE(run.file());
    if (startsPinball(run)) {
      CHECK(run.hasLoudspeaker());
      pinballs++;
    }
  }
  CHECK(pinballs > 0);
}

TEST_CASE("The web run wopr has a loudspeaker plugged into its Alto's utility port, as it sounds while it learns") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  CHECK(RunJSON::read("wopr.json", folder.text("wopr.json")).hasLoudspeaker());
}

TEST_CASE("Of the web runs only the seven of the music of Smalltalk-72 say that they play through the audio DAC") {
  const RunFolderFiles  folder(CommittedRuns::runFolder());
  const RunCatalogue    catalogue(&folder);
  std::set<std::string> playing;
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.run(index).playsAudioDAC()) {
      playing.insert(catalogue.run(index).file());
    }
  }
  CHECK(playing == std::set<std::string>{"chrisrock.json", "fbrand3.json", "feasting.json", "music.json", "sampling-music.json", "score-editor.json", "twang.json"});
}

TEST_CASE("Of the web runs only Mockingbird, a program of the Dorado, says that it is a backport, TeX, whose surviving sources cannot show a page on an Alto, that it is one in part, and WOPR, pi and the prime sieve, our own, that they are modern") {
  const RunFolderFiles               folder(CommittedRuns::runFolder());
  const RunCatalogue                 catalogue(&folder);
  std::map<std::string, std::string> labels;
  for (int index = 0; index < catalogue.size(); index++) {
    if (!catalogue.room(index).cardLabel().empty()) {
      labels[catalogue.run(index).file()] = catalogue.room(index).cardLabel();
    }
  }
  CHECK(labels == std::map<std::string, std::string>{{"wopr.json", "Modern, 2027"}, {"mockingbird.json", "Backport"}, {"pi.json", "Modern, 2027"}, {"prime-sieve.json", "Modern, 2026"}, {"tex.json", "Partial backport"}});
}

static const std::map<std::string, std::set<std::string>> RUNS_ABOUT = {
  {"smalltalk", {"animation.json", "animbkup.json", "chrisrock.json", "diablo44-blank.json", "fbrand3.json", "feasting.json", "music.json", "pygmalion.json", "sampling-music.json", "score-editor.json", "shazam.json", "simpulafns.json", "smalltalk-74.json", "st76.json", "st76-boots.json", "st76boot.json", "st76experiment.json", "st80.json", "st80-asprstlk.json", "st80-dec80.json", "st80-maststlk.json", "st80-st80src.json", "twang.json", "xmsmall.json", "xmst76.json"}},
  {"games", {"astro-roids.json", "blackjack.json", "breakout.json", "clark-games.json", "cutie.json", "galaxian.json", "games.json", "gamesb.json", "invaders.json", "iran-wars.json", "kids.json", "life.json", "mastermind.json", "maze.json", "missile-command.json", "mugshot.json", "netboot-games.json", "othello.json", "pac-man-6.json", "pac-man.json", "pinball.json", "polish-pong.json", "pool.json", "reversi.json", "rubic.json", "star-wars.json", "trek-79.json", "turkey.json"}},
  {"demos", {"alto-clock.json", "bounce.json", "dali-clock.json", "dancing-cube.json", "globe.json", "kal.json", "kaleidoscope.json", "kinetic.json", "petal.json", "polygons.json", "shazam.json", "simpulafns.json"}},
  {"office", {"ale.json", "bravo.json", "bravox.json", "bravox-bfs.json", "bravox54.json", "calculator.json", "cholla.json", "crumple.json", "dds.json", "draw.json", "fog.json", "font-sampler.json", "fred.json", "griffin.json", "gsl.json", "gypsy.json", "icarus.json", "laurel-jam.json", "loom.json", "markup.json", "mockingbird.json", "nonprog.json", "nonprog-bfs.json", "optical-mouse.json", "poppy.json", "proofreader.json", "sil.json", "speech-chip.json", "spruce-print.json", "spruce-server.json", "spruce-server-trident.json", "spruce-server-two-packs.json", "stancsl.json", "straw.json", "symmetry.json", "tex.json", "ti-55.json", "ugh.json", "viewdata.json"}},
  {"network", {"cable-diag.json", "gateway.json", "ifs.json", "ivy.json", "onedisklily.json"}},
  {"programming", {"animation.json", "animbkup.json", "basic.json", "bcpl.json", "bcplprog.json", "beads.json", "boggsifsscavdisk.json", "bounce.json", "chrisrock.json", "diablo44-blank.json", "fbrand3.json", "feasting.json", "jam.json", "johnsson-3kramtest.json", "josh.json", "laurel-jam.json", "menuedit.json", "mesa5.json", "mesa6.json", "mesaprog.json", "music.json", "poplar.json", "pygmalion.json", "sampling-music.json", "score-editor.json", "simmos.json", "smalltalk-74.json", "st76.json", "st76-boots.json", "st76boot.json", "st76experiment.json", "st80.json", "st80-asprstlk.json", "st80-dec80.json", "st80-maststlk.json", "st80-st80src.json", "tajo.json", "twang.json", "xmsmall.json", "xmst76.json"}},
  {"chips", {"beads.json", "icarus.json", "optical-mouse.json", "simmos.json", "speech-chip.json"}},
  {"tests", {"crttest.json", "diag.json", "diags.json", "dmt.json", "keytest.json", "madtest.json", "orbittest.json", "tdisk4.json", "tdisk8.json"}},
  {"system", {"alto-boots.json", "experimental.json", "ifs-trident.json", "neptune.json", "os12.5.empty.json", "os20.16.empty.json", "stancsl.json", "trident-blank.json"}},
  {"modern", {"wopr.json", "pi.json", "prime-sieve.json"}}
};

static bool includes(const std::vector<std::string>& texts, const std::string& text) {
  return std::find(texts.begin(), texts.end(), text) != texts.end();
}

static std::set<std::string> runsAbout(const std::string& topic) {
  const RunFolderFiles  folder(CommittedRuns::runFolder());
  const RunCatalogue    catalogue(&folder);
  std::set<std::string> runs;
  for (int index = 0; index < catalogue.size(); index++) {
    if (includes(catalogue.run(index).topics(), topic)) {
      runs.insert(catalogue.run(index).file());
    }
  }
  return runs;
}

TEST_CASE("Each web run says its topics, at least one: several when it is about several things") {
  const std::vector<RunTopic> topics = RunTopic::all();
  REQUIRE(topics.size() == RUNS_ABOUT.size());
  for (size_t index = 0; index < topics.size(); index++) {
    INFO(topics[index].name());
    CHECK(runsAbout(topics[index].name()) == RUNS_ABOUT.at(topics[index].name()));
  }
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    INFO(catalogue.run(index).file());
    CHECK_FALSE(catalogue.run(index).topics().empty());
  }
}

TEST_CASE("A web run is about what is modern, and about nothing else, exactly when its label says so: the other topics keep what is of the time of the Alto") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    INFO(catalogue.run(index).file());
    const bool isLabelledModern = catalogue.room(index).cardLabel().rfind("Modern", 0) == 0;
    CHECK(includes(catalogue.run(index).topics(), "modern") == isLabelledModern);
    CHECK((!isLabelledModern || catalogue.run(index).topics().size() == 1));
  }
}

static const std::vector<std::string> ANIMATION_COMMANDS = {"12/18 1200", "@a", "resume asmall.sv", "3+4`", "for i to 4 (@ turn 90 go 100)`", "@ home erase`", "for i to 120 (@ go i turn 89)`", "for i _ 1 to 300 do (@ go i turn 89)`", "for i _ 10 to 200 by 10 (@ go i turn 90)`", "to square size (:size. for i to 4 (@ go size turn 90))`", "for j to 12 (square 80. @ turn 30)`", "\"joe _ turtle`", "joe turn 45 go 80 turn 90 go 80`", "repeat (@ goto mx my)`", "@ xor`", "square 100`", "@ black`", "\"s _ string 1. s[1] _ 19. \"v _ \"(x width _ 5). v[1] _ atom s. evapply @ to v`", "v[4] _ 1. evapply @ to v`", "\"word _ dispframe 0 100 0 100 string 10 noframe`", "repeat (word put 'Alto' at mx my)`", "\"disp _ dispframe 16 480 8 220 string 2000`", "show for`", "disp clear`", "dp0 list`", "edit square`", "120`", "\"w _ dispframe 300 200 300 100 string 200`", "w _ 'Hello, Alto'`", "w clear`", "to box : pal size (isnew?(\"pal _ turtle. \"size _ 50. SELF draw. !SELF) %draw?(for i to 4 (pal go size turn 90)) %undraw?(pal white. SELF draw. pal black) %turn?(SELF undraw. pal turn :. SELF draw) %grow?(SELF undraw. \"size _ size + :. SELF draw))`", "\"joe _ box`", "joe turn 30`", "joe grow 20`", "\"jill _ box`", "for k to 10 (joe turn 20. jill turn 340)`", "repeat (joe turn 11. jill turn 347)`"};

static const std::map<std::string, std::vector<std::string>> TYPED_COMMANDS = {
  {"xmsmall.json", {"resume xmsmall.boot", "Rectangle new fromuser comp.", "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'", "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'"}},
  {"xmst76.json", {"resume xmsmall.boot", "Rectangle new fromuser comp."}},
  {"diablo44-blank.json", {"resume xmsmall.boot", "Rectangle new fromuser comp."}},
  {"st76.json", {"resume release.boot", "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'", "BitRect new filin: 'actionpic'; show.", "BitRect new filin: 'balloon'; show.", "BitRect new filin: 'defaultpic'; show.", "BitRect new filin: 'elf'; show.", "BitRect new filin: 'toolpic'; show."}},
  {"st80.json", {"resume small.boot", "Rectangle new fromuser comp."}},
  {"st80-asprstlk.json", {"fillram;d80load alto.im", "3+4", "100 factorial"}},
  {"st80-maststlk.json", {"altost80 altost80feb8.im", "3+4", "100 factorial"}},
  {"st80-st80src.json", {"fillram;alto80load alto.im", "fillram;alto80load snapshot.im", "3+4", "100 factorial"}},
  {"animation.json", ANIMATION_COMMANDS},
  {"music.json", {"12/18 1200", "@hh", "resume hh.sv2"}},
  {"chrisrock.json", {"12/18 1200", "@cj", "resume chrisrock.sv2", "mem ZSP - 3 _ 2048`", "for i _ PILER - 68 to PILER - 53 (mem i _ 0 - 1024)`", "cj4 p`", "cj4 p s`"}},
  {"feasting.json", {"12/18 1200", "@fst", "resume feasting.sv2", "mem ZSP - 3 _ 2048`", "for i _ PILER - 68 to PILER - 53 (mem i _ 0 - 1024)`", "mem 0 - 18318 _ 0 - 1`", "feast p`", "feast p s s s p`"}},
  {"fbrand3.json", {"12/18 1200", "@b3", "resume fbrand3.sv2", "mem ZSP - 3 _ 2048`", "for i _ PILER - 68 to PILER - 53 (mem i _ 0 - 1024)`", "brand3 p`", "brand3 p s`"}},
  {"twang.json", {"12/18 1200", "@f", "resume ftest.sv2", "filin 'fuga10.mu'`", "fuga10 p`", "orgman timbre 'cello'`", "cello edit`"}},
  {"score-editor.json", {"12/18 1200", "@e", "resume emusic.sv2", "filin 'singlekbd'`", "\"mysong _ chorus 1`", "mysong edit`", "16`", "yes`", "filout 'mysong.mu' \"(mysong)`", "filin 'mysong.mu'`"}},
  {"sampling-music.json", {"12/18 1200", "@m", "resume music.sv2", "filin 'singlekbd'`", "filin 'fuga10.mu'`", "fuga10 p`", "orgman timbre 'sine'`"}},
  {"animbkup.json", {"12/18 1300", "?"}},
  {"games.json", GAMES_PACK_COMMANDS},
  {"astro-roids.json", {"BootFrom AstroRoids.boot"}},
  {"dali-clock.json", {"dali"}},
  {"alto-clock.json", {"aclock"}},
  {"calculator.json", {"calculator"}},
  {"ti-55.json", {"TI55", "12+30"}},
  {"dancing-cube.json", {"dance"}},
  {"globe.json", {"equinox"}},
  {"kaleidoscope.json", {"kal", "kal60"}},
  {"kinetic.json", {"kinetic4"}},
  {"petal.json", {"BootFrom Petal.Boot"}},
  {"polygons.json", {"polygons"}},
  {"missile-command.json", {"missile"}},
  {"pinball.json", {"Pinball", "Pinball-easy"}},
  {"star-wars.json", {"StarWars"}},
  {"breakout.json", {"breakout"}},
  {"galaxian.json", {"BootFrom galaxian.boot"}},
  {"invaders.json", {"Invaders"}},
  {"iran-wars.json", {"BootFrom IranWars.boot"}},
  {"pac-man.json", {"pacman7"}},
  {"pac-man-6.json", {"Z-PACMAN"}},
  {"polish-pong.json", {"ppong"}},
  {"pool.json", {"pool"}},
  {"cutie.json", {"cutie"}},
  {"life.json", {"Life64"}},
  {"mastermind.json", {"MasterMind"}},
  {"maze.json", {"maze"}},
  {"mugshot.json", {"MugShot"}},
  {"othello.json", {"othello"}},
  {"reversi.json", {"BootFrom Reversi.boot"}},
  {"rubic.json", {"rubic"}},
  {"trek-79.json", {"SpaceWar"}},
  {"turkey.json", {"Turkey"}},
  {"gamesb.json", {"BattleShip", "Chess", "Fly", "Go9", "Invaders", "Kinetic4", "MasterMind", "maze", "MugShot", "Pinball-easy", "Pool", "spacewar", "Trek", "Turkey", "Z-PACMAN"}},
  {"bravo.json", {"Bravo/e"}},
  {"bravox-bfs.json", {"BravoX"}},
  {"bravox54.json", {"BravoX"}},
  {"crumple.json", {"Crumple Secret.txt", "Crumple/c Secret.txt", "Type Secret.txt-CY", "Delete Secret.txt", "Crumple Secret.txt-CY"}},
  {"dds.json", {"Dds", "*.memo"}},
  {"draw.json", {"DRAW"}},
  {"menuedit.json", {"MenuEdit", "Bcpl Lamp.bcpl", "Bcpl LampTables.bcpl", "Bldr Lamp LampTables Menu MenuBox MenuBoxUtils", "Lamp", "Type Lamp.bcpl"}},
  {"fred.json", {"Fred", "PrePress ReadSF LETTER.SF", "PrePress Convert 36/P 720/D 0/R", "PrePress Show", "PrePress MakeAL ACTemp/S LETTER36.AL/O", "Bravo/i"}},
  {"cholla.json", {"Login", "Alan", "alto", "RunMesa Cholla.image"}},
  {"font-sampler.json", {"Bravo/n Fonts.bravo", "Spruce print Fonts.press", "Spruce print CloverCharactersIntro.press", "Spruce print CloverCharactersC3.press", "Spruce print CloverCharactersMP.press"}},
  {"griffin.json", {"Griffin"}},
  {"gypsy.json", {"12/18 1200", "gypsy"}},
  {"simmos.json", {"Mesa JaM (Util.jam).run (SimMOS.jam).run", "(a) (GND) (out) etrans (b) (GND) (out) etrans (out) (out) (VDD) dtrans", "(ins) [ (a) (b) ] .def (outs) [ (out) ] .def (a) (0011) .def (b) (0101) .def", "ins outs arraysim ins arraystrings outs arraystrings", "(Shift.jam) .run", "(Chip.jam) .run", ".quit"}},
  {"loom.json", {"RunMesa Tools.image loomtool", "1-5-2", "Type mine.weave"}},
  {"tajo.json", {"Mesa.image SmallAltoTajo Blow", "Memo", "Written on an Alto, in a window of its own.", "Type Memo"}},
  {"kids.json", {"Mesa Maze", "Spruce/V print Maze.press", "Spruce/V print Maze-solutions.press", "Mesa Puzzle", "Zoo.words", "Spruce/V print Puzzle.press", "Mesa Math", "Spruce/V print Math.drill", "Spruce/V print Math.key"}},
  {"jam.json", {"JaM", "300 300 .translate 120 (0 0 .moveto 250 0 .drawto 3 .rotate) .cvx .rept -300 -300 .translate", ".erase", "(util.jam) .run", "(tree.jam) .run", "20 230 .translate 2 2 .scale 6 tree", ".quit"}},
  {"crttest.json", {"CRTTEST"}},
  {"dmt.json", {"BootFrom DMT.BOOT"}},
  {"icarus.json", {"icarus2"}},
  {"optical-mouse.json", {"icarus2", "NewMouseRev3"}},
  {"speech-chip.json", {"icarus2", "synth"}},
  {"madtest.json", {"MADTEST"}},
  {"pygmalion.json", {"12/18 1200", "smalltalk", "junta", "mem 109 _ 0 - 512`", "expand 200`", "filin 'start.st'`", "init`", "filin 'factorial.st'`", "constant 3`", "store (6) value`", "Eval (6)`", "constant 6`"}},
  {"blackjack.json", {"BlackJack"}},
  {"bounce.json", {"Bounce", "Type bounce.c"}},
  {"wopr.json", {"WOPR", "Type wopr.c"}},
  {"poplar.json", {"Mesa Poplar", "\"The quick brown fox\"/{(word \" \"?*),!}", "/sort", "Date _ {[integer, \"-\"* word, \"-\"* integer]/([d,m,y]: m \" \" d \", 19\" y)}", "\"23-Jan-78\"/Date", "\"fox\"/Date | \"not a date\"", "\"programs.txt\"/file", "/lines/length", "YearFirst _ (x: x/{[(... \", \"*), integer, ...]/([n,y,u]: y \" \" n)})", "\"programs.txt\"/file/lines//YearFirst/sort", "From _ (n: [n],,(n+1/From))", "1/From", "1/From/10", "quit"}},
  {"shazam.json", {"12/18 1200", "RAMLOAD/N NLRGCODE.MB/F 20/S 0/V", "RESUME ASMALL.SV", "init`", "movie 1`", "ball`", "60`", "movieout 'ball.mov' ball`", "reset`", "moviein 'ball.mov'`", "display stop. \"f _ file 'basketball.movie'. \"s _ string 110. f next into s. f next. f next.`", "\"newpix _ vector 20. \"oldnos _ vector 20. \"nnewp _ 0. \"M _ (read of s) eval.`", "basketball`", "for i to nnewp (readpic f newpix[i] celpic). f close. display run`"}},
  {"simpulafns.json", {"12/18 1200", "smalltalk", "junta", "filin 'simpulafns.st'`", "filin 'manual.st'`", "Simpula schedule blob`", "PUT USER \"DO \"(kbck ? (ev) Simpula activate)`", "do 6 (Simpula schedule blob)`", "done`"}},
  {"smalltalk-74.json", {"resume ooze.sv", "peditor evals (\"editmenu _ menu 'undo\ncopy\npaste\ncut\ndo it\n(...)\nopen\ninclude' 1.)", "disp clear. cr. (3+4) print.", "@ wide 1. for i to 100 do (@ go i*3 turn 89)", "@ erase. showsa showcheck"}},
  {"markup.json", {"MARKUP"}},
  {"neptune.json", {"Neptune"}},
  {"sil.json", {"Sil OMCircuit.sil", "Sil OpticalMouse.sil", "Sil om-fig10.sil", "Sil"}},
  {"clark-games.json", {"AClock", "Dali", "Equinox", "Kal", "Kal60", "Kinetic4", "Maze", "PacMan7", "Polygons", "Pool", "PPong"}},
  {"mesa5.json", {"Binder", "Bravo", "Compiler", "Mesa", "Neptune", "Mesa tachy"}},
  {"st76-boots.json", {"Install", "resume calendar.boot", "resume xmcalendar.boot", "resume QuickSilver.boot"}},
  {"alto-boots.json", {"Install", "BootFrom Boggs.boot", "BootFrom CRTTest.boot", "BootFrom DMT.boot", "BootFrom EDP.boot", "BootFrom EtherLoad.boot", "BootFrom FTP.boot", "BootFrom Invaders.boot", "BootFrom Kal.boot", "BootFrom KeyTest.boot", "BootFrom MadTest.boot", "BootFrom MissileCommand.boot", "BootFrom Neptune.boot", "BootFrom NetExec.boot", "BootFrom PinBall.boot", "BootFrom Pool.boot", "BootFrom Reversi.boot", "BootFrom StarWars.boot", "BootFrom Trek.boot", "BootFrom What.boot"}},
  {"keytest.json", {"BootFrom KeyTest.boot"}},
  {"netboot-games.json", {"Install", "BootFrom AstroRoids.boot", "BootFrom DMT-netboot.boot", "BootFrom Galaxians.boot", "BootFrom Invaders-netboot.boot", "BootFrom IranWars.boot", "BootFrom Pinball-netboot.boot", "BootFrom Pool-netboot.boot", "BootFrom StarTrek.boot", "BootFrom StarWars-netboot.boot"}},
  {"st80-dec80.json", {"Install", "resume small.boot"}},
  {"mesa6.json", {"Install", "Draw", "Neptune", "Mesa PressOut triarithimpl triangles"}},
  {"gateway.json", {"Install", "InstallSwat", "RunMesa Gateway"}},
  {"spruce-server-trident.json", {"spruce"}},
  {"ifs-trident.json", {"tfu certify 1", "tfu erase", "tfu directory"}},
  {"trident-blank.json", {"tfu certify 1", "tfu erase", "tfu directory"}},
  {"ivy.json", {"SetTime/mz", "IFS"}},
  {"cable-diag.json", {"Ftp", "Retrieve DIAG.CM", "Quit"}},
  {"spruce-print.json", {"Spruce print align.press"}},
  {"symmetry.json", {"Spruce print xxx-1.press", "Spruce print xxx-p4m.press", "Spruce print yyy-p4-a.press", "@Groups.cm@"}},
  {"orbittest.json", {"orbittest"}},
  {"nonprog.json", {"Bravo/e", "CHAT", "DRAW", "Laurel", "MARKUP", "Neptune"}},
  {"stancsl.json", {"Draw", "icarus2", "Laurel", "Markup", "Neptune", "Sil"}},
  {"nonprog-bfs.json", {"Bravo/e"}},
  {"poppy.json", {"RunMesa Poppy.image"}},
  {"basic.json", {"Laurel", "Basic", "DEG", "10 FOR A=0 TO 360 STEP 30", "20 PRINT TAB(30+25*SIN(A));\"*\"", "30 NEXT A", "RUN", "PRINT SQR(2)", "HELP", "QUIT"}},
  {"kal.json", {"Laurel", "Kal", "1 5 1 100 12000 1 3 7", "1 7 3 10000 5000 1 9 5", "q"}},
  {"fog.json", {"Laurel", "Hare.txt", "Fog", "Gettysburg.txt"}},
  {"laurel-jam.json", {"Laurel", "JaM", "5 tree", "(star) (o ) .def", ".quit"}},
  {"mockingbird.json", {"Mesa.image music.bcd ballgame", "demo"}},
  {"straw.json", {"Mesa.image Straw", "Page.press"}},
  {"beads.json", {"Mesa beads", "noop2", "nnmny", "half"}},
  {"tex.json", {"Mesa.image Tex", "\\input demo", "\\input math", "I wrote this on an Alto, and $a^2+b^2=c^2$.\\par\\vfill\\eject", "\\end"}},
  {"josh.json", {"Calculator", "hello"}},
  {"viewdata.json", {"ViewData"}},
  {"ale.json", {"ALE", "Details.ale"}},
  {"proofreader.json", {"Bravo/e", "ProofReader typo.txt", "Type QSpell.Tx"}},
  {"ugh.json", {"UGH"}},
  {"gsl.json", {"CHAT", "DRAW", "Laurel", "MARKUP", "Neptune"}},
  {"bcpl.json", {"CHAT", "DRAW", "MARKUP", "Neptune", "SCAVENGER"}}
};

static const char SHIFT_LF = '`';

static std::string shownText(const RunCommand& command) {
  const std::string& text      = command.text();
  const bool         endsInRun = !text.empty() && text.back() == SHIFT_LF;
  return endsInRun ? text.substr(0, text.size() - 1) : text;
}

static std::vector<std::string> textsOf(const std::vector<RunCommand>& commands) {
  std::vector<std::string> texts;
  for (size_t index = 0; index < commands.size(); index++) {
    texts.push_back(commands[index].text());
  }
  return texts;
}

TEST_CASE("The web runs whose help names the commands that start their program give them as commands, each between backticks in the help, without the backquote, Shift+LF, that ends a Smalltalk-72 line to run it, and the other runs give none") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    const Run&                     run      = catalogue.run(index);
    const std::vector<std::string> texts    = textsOf(run.commands());
    const bool                     listed   = TYPED_COMMANDS.count(run.file()) > 0;
    const std::vector<std::string> expected = listed ? TYPED_COMMANDS.at(run.file()) : std::vector<std::string>();
    INFO(run.file());
    CHECK(texts == expected);
    for (size_t command = 0; command < run.commands().size(); command++) {
      CHECK_FALSE(run.commands()[command].label().empty());
      CHECK(run.help().find("`" + shownText(run.commands()[command]) + "`") != std::string::npos);
    }
  }
}

static const std::map<std::string, size_t> PROGRAM_LIST_SETUP_STEPS = {
  {"games.json", 0},
  {"gamesb.json", 0},
  {"clark-games.json", 0},
  {"pinball.json", 0},
  {"kaleidoscope.json", 0},
  {"mesa5.json", 0},
  {"alto-boots.json", 1},
  {"netboot-games.json", 1},
  {"mesa6.json", 1},
  {"st76-boots.json", 1},
  {"nonprog.json", 0},
  {"gsl.json", 0},
  {"stancsl.json", 0},
  {"bcpl.json", 0}
};

static std::string lowerCase(const std::string& text) {
  std::string lower = text;
  std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
  return lower;
}

static std::vector<std::string> lowerCaseLabelsAfter(const std::vector<RunCommand>& commands, size_t setupSteps) {
  std::vector<std::string> labels;
  for (size_t index = setupSteps; index < commands.size(); index++) {
    labels.push_back(lowerCase(commands[index].label()));
  }
  return labels;
}

TEST_CASE("The web runs whose commands are a list of programs give them in the alphabetical order of their labels, ignoring case, after the steps that install what the programs need") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  size_t               found = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (PROGRAM_LIST_SETUP_STEPS.count(run.file()) > 0) {
      const std::vector<std::string> labels = lowerCaseLabelsAfter(run.commands(), PROGRAM_LIST_SETUP_STEPS.at(run.file()));
      INFO(run.file());
      CHECK(labels.size() > 1);
      CHECK(std::is_sorted(labels.begin(), labels.end()));
      found++;
    }
  }
  CHECK(found == PROGRAM_LIST_SETUP_STEPS.size());
}

static const std::set<std::string> HELP_IN_COMMAND_ORDER = {"games.json", "gamesb.json", "clark-games.json", "pinball.json", "kaleidoscope.json", "mesa5.json", "mesa6.json", "st76-boots.json", "nonprog.json", "gsl.json", "stancsl.json", "bcpl.json", "netboot-games.json"};

static std::vector<size_t> helpPositionsOf(const Run& run) {
  std::vector<size_t> positions;
  for (size_t index = 0; index < run.commands().size(); index++) {
    positions.push_back(run.help().find("`" + shownText(run.commands()[index]) + "`"));
  }
  return positions;
}

TEST_CASE("The help of the program-list runs names their commands in the order of the commands, but alto-boots, whose help names its games apart from its tools") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  size_t               found = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (HELP_IN_COMMAND_ORDER.count(run.file()) > 0) {
      const std::vector<size_t> positions = helpPositionsOf(run);
      INFO(run.file());
      CHECK(std::is_sorted(positions.begin(), positions.end()));
      found++;
    }
  }
  CHECK(found == HELP_IN_COMMAND_ORDER.size());
}

static const std::map<std::string, std::vector<std::string>> TRIDENT_DRIVES = {
  {"font-sampler.json", {"disks/trident/spruce-server.dsk300", "", "", "", "", "", "", ""}},
  {"symmetry.json", {"disks/trident/spruce-server.dsk300", "", "", "", "", "", "", ""}},
  {"kids.json", {"disks/trident/spruce-server.dsk300", "", "", "", "", "", "", ""}},
  {"spruce-server-trident.json", {"disks/trident/spruce-server.dsk300", "", "", "", "", "", "", ""}},
  {"ifs-trident.json", {"blank T-80", "", "", "", "", "", "", ""}},
  {"trident-blank.json", {"blank T-300", "", "", "", "", "", "", ""}},
  {"ivy.json", {"disks/trident/ivy.dsk300", "", "", "", "", "", "", ""}}
};

TEST_CASE("The web runs for the Trident have a Trident board, with spruce-server.dsk300 for Spruce and what it prints, a blank T-80 and a blank T-300 for IFS.dsk's TFU, ivy.dsk300 for the file server Ivy, and no other run has one") {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  const RunCatalogue   catalogue(&folder);
  size_t               found = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run     = catalogue.run(index);
    const bool trident = TRIDENT_DRIVES.count(run.file()) > 0;
    INFO(run.file());
    CHECK(run.hasTridentBoard() == trident);
    if (trident) {
      found++;
      CHECK(run.tridents() == TRIDENT_DRIVES.at(run.file()));
    }
  }
  CHECK(found == TRIDENT_DRIVES.size());
}

static Room roomOfRun(const std::string& file) {
  const RunFolderFiles folder(CommittedRuns::runFolder());
  return RoomJSON::read(file, folder.text(file));
}

struct HighlightCard {
  std::string file;
  std::string name;
  std::string description;
  std::string screenshot;
};

static const std::vector<HighlightCard> HIGHLIGHT_CARDS = {
  {"animation.json", "Smalltalk-72 Animation", "Draw with a turtle by typing its orders, and make Alan Kay's class box, in the Smalltalk of 1975", "screenshots/smalltalk-72-rosette-of-squares.png"},
  {"bravox.json", "Bravo X", "The editor with menus and a ruler, led by Charles Simonyi at Xerox before he went to Microsoft, where he led the making of Word", "screenshots/bravo-x-centered-title.png"},
  {"music.json", "Smalltalk-72 Music", "An Alto I plays music, with the sound made by FM synthesis in its microcode", "screenshots/smalltalk-72-music-ready-to-play.png"},
  {"st80-maststlk.json", "Smalltalk-80", "The Smalltalk that left PARC for the rest of the world: windows, a workspace and a browser", "screenshots/smalltalk-80-turtle-spiral.png"},
  {"xmsmall.json", "Smalltalk-76", "Windows, menus and a browser that changes the system while it runs, with demos that Steve Jobs saw at PARC in 1979", "screenshots/smalltalk-76-dragon-curve.png"},
};

TEST_CASE("The cards of these Highlights say in their name, their description and their screenshot what each one shows") {
  for (const HighlightCard& card : HIGHLIGHT_CARDS) {
    INFO(card.file);
    const Room room = roomOfRun(card.file);
    CHECK(room.name() == card.name);
    CHECK(room.description() == card.description);
    CHECK(room.screenshot() == card.screenshot);
  }
}

TEST_CASE("No two web runs have the same name") {
  const RunFolderFiles  folder(CommittedRuns::runFolder());
  const RunCatalogue    catalogue(&folder);
  std::set<std::string> names;
  for (int index = 0; index < catalogue.size(); index++) {
    INFO(catalogue.run(index).file());
    CHECK(names.insert(catalogue.run(index).name()).second);
  }
}

TEST_CASE("The web run xmsmall can start from a snapshot with Smalltalk-76 open and the three Jobs demos written") {
  const Room room = roomOfRun("xmsmall.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/xmsmall.snapshot");
}

TEST_CASE("The web run griffin can start from a snapshot with the three Altos of AltoCover drawn") {
  const Room room = roomOfRun("griffin.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/griffin-three-altos.snapshot");
}

TEST_CASE("The web run simmos can start from a snapshot with SimMOS loaded, which takes three minutes") {
  const Room room = roomOfRun("simmos.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/simmos-ready.snapshot");
}

TEST_CASE("The web run optical-mouse can start from a snapshot with the whole chip drawn, which takes an Alto a long time") {
  const Room room = roomOfRun("optical-mouse.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/optical-mouse-chip.snapshot");
}

TEST_CASE("The web run shazam can start from a snapshot with the basketball that PARC kept in a movie of SHAZAM, and its help says that moviein cannot read it, whose version is not Xerox's, and how to draw on it") {
  const Room room = roomOfRun("shazam.json");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[1].file() == "snapshots/shazam-basketball.snapshot");
  CHECK(room.snapshots()[1].help().find("basketball.movie") != std::string::npos);
  CHECK(room.snapshots()[1].help().find("`moviein`") != std::string::npos);
  CHECK(room.snapshots()[1].help().find("altorb") != std::string::npos);
  CHECK(room.snapshots()[1].help().find("draw") != std::string::npos);
}

TEST_CASE("The web run shazam can start from a snapshot with the ball moving, as it takes an Alto several minutes, and its help says how to draw another") {
  const Room room = roomOfRun("shazam.json");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[0].file() == "snapshots/shazam-ball.snapshot");
  CHECK(room.snapshots()[0].help().find("copy") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("BLUE") != std::string::npos);
}

TEST_CASE("The web run simpulafns can start from a snapshot with its polygons moving, as it takes an Alto two minutes") {
  const Room room = roomOfRun("simpulafns.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/simpulafns-eight-polygons.snapshot");
}

TEST_CASE("The web run smalltalk-74 can start from a snapshot with its menu repaired, and its help says that the repair is the one Dan Ingalls found, and that the disk as it was kept does not have it") {
  const Room room = roomOfRun("smalltalk-74.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/smalltalk-74-repaired.snapshot");
  CHECK(room.snapshots()[0].help().find("Dan Ingalls") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("as it was kept") != std::string::npos);
}

TEST_CASE("The web run smalltalk-74 asks for the spiral before the screen of the article, in its help and in the one of its snapshot, as the original falls into Swat without it") {
  const Room room = roomOfRun("smalltalk-74.json");
  for (const std::string& help : std::vector<std::string>{ room.machine(0).run().help(), room.snapshots()[0].help() }) {
    CAPTURE(help);
    CHECK(help.find("Only after the spiral, `@ erase. showsa showcheck`") != std::string::npos);
    CHECK(help.find("Swat") != std::string::npos);
  }
}

TEST_CASE("The web run pygmalion can start from two snapshots, as it takes an Alto twelve minutes: one to teach Pygmalion a program with the mouse, and one with the icon factorial, whose help says how to evaluate it") {
  const Room room = roomOfRun("pygmalion.json");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[0].file() == "snapshots/pygmalion-ready-to-teach.snapshot");
  CHECK(room.snapshots()[0].help().find("double") != std::string::npos);
  CHECK(room.snapshots()[1].file() == "snapshots/pygmalion-factorial-of-3.snapshot");
  CHECK(room.snapshots()[1].help().find("`Eval (6)`") != std::string::npos);
}

TEST_CASE("The web runs twang and sampling-music can start from a snapshot with the fugue read, as it takes an Alto two and a half minutes") {
  for (const std::string& file : std::vector<std::string>{ "twang", "sampling-music" }) {
    CAPTURE(file);
    const Room room = roomOfRun(file + ".json");
    REQUIRE(room.snapshots().size() == 1);
    CHECK(room.snapshots()[0].file() == "snapshots/" + file + "-ready.snapshot");
  }
}

TEST_CASE("The web runs chrisrock, feasting and fbrand3 can start from a snapshot ready to play, as it takes an Alto two minutes and several long orders") {
  for (const std::string& file : std::vector<std::string>{ "chrisrock", "feasting", "fbrand3" }) {
    CAPTURE(file);
    const Room room = roomOfRun(file + ".json");
    REQUIRE(room.snapshots().size() == 1);
    CHECK(room.snapshots()[0].file() == "snapshots/" + file + "-ready.snapshot");
  }
}

TEST_CASE("The web run score-editor can start from a snapshot with a song for two voices written, and its help says that the song is not PARC's and how to start an empty one") {
  const Room room = roomOfRun("score-editor.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/score-editor-song.snapshot");
  CHECK(room.snapshots()[0].help().find("not PARC's") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("`\"mysong _ chorus 1`") != std::string::npos);
}

TEST_CASE("The web run speech-chip can start from a snapshot with the whole chip drawn, which takes an Alto a long time") {
  const Room room = roomOfRun("speech-chip.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/speech-chip.snapshot");
}

TEST_CASE("The web's runs pi and prime-sieve need nothing of Xerox's: they name the ROM images of our own microcode and have no pack") {
  const std::map<std::string, std::string> romsOf = {{"pi.json", "roms/pi"}, {"prime-sieve.json", "roms/sieve"}};
  const RunFolderFiles                     folder(CommittedRuns::runFolder());
  for (const std::pair<const std::string, std::string>& roms : romsOf) {
    CAPTURE(roms.first);
    const Run run = RunJSON::read(roms.first, folder.text(roms.first));
    CHECK(run.roms() == roms.second);
    CHECK_FALSE(run.hasDrive0());
    CHECK_FALSE(run.hasDrive1());
  }
}
