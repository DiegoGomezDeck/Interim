#include "RunFileChecks.hpp"

#include "Glob.hpp"

#include <algorithm>


const std::string                                             RunFileChecks::MASTSTLK_COMMAND     = "altost80 altost80feb8.im";
const std::string                                             RunFileChecks::MOUSE_HELP           = "Mouse: left RED, middle or Option+click (Alt+click) YELLOW, right BLUE.";
const std::vector<std::string>                                RunFileChecks::BRAVO_X_HELP         = { MOUSE_HELP, "Save all", "Documents", "Get", "Exec", "`BravoX`" };
const std::vector<std::pair<std::string, std::string>>        RunFileChecks::BRAVO_X_RUNS         = { { "bravox.json", "Bravo X starts by itself." }, { "bravox-bfs.json", "Type `BravoX` to start Bravo X." }, { "bravox54.json", "Type `BravoX` to start Bravo X." } };
const std::string                                             RunFileChecks::BRAVO_HELP           = "Type `Bravo` to start Bravo. " + MOUSE_HELP + " In the text RED selects a character, YELLOW a word, and BLUE extends the selection. Bravo's commands are one typed letter: `i` (Insert) types before the selection until ESC, `d` (Delete) deletes it, `p` (Put) saves the document and `g` (Get) opens one, each on the file name typed then ESC, and `q` (Quit) then Return goes back to the Executive.";
const std::vector<std::string>                                RunFileChecks::BRAVO_RUNS           = { "bcpl.json", "bcplprog.json", "boggsifsscavdisk.json", "bravo.json", "cable-diag.json", "diag.json", "diags.json", "gamesb.json", "gsl.json", "ifs-trident.json", "ifs.json", "josh.json", "mesa5.json", "mesaprog.json", "nonprog-bfs.json", "nonprog.json", "proofreader.json", "st76boot.json", "st76experiment.json", "stancsl.json", "tdisk4.json", "tdisk8.json", "trident-blank.json", "xmst76.json" };
const std::vector<std::string>                                RunFileChecks::SMALLTALK_76_RUNS    = { "xmsmall.json", "st76.json", "xmst76.json", "diablo44-blank.json", "st80.json", "st76-boots.json" };
const std::vector<RunFileChecks::Smalltalk80>                 RunFileChecks::SMALLTALK_80_RUNS    = { { "st80-asprstlk.json", "asprstlk.dsk", "fillram;d80load alto.im" }, { "st80-st80src.json", "st80src.dsk", "fillram;alto80load alto.im" } };
const std::vector<std::string>                                RunFileChecks::MUSIC_TYPED          = { "12/18 1200", "@hh", "resume hh.sv2", "hh p" };
const std::vector<std::string>                                RunFileChecks::ANIMATION_TYPED      = { "12/18 1200", "@a", "resume asmall.sv", "3+4" };
const std::vector<std::string>                                RunFileChecks::ANIMATION_KEYS       = { "LF", "Down arrow", "Return", "Esc", "Shift+2", "Left arrow", "Shift+'" };
const std::vector<std::string>                                RunFileChecks::GAMES_PACK_COMMANDS  = { "aclock", "BootFrom AstroRoids.boot", "BattleShip", "breakout", "calculator", "Chess", "clock", "cutie", "dali", "dance", "equinox", "Fly", "BootFrom galaxian.boot", "Go9", "Invaders", "kal", "kal60", "kinetic4", "Life", "Life64", "MasterMind", "maze", "mazewar", "missile", "MugShot", "othello", "pacman7", "BootFrom Petal.Boot", "Pinball", "Pinball-easy", "polygons", "pool", "ppong", "rubic", "SpaceWar", "StarWars", "Trek" };
const std::vector<std::string>                                RunFileChecks::ANIMATION_COMMANDS   = { "12/18 1200", "@a", "resume asmall.sv", "3+4`", "for i to 4 (@ turn 90 go 100)`", "@ home erase`", "for i to 120 (@ go i turn 89)`", "to square size (:size. for i to 4 (@ go size turn 90))`", "for j to 12 (square 80. @ turn 30)`", "\"joe _ turtle`", "joe turn 45 go 80 turn 90 go 80`", "repeat (@ goto mx my)`", "\"disp _ dispframe 16 480 8 220 string 2000`", "show for`", "disp clear`", "to box : pal size (isnew?(\"pal _ turtle. \"size _ 50. SELF draw. !SELF) %draw?(for i to 4 (pal go size turn 90)) %undraw?(pal white. SELF draw. pal black) %turn?(SELF undraw. pal turn :. SELF draw) %grow?(SELF undraw. \"size _ size + :. SELF draw))`", "\"joe _ box`", "joe turn 30`", "joe grow 20`", "\"jill _ box`", "for k to 10 (joe turn 20. jill turn 340)`", "repeat (joe turn 11. jill turn 347)`" };
const std::string                                             RunFileChecks::SHIFT_LF             = "`";
const std::map<std::string, std::vector<std::string>>         RunFileChecks::TYPED_COMMANDS       = {
  { "xmsmall.json", { "resume xmsmall.boot", "Rectangle new fromuser comp.", "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'", "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'" } },
  { "xmst76.json", { "resume xmsmall.boot", "Rectangle new fromuser comp." } },
  { "diablo44-blank.json", { "resume xmsmall.boot", "Rectangle new fromuser comp." } },
  { "st76.json", { "resume release.boot", "ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'", "BitRect new filin: 'actionpic'; show.", "BitRect new filin: 'balloon'; show.", "BitRect new filin: 'defaultpic'; show.", "BitRect new filin: 'elf'; show.", "BitRect new filin: 'toolpic'; show." } },
  { "st80.json", { "resume small.boot", "Rectangle new fromuser comp." } },
  { "st80-asprstlk.json", { "fillram;d80load alto.im", "3+4", "100 factorial" } },
  { "st80-maststlk.json", { MASTSTLK_COMMAND, "3+4", "100 factorial" } },
  { "st80-st80src.json", { "fillram;alto80load alto.im", "fillram;alto80load snapshot.im", "3+4", "100 factorial" } },
  { "animation.json", ANIMATION_COMMANDS },
  { "music.json", { "12/18 1200", "@hh", "resume hh.sv2" } },
  { "animbkup.json", { "12/18 1300", "?" } },
  { "games.json", GAMES_PACK_COMMANDS },
  { "astro-roids.json", { "BootFrom AstroRoids.boot" } },
  { "bravo.json", { "Bravo/e" } },
  { "bravox-bfs.json", { "BravoX" } },
  { "bravox54.json", { "BravoX" } },
  { "dali-clock.json", { "dali" } },
  { "alto-clock.json", { "aclock" } },
  { "calculator.json", { "calculator" } },
  { "dancing-cube.json", { "dance" } },
  { "globe.json", { "equinox" } },
  { "kaleidoscope.json", { "kal", "kal60" } },
  { "kinetic.json", { "kinetic4" } },
  { "petal.json", { "BootFrom Petal.Boot" } },
  { "polygons.json", { "polygons" } },
  { "cholla.json", { "Login", "Alan", "alto", "RunMesa Cholla.image" } },
  { "crumple.json", { "Crumple Secret.txt", "Crumple/c Secret.txt", "Type Secret.txt-CY", "Delete Secret.txt", "Crumple Secret.txt-CY" } },
  { "dds.json", { "Dds", "*.memo" } },
  { "draw.json", { "DRAW" } },
  { "menuedit.json", { "MenuEdit", "Bcpl Lamp.bcpl", "Bcpl LampTables.bcpl", "Bldr Lamp LampTables Menu MenuBox MenuBoxUtils", "Lamp", "Type Lamp.bcpl" } },
  { "fred.json", { "Fred", "PrePress ReadSF LETTER.SF", "PrePress Convert 36/P 720/D 0/R", "PrePress Show", "PrePress MakeAL ACTemp/S LETTER36.AL/O", "Bravo/i" } },
  { "font-sampler.json", { "Bravo/n Fonts.bravo", "Spruce print Fonts.press", "Spruce print CloverCharactersIntro.press", "Spruce print CloverCharactersC3.press", "Spruce print CloverCharactersMP.press" } },
  { "griffin.json", { "Griffin" } },
  { "gypsy.json", { "12/18 1200", "gypsy" } },
  { "simmos.json", { "Mesa JaM (Util.jam).run (SimMOS.jam).run", "(a) (GND) (out) etrans (b) (GND) (out) etrans (out) (out) (VDD) dtrans", "(ins) [ (a) (b) ] .def (outs) [ (out) ] .def (a) (0011) .def (b) (0101) .def", "ins outs arraysim ins arraystrings outs arraystrings", "(Shift.jam) .run", "(Chip.jam) .run", ".quit" } },
  { "tajo.json", { "Mesa.image SmallAltoTajo Blow", "Memo", "Written on an Alto, in a window of its own.", "Type Memo" } },
  { "kids.json", { "Mesa Maze", "Copy Page.press _ Maze.press; Spruce print Page.press", "Copy Page.press _ Maze-solutions.press; Spruce print Page.press", "Mesa Puzzle", "Zoo.words", "Copy Page.press _ Puzzle.press; Spruce print Page.press", "Mesa Math", "Copy Page.press _ Math.drill; Spruce print Page.press", "Copy Page.press _ Math.key; Spruce print Page.press" } },
  { "jam.json", { "JaM", "300 300 .translate 120 (0 0 .moveto 250 0 .drawto 3 .rotate) .cvx .rept -300 -300 .translate", ".erase", "(util.jam) .run", "(tree.jam) .run", "20 230 .translate 2 2 .scale 6 tree", ".quit" } },
  { "crttest.json", { "CRTTEST" } },
  { "dmt.json", { "BootFrom DMT.BOOT" } },
  { "icarus.json", { "icarus2" } },
  { "madtest.json", { "MADTEST" } },
  { "markup.json", { "MARKUP" } },
  { "neptune.json", { "Neptune" } },
  { "sil.json", { "Sil OMCircuit.sil", "Sil OpticalMouse.sil", "Sil om-fig10.sil", "Sil" } },
  { "missile-command.json", { "missile" } },
  { "pinball.json", { "Pinball", "Pinball-easy" } },
  { "star-wars.json", { "StarWars" } },
  { "breakout.json", { "breakout" } },
  { "galaxian.json", { "BootFrom galaxian.boot" } },
  { "invaders.json", { "Invaders" } },
  { "iran-wars.json", { "BootFrom IranWars.boot" } },
  { "pac-man.json", { "pacman7" } },
  { "pac-man-6.json", { "Z-PACMAN" } },
  { "polish-pong.json", { "ppong" } },
  { "pool.json", { "pool" } },
  { "cutie.json", { "cutie" } },
  { "life.json", { "Life64" } },
  { "mastermind.json", { "MasterMind" } },
  { "maze.json", { "maze" } },
  { "mugshot.json", { "MugShot" } },
  { "othello.json", { "othello" } },
  { "reversi.json", { "BootFrom Reversi.boot" } },
  { "rubic.json", { "rubic" } },
  { "trek-79.json", { "SpaceWar" } },
  { "turkey.json", { "Turkey" } },
  { "gamesb.json", { "BattleShip", "Chess", "Fly", "Go9", "Invaders", "Kinetic4", "MasterMind", "maze", "MugShot", "Pinball-easy", "Pool", "spacewar", "Trek", "Turkey", "Z-PACMAN" } },
  { "clark-games.json", { "AClock", "Dali", "Equinox", "Kal", "Kal60", "Kinetic4", "Maze", "PacMan7", "Polygons", "Pool", "PPong" } },
  { "mesa5.json", { "Binder", "Bravo", "Compiler", "Mesa", "Neptune", "Mesa tachy" } },
  { "st76-boots.json", { "Install", "resume calendar.boot", "resume xmcalendar.boot", "resume QuickSilver.boot" } },
  { "alto-boots.json", { "Install", "BootFrom Boggs.boot", "BootFrom CRTTest.boot", "BootFrom DMT.boot", "BootFrom EDP.boot", "BootFrom EtherLoad.boot", "BootFrom FTP.boot", "BootFrom Invaders.boot", "BootFrom Kal.boot", "BootFrom KeyTest.boot", "BootFrom MadTest.boot", "BootFrom MissileCommand.boot", "BootFrom Neptune.boot", "BootFrom NetExec.boot", "BootFrom PinBall.boot", "BootFrom Pool.boot", "BootFrom Reversi.boot", "BootFrom StarWars.boot", "BootFrom Trek.boot", "BootFrom What.boot" } },
  { "keytest.json", { "BootFrom KeyTest.boot" } },
  { "netboot-games.json", { "Install", "BootFrom AstroRoids.boot", "BootFrom DMT-netboot.boot", "BootFrom Galaxians.boot", "BootFrom Invaders-netboot.boot", "BootFrom IranWars.boot", "BootFrom Pinball-netboot.boot", "BootFrom Pool-netboot.boot", "BootFrom StarTrek.boot", "BootFrom StarWars-netboot.boot" } },
  { "st80-dec80.json", { "Install", "resume small.boot" } },
  { "mesa6.json", { "Install", "Draw", "Neptune", "Mesa PressOut triarithimpl triangles" } },
  { "gateway.json", { "Install", "InstallSwat", "RunMesa Gateway" } },
  { "spruce-server-trident.json", { "spruce" } },
  { "ifs-trident.json", { "tfu certify 1", "tfu erase", "tfu directory" } },
  { "trident-blank.json", { "tfu certify 1", "tfu erase", "tfu directory" } },
  { "ivy.json", { "SetTime/mz", "IFS" } },
  { "cable-diag.json", { "Ftp", "Retrieve DIAG.CM", "Quit" } },
  { "spruce-print.json", { "Spruce print align.press" } },
  { "symmetry.json", { "Spruce print xxx-1.press", "Spruce print xxx-p4m.press", "Spruce print yyy-p4-a.press", "@Groups.cm@" } },
  { "orbittest.json", { "orbittest" } },
  { "nonprog.json", { "Bravo/e", "CHAT", "DRAW", "Laurel", "MARKUP", "Neptune" } },
  { "stancsl.json", { "Draw", "icarus2", "Laurel", "Markup", "Neptune", "Sil" } },
  { "nonprog-bfs.json", { "Bravo/e" } },
  { "poppy.json", { "RunMesa Poppy.image" } },
  { "basic.json", { "Laurel", "Basic", "DEG", "10 FOR A=0 TO 360 STEP 30", "20 PRINT TAB(30+25*SIN(A));\"*\"", "30 NEXT A", "RUN", "PRINT SQR(2)", "HELP", "QUIT" } },
  { "kal.json", { "Laurel", "Kal", "1 5 1 100 12000 1 3 7", "1 7 3 10000 5000 1 9 5", "q" } },
  { "fog.json", { "Laurel", "Hare.txt", "Fog", "Gettysburg.txt" } },
  { "mockingbird.json", { "Mesa.image music.bcd ballgame", "demo" } },
  { "straw.json", { "Mesa.image Straw", "Page.press" } },
  { "beads.json", { "Mesa beads", "noop2", "nnmny", "half" } },
  { "tex.json", { "Mesa.image Tex", "\\input demo", "\\input math", "I wrote this on an Alto, and $a^2+b^2=c^2$.\\par\\vfill\\eject", "\\end" } },
  { "josh.json", { "Calculator", "hello" } },
  { "viewdata.json", { "ViewData" } },
  { "proofreader.json", { "Bravo/e", "ProofReader typo.txt", "Type QSpell.Tx" } },
  { "ugh.json", { "UGH" } },
  { "gsl.json", { "CHAT", "DRAW", "Laurel", "MARKUP", "Neptune" } },
  { "bcpl.json", { "CHAT", "DRAW", "MARKUP", "Neptune", "SCAVENGER" } }
};

RunFileChecks::RunFileChecks(const BrowserTests& tests) :
  _runs(tests.build().app("runs"))
{
}

void RunFileChecks::addTheAltoIRunsTo(CheckList& checks) const {
  checks.add([this](Report& report) { testTheMusicRunIsAnAltoIAndSaysWhatToType(report); });
  checks.add([this](Report& report) { testTheAnimationRunIsAnAltoIAndSaysWhatToType(report); });
}

void RunFileChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCommittedFilesSayWhatTheyAreAndWhatToDo(report); });
  checks.add([this](Report& report) { testCommittedFilesNameTheirScreenshots(report); });
  checks.add([this](Report& report) { testCommittedFilesFeatureAFew(report); });
  checks.add([this](Report& report) { testCommittedFilesMarkTheirCommands(report); });
  checks.add([this](Report& report) { testCommittedFilesGiveTheCommandsTheirHelpNames(report); });
}

bool RunFileChecks::includes(const JSON& text, const std::string& part) {
  return text.kind() == JSON::Kind::STRING && text.asString().find(part) != std::string::npos;
}

std::string RunFileChecks::joined(const std::vector<std::string>& texts) {
  std::string joined;
  for (const std::string& text : texts) {
    joined += (joined.empty() ? "" : ", ") + text;
  }
  return joined;
}

JSON RunFileChecks::strings(const std::vector<std::string>& texts) {
  JSON list = JSON::array({});
  for (const std::string& text : texts) {
    list.add(text);
  }
  return list;
}

std::vector<std::string> RunFileChecks::missedIn(const JSON& help, const std::vector<std::string>& texts) {
  std::vector<std::string> missed;
  for (const std::string& text : texts) {
    if (!includes(help, text)) {
      missed.push_back(text);
    }
  }
  return missed;
}

std::vector<std::string> RunFileChecks::smalltalk80Files() {
  std::vector<std::string> files = { "st80-maststlk.json" };
  for (const Smalltalk80& smalltalk80 : SMALLTALK_80_RUNS) {
    files.push_back(smalltalk80.file);
  }
  return files;
}

std::string RunFileChecks::commandOf(const std::string& file) {
  for (const Smalltalk80& smalltalk80 : SMALLTALK_80_RUNS) {
    if (smalltalk80.file == file) {
      return smalltalk80.command;
    }
  }
  return MASTSTLK_COMMAND;
}

void RunFileChecks::testCommittedFilesSayWhatTheyAreAndWhatToDo(Report& report) const {
  const std::vector<CommittedFiles::File> runs = _runs.all();
  std::vector<std::string>              unexplained;
  for (const CommittedFiles::File& run : runs) {
    const JSON& description = run.json["description"];
    const JSON& help        = run.json["help"];
    if (description.kind() != JSON::Kind::STRING || description.asString().empty() || help.kind() != JSON::Kind::STRING || help.asString().empty()) {
      unexplained.push_back(run.file);
    }
  }
  report.check("runs: each committed run has a description, what it is, and a help, what the user can type at the Executive", unexplained.empty(), strings(unexplained).stringify());
  const std::vector<std::string> commanded = smalltalk80Files();
  int                            smalltalk = 0;
  JSON                           wrong     = JSON::array({});
  for (const CommittedFiles::File& run : runs) {
    if (std::find(commanded.begin(), commanded.end(), run.file) == commanded.end()) {
      continue;
    }
    smalltalk++;
    const JSON& help = run.json["help"];
    if (run.json["controlRAM"] != JSON("3K") || !includes(help, commandOf(run.file)) || !includes(help, MOUSE_HELP)) {
      JSON shown = JSON::object({ { "file", run.file } });
      for (const std::string& key : { "controlRAM", "help" }) {
        if (run.json.has(key)) {
          shown.set(key, run.json[key]);
        }
      }
      wrong.add(shown);
    }
  }
  report.check("runs: each Smalltalk-80 run has the 3K control RAM, and its help names the command to type at the Executive and the mouse buttons", smalltalk == 3 && wrong.items().empty(), wrong.stringify());
  std::vector<std::string> threeK;
  for (const CommittedFiles::File& run : runs) {
    if (run.json["controlRAM"] == JSON("3K")) {
      threeK.push_back(run.file);
    }
  }
  std::sort(threeK.begin(), threeK.end());
  std::vector<std::string> wanted = commanded;
  wanted.insert(wanted.end(), { "basic.json", "beads.json", "cholla.json", "gateway.json", "griffin.json", "jam.json", "kal.json", "kids.json", "mockingbird.json", "simmos.json", "straw.json", "tajo.json", "tex.json" });
  std::sort(wanted.begin(), wanted.end());
  report.check("runs: the 3K control RAM is for the Smalltalk-80 runs, the Mesa Alto Gateway, whose GateParameterAlto stops on the 1K RAM, Griffin, JaM, Mockingbird, SimMOS, Straw, TeX and the programs for children, written in Mesa 6, whose screen stays blank on it, BASIC and Kal, which refuse to run without it, Beads, which falls into Swat on the 1K RAM, Cholla, which misses clicks on it, and Tajo, which is slower on it", threeK == wanted, strings(threeK).stringify());
  const auto helpOf = [&runs](const std::string& file) {
    for (const CommittedFiles::File& run : runs) {
      if (run.file == file) {
        return run.json["help"];
      }
    }
    return JSON();
  };
  std::vector<std::string> unnamed;
  for (const std::string& file : SMALLTALK_76_RUNS) {
    if (!includes(helpOf(file), MOUSE_HELP)) {
      unnamed.push_back(file);
    }
  }
  report.check("runs: the Smalltalk-76 runs, xmsmall, st76, xmst76, diablo44-blank, st80 and st76-boots, name the mouse buttons in their help, as Smalltalk-76 menus need YELLOW", unnamed.empty(), strings(unnamed).stringify());
  JSON unsaid = JSON::array({});
  for (const auto& [file, start] : BRAVO_X_RUNS) {
    std::vector<std::string> texts = { start };
    texts.insert(texts.end(), BRAVO_X_HELP.begin(), BRAVO_X_HELP.end());
    const std::vector<std::string> missed = missedIn(helpOf(file), texts);
    if (!missed.empty()) {
      unsaid.add(JSON::object({ { "file", file }, { "unsaid", strings(missed) } }));
    }
  }
  report.check("runs: the Bravo X runs, bravox, bravox-bfs and bravox54, say in their help how to start Bravo X and how to use it, as the Xerox Document System Editor 5.1 manual tells: the mouse buttons, marking a menu command with RED, inserting, selecting, saving with Save all, opening with Documents and Get, and leaving with Exec", unsaid.items().empty(), unsaid.stringify());
  std::vector<std::string> unsaidBravo;
  for (const std::string& file : BRAVO_RUNS) {
    if (!includes(helpOf(file), BRAVO_HELP)) {
      unsaidBravo.push_back(file);
    }
  }
  report.check("runs: nonprog, nonprog-bfs, gsl and the other runs whose packs hold Bravo.run say in their help how to use Bravo, as the Bravo Manual of the Alto User's Handbook tells: typing Bravo at the Executive, the mouse buttons, selecting, and the typed commands Insert, Delete, Put, Get and Quit", unsaidBravo.empty(), strings(unsaidBravo).stringify());
}

void RunFileChecks::testTheMusicRunIsAnAltoIAndSaysWhatToType(Report& report) const {
  const JSON               music  = _runs.named("music.json");
  std::vector<std::string> texts  = MUSIC_TYPED;
  texts.insert(texts.end(), { "LF", "Down arrow", "Return" });
  const std::vector<std::string> missed = missedIn(music["help"], texts);
  JSON got = JSON::object({ { "system", music["system"] }, { "description", music["description"] } });
  got.set("missed", strings(missed));
  report.check("runs: music.json, the Smalltalk-72 Music System, runs on the Alto I, says so in its description, and its help names what to type: " + joined(MUSIC_TYPED) + ", the LF key (Down arrow) and Return",
               music["system"] == JSON("Alto I") && includes(music["description"], "Alto I") && missed.empty(), got.stringify());
}

void RunFileChecks::testTheAnimationRunIsAnAltoIAndSaysWhatToType(Report& report) const {
  const JSON               animation = _runs.named("animation.json");
  std::vector<std::string> texts     = ANIMATION_TYPED;
  texts.insert(texts.end(), ANIMATION_KEYS.begin(), ANIMATION_KEYS.end());
  texts.insert(texts.end(), { "no music", "music.json" });
  const std::vector<std::string> missed = missedIn(animation["help"], texts);
  JSON got = JSON::object({ { "system", animation["system"] } });
  got.set("missed", strings(missed));
  report.check("runs: animation.json, the Smalltalk-72 Animation System, runs on the Alto I, and its help names what to type: " + joined(ANIMATION_TYPED) + ", the keys " + joined(ANIMATION_KEYS) + ", and that its music is on music.json",
               animation["system"] == JSON("Alto I") && missed.empty(), got.stringify());
}

void RunFileChecks::testCommittedFilesMarkTheirCommands(Report& report) const {
  std::vector<std::pair<std::string, std::string>> commands = { { "xmsmall.json", "resume xmsmall.boot" }, { "st80-maststlk.json", MASTSTLK_COMMAND } };
  for (const Smalltalk80& smalltalk80 : SMALLTALK_80_RUNS) {
    commands.push_back({ smalltalk80.file, smalltalk80.command });
  }
  JSON unmarked = JSON::array({});
  for (const CommittedFiles::File& run : _runs.all()) {
    bool marked = !includes(run.json["help"], "Type ?");
    for (const auto& [file, command] : commands) {
      marked = marked && (file != run.file || includes(run.json["help"], "`" + command + "`"));
    }
    if (!marked) {
      unmarked.add(JSON::object({ { "file", run.file }, { "help", run.json["help"] } }));
    }
  }
  report.check("runs: each committed run marks between backticks the commands its help names, ? and the command that starts its program, so they show in monospace", unmarked.items().empty(), unmarked.stringify());
}

void RunFileChecks::testCommittedFilesGiveTheCommandsTheirHelpNames(Report& report) const {
  JSON wrong = JSON::array({});
  for (const CommittedFiles::File& run : _runs.all()) {
    const auto               typed    = TYPED_COMMANDS.find(run.file);
    const std::vector<std::string> expected = typed == TYPED_COMMANDS.end() ? std::vector<std::string>() : typed->second;
    std::vector<std::string> texts;
    bool                     labelled = true;
    if (run.json.has("commands")) {
      for (const JSON& command : run.json["commands"].items()) {
        const std::string text  = command["text"].kind() == JSON::Kind::STRING ? command["text"].asString() : "";
        const bool        ended = text.size() >= SHIFT_LF.size() && text.compare(text.size() - SHIFT_LF.size(), SHIFT_LF.size(), SHIFT_LF) == 0;
        const std::string shown = ended ? text.substr(0, text.size() - SHIFT_LF.size()) : text;
        texts.push_back(text);
        labelled = labelled && command["label"].kind() == JSON::Kind::STRING && !command["label"].asString().empty() && includes(run.json["help"], "`" + shown + "`");
      }
    }
    if (texts != expected || !labelled) {
      JSON shown = JSON::object({ { "file", run.file } });
      if (run.json.has("commands")) {
        shown.set("commands", run.json["commands"]);
      }
      wrong.add(shown);
    }
  }
  report.check("runs: the committed runs whose help names the commands that start their program give them as commands, each labelled and between backticks in the help, without the backquote, Shift+LF, that ends a Smalltalk-72 line to run it, and the other runs give none", wrong.items().empty(), wrong.stringify());
}

void RunFileChecks::testCommittedFilesFeatureAFew(Report& report) const {
  const std::vector<CommittedFiles::File> runs = _runs.all();
  std::vector<std::string>              featured;
  JSON                                  wrong = JSON::array({});
  for (const CommittedFiles::File& run : runs) {
    if (run.json["featured"] == JSON(true)) {
      featured.push_back(run.file);
    }
    if (run.json.has("featured") && run.json["featured"].kind() != JSON::Kind::BOOLEAN) {
      wrong.add(JSON::object({ { "file", run.file }, { "featured", run.json["featured"] } }));
    }
  }
  JSON got = JSON::object({ { "featured", strings(featured) } });
  got.set("wrong", wrong);
  report.check("runs: some committed runs say featured true, not all, so the launcher starts on a few, and none says featured anything but true or false",
               !featured.empty() && featured.size() < runs.size() && wrong.items().empty(), got.stringify());
}

void RunFileChecks::testCommittedFilesNameTheirScreenshots(Report& report) const {
  const std::vector<CommittedFiles::File> runs    = _runs.all();
  JSON                                  unnamed = JSON::array({});
  for (const CommittedFiles::File& run : runs) {
    const bool isNamed = run.json.has("screenshot") && Glob("screenshots/*.png").matches(run.json["screenshot"].asString());
    if (!isNamed) {
      JSON shown = JSON::object({ { "file", run.file } });
      if (run.json.has("screenshot")) {
        shown.set("screenshot", run.json["screenshot"]);
      }
      unnamed.add(shown);
    }
  }
  report.check("runs: each committed run names its screenshot, a PNG of screenshots/", runs.size() == COMMITTED_RUN_COUNT && unnamed.items().empty(), unnamed.stringify());
}
