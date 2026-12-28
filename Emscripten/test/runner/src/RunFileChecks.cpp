#include "RunFileChecks.hpp"

#include <algorithm>


const std::string                                             RunFileChecks::MASTSTLK_COMMAND     = "altost80 altost80feb8.im";
const std::string                                             RunFileChecks::MOUSE_HELP           = "Mouse: left RED, middle or Option+click (Alt+click) YELLOW, right BLUE.";
const std::vector<std::string>                                RunFileChecks::BRAVO_X_HELP         = { MOUSE_HELP, "Save all", "Documents", "Get", "Exec", "`BravoX`" };
const std::vector<std::pair<std::string, std::string>>        RunFileChecks::BRAVO_X_RUNS         = { { "bravox.json", "Bravo X starts by itself." }, { "bravox-bfs.json", "Type `BravoX` to start Bravo X." }, { "bravox54.json", "Type `BravoX` to start Bravo X." } };
const std::string                                             RunFileChecks::BRAVO_HELP           = "Type `Bravo` to start Bravo. " + MOUSE_HELP + " In the text RED selects a character, YELLOW a word, and BLUE extends the selection. Bravo's commands are one typed letter: `i` (Insert) types before the selection until ESC, `d` (Delete) deletes it, `p` (Put) saves the document and `g` (Get) opens one, each on the file name typed then ESC, and `q` (Quit) then Return goes back to the Executive.";
const std::vector<std::string>                                RunFileChecks::BRAVO_RUNS           = { "bcplprog.json", "boggsifsscavdisk.json", "bravo.json", "cable-diag.json", "diag.json", "diags.json", "gamesb.json", "gsl.json", "ifs-trident.json", "ifs.json", "josh.json", "mesa5.json", "mesaprog.json", "nonprog-bfs.json", "nonprog.json", "proofreader.json", "st76boot.json", "st76experiment.json", "stancsl.json", "tdisk4.json", "tdisk8.json", "trident-blank.json", "xmst76.json" };
const std::vector<std::string>                                RunFileChecks::SMALLTALK_76_RUNS    = { "xmsmall.json", "st76.json", "xmst76.json", "diablo44-blank.json", "st80.json", "st76-boots.json" };
const std::vector<RunFileChecks::Smalltalk80>                 RunFileChecks::SMALLTALK_80_RUNS    = { { "st80-asprstlk.json", "asprstlk.dsk", "fillram;d80load alto.im" }, { "st80-st80src.json", "st80src.dsk", "fillram;alto80load alto.im" } };
const std::vector<std::string>                                RunFileChecks::MUSIC_TYPED          = { "12/18 1200", "@hh", "resume hh.sv2", "hh p" };
const std::vector<std::string>                                RunFileChecks::ANIMATION_TYPED      = { "12/18 1200", "@a", "resume asmall.sv", "3+4" };
const std::vector<std::string>                                RunFileChecks::ANIMATION_KEYS       = { "LF", "Down arrow", "Return", "Esc", "Shift+2", "Left arrow", "Shift+'" };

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
  checks.add([this](Report& report) { testCommittedFilesMarkTheirCommands(report); });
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
  wanted.insert(wanted.end(), { "ale.json", "basic.json", "beads.json", "cholla.json", "gateway.json", "griffin.json", "jam.json", "kal.json", "kids.json", "laurel-jam.json", "loom.json", "mockingbird.json", "optical-mouse.json", "simmos.json", "straw.json", "tajo.json", "tex.json" });
  std::sort(wanted.begin(), wanted.end());
  report.check("runs: the 3K control RAM is for the Smalltalk-80 runs, the Mesa Alto Gateway, whose GateParameterAlto stops on the 1K RAM, Griffin, JaM, Mockingbird, SimMOS, Straw, TeX and the programs for children, written in Mesa 6, whose screen stays blank on it, BASIC and Kal, which refuse to run without it, ALE and Beads, which fall into Swat on the 1K RAM, Cholla, which misses clicks on it, Tajo, which is slower on it, JaM inside Laurel, which does not start on the 1K RAM, the chip of the optical mouse, whose SIF stops on it, and Loom, which has not enough memory without it", threeK == wanted, strings(threeK).stringify());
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
  report.check("runs: nonprog, nonprog-bfs, gsl and the other runs that start Bravo from their pack say in their help how to use Bravo, as the Bravo Manual of the Alto User's Handbook tells: typing Bravo at the Executive, the mouse buttons, selecting, and the typed commands Insert, Delete, Put, Get and Quit", unsaidBravo.empty(), strings(unsaidBravo).stringify());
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
