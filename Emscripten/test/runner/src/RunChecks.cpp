#include "RunChecks.hpp"

#include "Route.hpp"

#include <algorithm>
#include <cstring>
#include <zlib.h>


const std::vector<RunChecks::WrongRun> RunChecks::WRONG_RUNS = {
  { "two-k.json", R"json({"name":"Two K","controlRAM":"2K","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null})json", "Not started: the run runs/two-k.json says controlRAM \"2K\": it is \"1K\" or \"3K\"", "a control RAM other than 1K or 3K" },
  { "alto-iii.json", R"json({"name":"Alto III","system":"Alto III","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null})json", "Not started: the run runs/alto-iii.json says system \"Alto III\": it is \"Alto I\" or \"Alto II XM\"", "a system other than the Alto I or the Alto II XM" },
  { "no-drive0.json", R"json({"name":"No drive 0","controlRAM":"1K","drive1":null})json", "Not started: the run runs/no-drive0.json has no drive0: it names the pack of drive 0, or null", "no drive0" },
  { "not-json.json", "{ \"name\": ", "Not started: the run runs/not-json.json is not JSON (", "text that is not JSON" },
  { "typed.json", R"json({"name":"Typed","drive0":null,"commands":"?"})json", "Not started: the run runs/typed.json says commands \"?\": it is a list of commands, each with a label and a text", "commands that are not a list" },
  { "unlabelled.json", R"json({"name":"Unlabelled","drive0":null,"commands":[{"label":"Help","text":"?"},{"text":"?"}]})json", "Not started: the run runs/unlabelled.json has command 2 without a label or a text: a command has both, as strings", "a command with no label" },
  { "untyped.json", R"json({"name":"Untyped","drive0":null,"commands":[{"label":"Help","text":""}]})json", "Not started: the run runs/untyped.json has command 1 without a label or a text: a command has both, as strings", "a command with an empty text" },
  { "listed.json", R"json({"name":"Listed","drive0":null,"commands":["?"]})json", "Not started: the run runs/listed.json is not JSON (expected { at character 44)", "a command that is not an object, as RunJSON reads a list of commands only as one of flat objects" },
  { "said.json", R"json({"name":"Said","featured":"yes","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null})json", "Not started: the run runs/said.json says featured \"yes\": it is true or false", "a featured other than true or false, which RunJSON refuses as the launcher does" },
  { "trident-true.json", R"json({"name":"Trident true","drive0":null,"trident2":true})json", "Not started: the run runs/trident-true.json says trident2 true: it names a Trident pack, or null", "a Trident drive that is neither a pack nor null" },
  { "trident-list.json", R"json({"name":"Trident list","drive0":null,"trident0":[]})json", "Not started: the run runs/trident-list.json says trident0 a list: it names a Trident pack, or null", "a Trident drive that is a list" },
  { "sprint.json", R"json({"name":"Sprint","printer":"sprint","drive0":null})json", "Not started: the run runs/sprint.json says printer \"sprint\": it is \"dover\" or null", "a printer other than the Dover" }
};
const std::string RunChecks::TWO_COMMANDS   = R"json([{"label":"Set the date","text":"12/18 1200"},{"label":"Load the microcode","text":"@a"}])json";
const std::string RunChecks::SHOWN_COMMANDS = R"js(() => {
  const panel  = document.getElementById('altoCommands');
  const select = document.getElementById('altoCommand');
  const button = document.getElementById('altoTypeCommand');
  return {
    shown: !panel.hidden,
    label: document.getElementById('altoCommandLabel').hidden ? null : document.getElementById('altoCommandLabel').textContent,
    choices: select.hidden ? null : Array.from(select.options).map(option => option.textContent),
    button: button.textContent,
    code: Array.from(button.querySelectorAll('code')).map(code => code.textContent),
    disabled: button.disabled
  };
})js";
const std::string RunChecks::LONG_COMMANDS_KEPT_INSIDE = R"js(() => {
  const within = (code, container) => code.getBoundingClientRect().right <= container.getBoundingClientRect().right;
  const help   = document.getElementById('altoHelp');
  const button = document.getElementById('altoTypeCommand');
  return {
    help:      Array.from(help.querySelectorAll('code')).every(code => within(code, help)),
    button:    within(button.querySelector('code'), document.getElementById('altoCommands')),
    overflows: document.documentElement.scrollWidth > window.innerWidth
  };
})js";
const std::string RunChecks::PRINTER_PANEL = "() => ({ panel: !document.getElementById('altoPrinter').hidden, empty: document.getElementById('altoPrinterEmpty').textContent, pages: document.querySelectorAll('#altoPrinterPages img').length, pdf: !document.getElementById('altoPrinterPDF').disabled })";
const std::string RunChecks::PRINTED_PAGE  = R"js(async () => {
  const images = document.querySelectorAll('#altoPrinterPages img');
  await images[0].decode();
  const canvas = new OffscreenCanvas(images[0].naturalWidth, images[0].naturalHeight);
  canvas.getContext('2d').drawImage(images[0], 0, 0);
  const corner = canvas.getContext('2d').getImageData(0, images[0].naturalHeight - 1, 1, 1).data;
  const next   = canvas.getContext('2d').getImageData(1, images[0].naturalHeight - 1, 1, 1).data;
  return { thumbnails: images.length, size: images[0].naturalWidth + 'x' + images[0].naturalHeight, corner: Array.from(corner).join(','), next: Array.from(next).join(','), empty: document.getElementById('altoPrinterEmpty').hidden, pdf: !document.getElementById('altoPrinterPDF').disabled };
})js";
const std::string RunChecks::PACK_FILES_IN_THE_WASM = R"js(() => {
  const filesIn = folder => Module.FS.readdir(folder).filter(name => !['.', '..', 'dev', 'proc', 'proms'].includes(name)).flatMap(name => {
    const file = folder + name;
    return Module.FS.isDir(Module.FS.stat(file).mode) ? filesIn(file + '/') : [file];
  });
  return filesIn('/');
})js";

RunChecks::RunChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void RunChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppSaysWhatIsWrongWithARun(report); });
  checks.add([this](Report& report) { testAppShowsThePrinterOnlyForARunThatPrintsOnTheDover(report); });
  checks.add([this](Report& report) { testAppShowsEachPagePrintedInThePrinterPanel(report); });
  checks.add([this](Report& report) { testAppBootsTheRunOfTheURL(report); });
  checks.add([this](Report& report) { testAppShowsTheDescriptionAndHelpOfTheRun(report); });
  checks.add([this](Report& report) { testAppShowsTheCommandsOfTheRun(report); });
  checks.add([this](Report& report) { testAppTypesTheTextOfTheCommandChosen(report); });
  checks.add([this](Report& report) { testAppWrapsTheLongCommandsOfARun(report); });
  checks.add([this](Report& report) { testAppTypesTheCommandOnTheAlto(report); });
  checks.add([this](Report& report) { testAppIgnoresTheOldDiskParameters(report); });
  checks.add([this](Report& report) { testAppBootsARunWithAPackInDrive1(report); });
  checks.add([this](Report& report) { testAppSaysItBootsNothingWithNoPackInDrive0(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchThePack(report); });
  checks.add([this](Report& report) { testAppConnectsATridentBoardForARunWithTridentDrives(report); });
  checks.add([this](Report& report) { testAppReadsWhichTridentPacksOfARunAreBlank(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchATridentPack(report); });
}

JSON RunChecks::runWith(const JSON& drive0, const JSON& drive1) {
  JSON run = JSON::object({ { "name", "Test run" }, { "controlRAM", "1K" } });
  run.set("drive0", drive0);
  run.set("drive1", drive1);
  return run;
}

JSON RunChecks::tridentRun() {
  return JSON::parse(R"json({"name":"Trident run","controlRAM":"1K","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null,"trident0":"blank T-80","trident1":"disks/trident/test.dsk80","trident2":null})json");
}

JSON RunChecks::longCommandsRun() {
  std::string longName;
  for (int repeat = 0; repeat < 16; repeat++) {
    longName += "Smalltalk76";
  }
  const JSON commands = JSON::array({
    JSON::object({ { "label", "Outline text selections" }, { "text", "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'" } }),
    JSON::object({ { "label", "Copy a file of a long name" }, { "text", "Copy " + longName + ".st _ old.st" } })
  });
  std::string help;
  for (const JSON& command : commands.items()) {
    help += (help.empty() ? "" : " ") + std::string("Type `") + command["text"].asString() + "`.";
  }
  JSON run = JSON::object({ { "name", "Long commands" }, { "drive0", JSON() }, { "help", help } });
  run.set("commands", commands);
  return run;
}

std::string RunChecks::pngChunk(const std::string& type, const std::string& data) {
  const auto bigEnd32 = [](unsigned long value) {
    return std::string({ static_cast<char>((value >> 24) & 0xFF), static_cast<char>((value >> 16) & 0xFF), static_cast<char>((value >> 8) & 0xFF), static_cast<char>(value & 0xFF) });
  };
  const std::string typed = type + data;
  const uLong       crc   = crc32(0L, reinterpret_cast<const Bytef*>(typed.data()), static_cast<uInt>(typed.size()));
  return bigEnd32(data.size()) + typed + bigEnd32(crc);
}

std::string RunChecks::sheetPNG() {
  const size_t width  = 3;
  const size_t height = 64;
  std::string  header(13, '\0');
  header[3] = static_cast<char>(width);
  header[7] = static_cast<char>(height);
  header[8] = 1;
  std::string rows(height * 2, static_cast<char>(0xFF));
  for (size_t row = 0; row < height; row++) {
    rows[row * 2] = 0;
  }
  rows[(height - 1) * 2 + 1] = 0x7F;
  uLongf      size = compressBound(static_cast<uLong>(rows.size()));
  std::string deflated(size, '\0');
  compress(reinterpret_cast<Bytef*>(&deflated[0]), &size, reinterpret_cast<const Bytef*>(rows.data()), static_cast<uLong>(rows.size()));
  deflated.resize(size);
  return std::string("\x89PNG\r\n\x1A\n", 8) + pngChunk("IHDR", header) + pngChunk("IDAT", deflated) + pngChunk("IEND", "");
}

std::string RunChecks::gzipped(const std::string& bytes) {
  z_stream stream;
  std::memset(&stream, 0, sizeof stream);
  deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY);
  std::string gzip(deflateBound(&stream, static_cast<uLong>(bytes.size())), '\0');
  stream.next_in   = reinterpret_cast<Bytef*>(const_cast<char*>(bytes.data()));
  stream.avail_in  = static_cast<uInt>(bytes.size());
  stream.next_out  = reinterpret_cast<Bytef*>(&gzip[0]);
  stream.avail_out = static_cast<uInt>(gzip.size());
  deflate(&stream, Z_FINISH);
  gzip.resize(stream.total_out);
  deflateEnd(&stream);
  return gzip;
}

void RunChecks::testAppSaysWhatIsWrongWithARun(Report& report) const {
  for (const WrongRun& wrong : WRONG_RUNS) {
    const App         app(_tests, "?run=runs/" + wrong.file, { { "**/runs/" + wrong.file, Route::fulfill(200, "application/json", wrong.body) } });
    const std::string status  = app.statusOnceSettled();
    const auto        fetched = app.requestsWhere([](const std::string& request) { return request.find("/ROM/") != std::string::npos || App::endsWith(request, ".dsk"); });
    JSON              got     = JSON::object({ { "status", status } });
    got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
    report.check("app: says what is wrong with a run with " + wrong.what + ", and fetches no PROM nor pack", status.rfind(wrong.status, 0) == 0 && fetched.empty(), got.stringify());
    app.checkNoPageErrors(report);
  }
}

App RunChecks::openPrinterRun() const {
  const JSON printer = JSON::parse(R"json({"name":"Printer run","controlRAM":"1K","printer":"dover","drive0":null,"drive1":null})json");
  App        app(_tests, "?run=runs/printer.json", { { "**/runs/printer.json", App::servedRun(printer) } });
  app.page().waitedForFunction("() => document.getElementById('altoStatus').textContent.startsWith('Running.')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return app;
}

void RunChecks::testAppShowsThePrinterOnlyForARunThatPrintsOnTheDover(Report& report) const {
  {
    const App  app   = openPrinterRun();
    const JSON shown = app.page().evaluate(PRINTER_PANEL);
    report.check("app: a run with \"printer\": \"dover\" shows the Printer panel, with no page yet and Download PDF disabled", shown["panel"].asBoolean() && shown["empty"] == JSON("No pages yet: the Dover's sheets show here as they come out.") && shown["pages"] == JSON(0) && !shown["pdf"].asBoolean(), shown.stringify());
    app.checkNoPageErrors(report);
  }
  const App other(_tests, "?run=runs/plain.json", { { "**/runs/plain.json", App::servedRun(runWith(JSON(), JSON())) } });
  other.statusOnceSettled();
  const JSON hidden = other.page().evaluate("() => document.getElementById('altoPrinter').hidden");
  report.check("app: a run without a printer hides the Printer panel", hidden.asBoolean(), hidden.stringify());
}

void RunChecks::testAppShowsEachPagePrintedInThePrinterPanel(Report& report) const {
  const App         app   = openPrinterRun();
  const std::string sheet = sheetPNG();
  JSON              bytes = JSON::array({});
  for (const char byte : sheet) {
    bytes.add(static_cast<int>(static_cast<unsigned char>(byte)));
  }
  app.page().evaluate("bytes => Module.onAltoPagePrinted(0, 1, new Uint8Array(bytes))", bytes);
  const JSON shown = app.page().evaluate(PRINTED_PAGE);
  report.check("app: the Printer panel shows a thumbnail of each page printed, stood up as the sheet comes out: its bottom left pixel black, the next one white",
               shown["thumbnails"] == JSON(1) && shown["size"] == JSON("3x64") && shown["corner"] == JSON("0,0,0,255") && shown["next"] == JSON("255,255,255,255") && shown["empty"].asBoolean() && shown["pdf"].asBoolean(), shown.stringify());
  const Page::Download png   = app.page().download("#altoPrinterPages button");
  JSON                 start = JSON::array({});
  for (size_t index = 0; index < 4 && index < png.bytes.size(); index++) {
    start.add(static_cast<int>(static_cast<unsigned char>(png.bytes[index])));
  }
  JSON pngGot = JSON::object({ { "name", png.name } });
  pngGot.set("start", start);
  report.check("app: Download PNG of a page gives the PNG of the sheet, named after the run and the page", png.name == "printer-page-1.png" && png.bytes.compare(0, 4, "\x89PNG") == 0, pngGot.stringify());
  const Page::Download pdf = app.page().download("#altoPrinterPDF");
  report.check("app: Download PDF gives the pages printed as a PDF named after the run", pdf.name == "printer.pdf" && pdf.bytes.compare(0, 5, "%PDF-") == 0, JSON::object({ { "name", pdf.name }, { "start", pdf.bytes.substr(0, 5) } }).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppBootsTheRunOfTheURL(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "boots the run of the URL")) {
    return;
  }
  const App         app(_tests, "?run=runs/games.json");
  const std::string status  = app.statusOnceSettled();
  const auto        fetched = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk") || App::endsWith(request, ".json"); });
  const std::string run     = app.page().textContent("#altoRun");
  JSON              got     = JSON::object({ { "status", status } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: ?run=runs/games.json fetches the run, then games.dsk from restricted/, the path of its drive0, and runs it in drive 0", status == "Running. Drive 0: contralto2/Disks/games.dsk. Drive 1: none." && BrowserTests::json(fetched) == R"(["/app/runs/games.json","/app/restricted/contralto2/Disks/games.dsk"])", got.stringify());
  report.check("app: shows the name of the run, its Alto and its control RAM", run == "Games (games), Alto II XM, 1K control RAM", JSON(run).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppShowsTheDescriptionAndHelpOfTheRun(Report& report) const {
  const JSON described = JSON::parse(R"json({"name":"Described","description":"What this run is","help":"Type ? at the Executive.","drive0":null})json");
  const JSON plain     = JSON::parse(R"json({"name":"Plain","drive0":null})json");
  JSON       shown     = JSON::array({});
  for (const auto& [file, run] : std::vector<std::pair<std::string, JSON>>({ { "described.json", described }, { "plain.json", plain } })) {
    const App app(_tests, "?run=runs/" + file, App::withoutPROMs({ { "**/runs/" + file, App::servedRun(run) } }));
    app.statusOnceSettled();
    shown.add(app.page().evaluate("() => ({ run: document.getElementById('altoRun').textContent, description: document.getElementById('altoDescription') === null ? null : document.getElementById('altoDescription').textContent, help: document.getElementById('altoHelp') === null ? null : document.getElementById('altoHelp').textContent })"));
    app.checkNoPageErrors(report);
  }
  report.check("app: shows the description and the help of the run near its name, and nothing for a run with neither",
               shown.stringify() == R"json([{"run":"Described, Alto II XM, 1K control RAM","description":"What this run is","help":"Type ? at the Executive."},{"run":"Plain, Alto II XM, 1K control RAM","description":"","help":""}])json", shown.stringify());
}

void RunChecks::testAppShowsTheCommandsOfTheRun(Report& report) const {
  const std::vector<std::pair<std::string, std::string>> runs = { { "none.json", "" }, { "empty.json", "[]" }, { "one.json", R"json([{"label":"Start Smalltalk-76","text":"resume xmsmall.boot"}])json" }, { "two.json", TWO_COMMANDS } };
  std::vector<JSON>                                      shown;
  for (const auto& [file, commands] : runs) {
    JSON run = JSON::object({ { "name", "Commands" }, { "drive0", JSON() } });
    if (!commands.empty()) {
      run.set("commands", JSON::parse(commands));
    }
    const App app(_tests, "?run=runs/" + file, App::withoutPROMs({ { "**/runs/" + file, App::servedRun(run) } }));
    app.statusOnceSettled();
    shown.push_back(app.page().evaluate(SHOWN_COMMANDS));
    app.checkNoPageErrors(report);
  }
  const std::string hidden    = R"json({"shown":false,"label":null,"choices":null,"button":"Type ","code":[""],"disabled":true})json";
  const JSON        firstTwo  = JSON::array({ shown[0], shown[1] });
  report.check("app: shows no Commands panel for a run with no commands or an empty list of them",
               firstTwo.stringify() == "[" + hidden + "," + hidden + "]", firstTwo.stringify());
  report.check("app: shows the one command of a run as its label and a button Type with its text in monospace, disabled while no Alto runs",
               shown[2].stringify() == R"json({"shown":true,"label":"Start Smalltalk-76","choices":null,"button":"Type resume xmsmall.boot","code":["resume xmsmall.boot"],"disabled":true})json", shown[2].stringify());
  report.check("app: shows the commands of a run with several to choose one from, by label, and a button Type with the text of the first in monospace",
               shown[3].stringify() == R"json({"shown":true,"label":null,"choices":["Set the date","Load the microcode"],"button":"Type 12/18 1200","code":["12/18 1200"],"disabled":true})json", shown[3].stringify());
}

void RunChecks::testAppTypesTheTextOfTheCommandChosen(Report& report) const {
  JSON run = JSON::object({ { "name", "Commands" }, { "drive0", JSON() } });
  run.set("commands", JSON::parse(TWO_COMMANDS));
  const App app(_tests, "?run=runs/two.json", App::withoutPROMs({ { "**/runs/two.json", App::servedRun(run) } }));
  app.statusOnceSettled();
  app.page().selectOption("#altoCommand", 1);
  const JSON chosen = app.page().evaluate(SHOWN_COMMANDS);
  report.check("app: choosing another command shows its text in the button Type", chosen["button"] == JSON("Type @a") && chosen["code"].stringify() == R"(["@a"])", chosen.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppWrapsTheLongCommandsOfARun(Report& report) const {
  const JSON                run    = longCommandsRun();
  const std::vector<Device> drawn  = { Device("desktop", 1440, 900, 1, false), Device("iPhone 15 portrait", 393, 659, 3, true) };
  for (const Device& device : drawn) {
    const App app(_tests, "?run=runs/long.json", App::withoutPROMs({ { "**/runs/long.json", App::servedRun(run) } }), {}, device);
    app.statusOnceSettled();
    for (const int index : { 0, 1 }) {
      app.page().selectOption("#altoCommand", index);
      const JSON kept = app.page().evaluate(LONG_COMMANDS_KEPT_INSIDE);
      report.check("app: on the " + device.name() + " window a command too long for a line, " + run["commands"][static_cast<size_t>(index)]["label"].asString() + ", wraps inside the help and the button Type, with no sideways scrolling",
                   kept.stringify() == R"({"help":true,"button":true,"overflows":false})", kept.stringify());
    }
    app.checkNoPageErrors(report);
  }
}

void RunChecks::testAppTypesTheCommandOnTheAlto(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "types the command of the run on the Alto")) {
    return;
  }
  JSON run = runWith("contralto2/Disks/xmsmall.dsk", JSON());
  run.set("commands", JSON::parse(R"json([{"label":"List the files","text":"?"}])json"));
  const App app(_tests, "?run=runs/listing.json", { { "**/runs/listing.json", App::servedRun(run) } });
  app.page().waitForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const bool enabled = app.page().evaluate("() => !document.getElementById('altoTypeCommand').disabled").asBoolean();
  const int  before  = app.blackPoints(App::ABOVE_PROMPT);
  app.page().click("#altoTypeCommand");
  app.page().waitForTimeout(App::ANSWER_MILLIS);
  const int  after   = app.blackPoints(App::ABOVE_PROMPT);
  const JSON focused = app.page().evaluate("() => document.activeElement.id");
  JSON       got     = JSON::object({ { "enabled", enabled }, { "before", before }, { "after", after } });
  got.set("focused", focused);
  report.check("app: the button Type, enabled once the Alto runs, types the text of the command and RETURN on the Alto as a paste does, and gives the screen back the keyboard: the Executive answers ?",
               enabled && before == 0 && after > 0 && focused == JSON("altoScreen"), got.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppIgnoresTheOldDiskParameters(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "ignores disk0, disk and disk1, which a run replaces")) {
    return;
  }
  const App         app(_tests, App::XMSMALL_RUN + "&disk0=games.dsk&disk=games.dsk&disk1=games.dsk");
  const std::string status  = app.statusOnceSettled();
  const auto        fetched = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk") || App::endsWith(request, ".json"); });
  JSON              got     = JSON::object({ { "status", status } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: ignores disk0, disk and disk1: a run names the packs, runs/xmsmall.json here", status == "Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: none." && BrowserTests::json(fetched) == R"(["/app/runs/xmsmall.json","/app/restricted/contralto2/Disks/xmsmall.dsk"])", got.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppBootsARunWithAPackInDrive1(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "puts the pack of the run's drive1 in drive 1")) {
    return;
  }
  const App         app(_tests, "?run=runs/two-drives.json", { { "**/runs/two-drives.json", App::servedRun(runWith("contralto2/Disks/xmsmall.dsk", "contralto2/Disks/games.dsk")) } });
  const std::string status = app.statusOnceSettled();
  auto              packs  = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk"); });
  std::sort(packs.begin(), packs.end());
  JSON got = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("app: a run with drive1 fetches its pack too and runs xmsmall.dsk in drive 0, games.dsk in drive 1", status == "Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: contralto2/Disks/games.dsk." && BrowserTests::json(packs) == R"(["/app/restricted/contralto2/Disks/games.dsk","/app/restricted/contralto2/Disks/xmsmall.dsk"])", got.stringify());
  const bool executive = app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halt      = app.halt();
  report.check("app: with a pack in drive 1 too, runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), halt.isNull() ? "undefined" : halt.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppSaysItBootsNothingWithNoPackInDrive0(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "says the screen stays blank with no pack in drive 0")) {
    return;
  }
  const App         app(_tests, "?run=runs/empty.json", { { "**/runs/empty.json", App::servedRun(runWith(JSON(), JSON())) } });
  const std::string status = app.statusOnceSettled();
  const auto        packs  = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk"); });
  JSON              got    = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("app: a run with null in drive0 runs the Alto with no pack and says its screen stays blank", status == "Running. Drive 0: none. Drive 1: none. With no pack in drive 0 the Alto boots nothing: its screen stays blank." && packs.empty(), got.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppSaysItCannotFetchThePack(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "says it cannot fetch a pack that is not on the server")) {
    return;
  }
  const App         app(_tests, "?run=runs/nope.json", { { "**/runs/nope.json", App::servedRun(runWith("contralto2/Disks/nope.dsk", JSON())) } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the pack of the run from its folder under restricted/ when it is not there", status.rfind("Not started: cannot fetch the pack nope.dsk from restricted/contralto2/Disks/ (", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppConnectsATridentBoardForARunWithTridentDrives(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "connects a Trident board for a run that names Trident drives")) {
    return;
  }
  const App         app(_tests, "?run=runs/trident.json", { { "**/runs/trident.json", App::servedRun(tridentRun()) }, { "**/restricted/disks/trident/test.dsk80.gz", Route::fulfill(200, "application/gzip", gzipped(std::string(T80_IMAGE_BYTES, '\0'))) } });
  const std::string status = app.statusOnceSettled();
  const auto        packs  = app.requestsWhere([](const std::string& request) { return request.find("/disks/trident/") != std::string::npos; });
  JSON              got    = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("app: a run that names Trident drives fetches the gzip-compressed image of each Trident pack it names, test.dsk80.gz from restricted/disks/trident/, makes a blank T-80 for \"blank T-80\", and says which pack each Trident drive holds",
               status == "Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: none. Trident 0: blank T-80. Trident 1: disks/trident/test.dsk80." && BrowserTests::json(packs) == R"(["/app/restricted/disks/trident/test.dsk80.gz"])", got.stringify());
  const JSON kept = app.page().evaluate(PACK_FILES_IN_THE_WASM);
  report.check("app: once the Alto has its packs, Diablo and Trident, their files leave the memory of the wasm", kept.size() == 0, kept.stringify());
  const bool executive = app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halt      = app.halt();
  report.check("app: with a Trident board, runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), halt.isNull() ? "undefined" : halt.stringify());
  const JSON tasks = app.page().evaluate(R"js(() => ['TRIDENT OUT', 'TRIDENT IN'].map(task => {
  const name = document.querySelector('#activityTasks [data-task="' + task + '"] .name');
  return name === null ? null : name.textContent + ': ' + name.title;
}))js");
  report.check("app: with a Trident board, the activity panel shows the Trident tasks by name, in the disk group", tasks.stringify() == R"json(["TRIDENT OUT: Trident output task (disk)","TRIDENT IN: Trident input task (disk)"])json", tasks.stringify());
  const JSON drives = app.page().evaluate("() => Array.from(document.querySelectorAll('#activityTridents .row')).map(row => row.textContent)");
  report.check("app: with a Trident board, the activity panel shows a row for each Trident drive that holds a pack, Trident 0 and Trident 1, with read and write lights", drives.stringify() == R"(["Trident 0readwrite","Trident 1readwrite"])", drives.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppReadsWhichTridentPacksOfARunAreBlank(Report& report) const {
  const App  app(_tests, "", App::withoutPROMs());
  const JSON run   = JSON::parse(R"json({"drive0":null,"trident0":"blank T-80","trident1":"disks/trident/test.dsk80","trident2":"blank T-300"})json");
  const JSON named = app.page().evaluate("text => Module.readRun('runs/trident.json', text).tridents.slice(0, 4)", run.stringify());
  report.check("app: a run says which of its Trident packs are blank, made in memory, as BlankTridentPack names them, and which are images to fetch",
               named.stringify() == R"json([{"name":"blank T-80","blank":true},{"name":"disks/trident/test.dsk80","blank":false},{"name":"blank T-300","blank":true},{"name":"","blank":false}])json", named.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppSaysItCannotFetchATridentPack(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "says it cannot fetch a Trident pack that is not on the server")) {
    return;
  }
  const App         app(_tests, "?run=runs/trident.json", { { "**/runs/trident.json", App::servedRun(tridentRun()) }, { "**/restricted/disks/trident/test.dsk80.gz", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the compressed image of a Trident pack from its folder under restricted/ when it is not there", status.rfind("Not started: cannot fetch the pack test.dsk80.gz from restricted/disks/trident/ (", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}
