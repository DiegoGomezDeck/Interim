#include "RoomDriveChecks.hpp"

#include "App.hpp"
#include "PackText.hpp"
#include "Room.hpp"
#include "SheetPNG.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"


const std::string RoomDriveChecks::DRIVES_OF            = R"js(machine => Array.from(document.querySelectorAll('#altoCard' + machine + ' .drives .drive')).map(drive => ({
  label:    drive.querySelector('.label').textContent,
  pack:     drive.querySelector('.pack').textContent,
  download: !drive.querySelector('.downloadPack').disabled
})))js";
const std::string RoomDriveChecks::HARDWARE_OF          = R"js(machine => Array.from(document.querySelectorAll('#altoCard' + machine + ' .hardware')).map(row => Array.from(row.children).map(part => part.textContent).join(': ')))js";
const std::string RoomDriveChecks::PRINTER_OF           = R"js(machine => {
  const printer = document.querySelector('#altoCard' + machine + ' .printer');
  return printer === null ? null : { shown: !printer.hidden, empty: !printer.querySelector('p').hidden, sheets: printer.querySelectorAll('img').length, pdf: !printer.querySelector('.downloadPDF').disabled };
})js";
const std::string RoomDriveChecks::OFFERS_TO_START      = R"js(() => Array.from(document.querySelectorAll('#altoCard0 .startFromPack')).map(button => button.checkVisibility()))js";
const std::string RoomDriveChecks::HAS_GAMES            = R"js(machine => document.querySelector('#altoCard' + machine + ' .pack').textContent.startsWith('games.dsk'))js";
const std::string RoomDriveChecks::RECORD_LOWEST_CYCLES = R"js(() => {
  window.interimLowest = [0, 1, 2].map(machine => Module.roomCycles(machine));
  workers.forEach(worker => worker.addEventListener('message', ({ data }) => {
    if (data.kind === 'cycles') {
      window.interimLowest[data.machine] = Math.min(window.interimLowest[data.machine], data.cycles);
    }
  }));
})js";
const std::string RoomDriveChecks::CYCLES_NOW_AND_LATER = R"js(async () => {
  const cycles = () => [0, 1, 2].map(machine => Module.roomCycles(machine));
  const now    = cycles();
  await new Promise(resolve => setTimeout(resolve, 1000));
  return { lowest: window.interimLowest, now, later: cycles(), status: document.getElementById('roomStatus').textContent };
})js";
const std::string RoomDriveChecks::PRINT_TWO_SHEETS     = R"js(([machine, bytes]) => {
  const images = () => Array.from(document.querySelectorAll('#altoCard' + machine + ' .printer img'));
  Module.onAltoPagePrinted(machine, 1, new Uint8Array(bytes));
  const first = images()[0].src;
  Module.onAltoPagePrinted(machine, 2, new Uint8Array(bytes));
  return { first: images().findIndex(image => image.src === first), titles: images().map(image => image.alt) };
})js";
const std::string RoomDriveChecks::RECORD_TABS_OPENED   = R"js(() => {
  const open = window.open;
  window.interimTabs = [];
  window.open = (...asked) => {
    const tab = open.apply(window, asked);
    window.interimTabs.push(tab);
    return tab;
  };
})js";
const std::string RoomDriveChecks::PDF_OF_THE_TAB       = R"js(async () => {
  const [tab]     = window.interimTabs;
  const addressed = () => tab.location.href.startsWith('blob:');
  for (let tries = 0; tries < 100 && !addressed(); tries++) {
    await new Promise(resolve => setTimeout(resolve, 50));
  }
  const pdf   = addressed() ? await fetch(tab.location.href) : new Response('');
  const shown = { tabs: window.interimTabs.length, type: pdf.headers.get('Content-Type'), start: (await pdf.text()).slice(0, 5) };
  tab.close();
  return shown;
})js";
const std::string RoomDriveChecks::COMMAND_LINE         = "new.txt _ user.cm\r";

RoomDriveChecks::RoomDriveChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void RoomDriveChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCardTellsTheDevicesOfItsAlto(report); });
  checks.add([this](Report& report) { testCardDownloadsThePackOfADrive(report); });
  checks.add([this](Report& report) { testCardChangesAPackAndStartsFromIt(report); });
  checks.add([this](Report& report) { testCardStartsOnlyItsAltoAgain(report); });
  checks.add([this](Report& report) { testCardTakesAPackOfADiablo44(report); });
  checks.add([this](Report& report) { testCardKeepsItsPackWhenTheNewOneIsNotAPack(report); });
  checks.add([this](Report& report) { testCardShowsTheSheetsItsAltoPrints(report); });
}

void RoomDriveChecks::testCardTellsTheDevicesOfItsAlto(Report& report) const {
  const JSON equipped = JSON::parse(R"json({"machines":[{"label":"Bare","drive0":null,"hostAddress":"101"},
                                            {"label":"Equipped","drive0":null,"hostAddress":"102","utilityPort":"loudspeaker","printer":"dover","trident0":"blank T-300"}]})json");
  const Room room(_tests, "?room=rooms/equipped.json", { { "**/rooms/equipped.json", App::servedRun(equipped) } });
  room.page().waitedForFunction("() => document.querySelector('#altoCard1') !== null", JSON(), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON hardware = room.page().evaluate("() => [0, 1].map(" + HARDWARE_OF + ")");
  report.check("room: the card of each Alto tells its model and the devices it has: its sound, its printer, its host address on the Ethernet and its Trident packs",
               hardware.stringify() == R"json([["Model: Alto II XM, 1K control RAM","Sound: none","Printer: none","Ethernet: host address 101"],["Model: Alto II XM, 1K control RAM","Sound: loudspeaker on the utility port","Printer: Dover laser printer, with its Orbit board","Ethernet: host address 102","Trident 0: blank T-300"]])json", hardware.stringify());
}

void RoomDriveChecks::testCardDownloadsThePackOfADrive(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto downloads the pack of a drive, with what the Alto wrote into it")) {
    return;
  }
  const JSON copying = JSON::parse(R"json({"machines":[{"label":"Idle","drive0":"contralto2/Disks/xmsmall.dsk"},
                                           {"label":"Copying","drive0":"contralto2/Disks/xmsmall.dsk","commands":[{"label":"Copy a file","text":"copy new.txt _ user.cm"}]}]})json");
  const Room room(_tests, "?room=rooms/copying.json", { { "**/rooms/copying.json", App::servedRun(copying) } });
  room.statusOnceSettled();
  const JSON drives = room.page().evaluate(DRIVES_OF, JSON(1));
  report.check("room: the card of an Alto shows the pack of each drive, with Download for the drive that holds one",
               drives.stringify() == R"([{"label":"Drive 0","pack":"contralto2/Disks/xmsmall.dsk","download":true},{"label":"Drive 1","pack":"none","download":false}])", drives.stringify());
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().click("#altoTitle1 .name");
  room.page().click("#altoCard1 button.type");
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles", JSON(App::EXECUTIVE_CYCLE + COMMAND_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.saveThePage(_tests.build().output("room-drives.png"));
  const std::string    original = TestSite::readFile(_resources.file(Resources::XMSMALL));
  const Page::Download pack     = room.page().download("#altoCard1 .drive .downloadPack");
  const bool           holds    = PackText::of(pack.bytes).find(COMMAND_LINE) != std::string::npos;
  report.check("room: Download gives the pack of the drive, through the Worker, under its name, with what its Alto wrote into it",
               pack.name == "xmsmall.dsk" && pack.bytes.size() == original.size() && holds, JSON::object({ { "name", pack.name }, { "size", pack.bytes.size() }, { "holds", holds } }).stringify());
  room.page().click("#altoTitle0 .name");
  const Page::Download idle = room.page().download("#altoCard0 .drive .downloadPack");
  report.check("room: Download of another Alto gives its own pack, without what the first one wrote", idle.bytes.size() == original.size() && PackText::of(idle.bytes).find(COMMAND_LINE) == std::string::npos, JSON(idle.name).stringify());
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardChangesAPackAndStartsFromIt(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto changes its pack while it runs, and starts from it")) {
    return;
  }
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles", JSON(RUNNING_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().click("#altoTitle0 .name");
  const JSON              offeredBefore = room.page().evaluate(OFFERS_TO_START);
  const Page::FileChooser chooser       = room.page().chooseFile("#altoCard0 .drive .choosePack", _resources.file(Resources::GAMES));
  report.check("room: Change… opens a file chooser for one pack of a Diablo 31 or 44", !chooser.multiple && chooser.accept == ".dsk,.dsk44", chooser.accept);
  room.page().waitedForFunction(HAS_GAMES, JSON(0), App::STATUS_TIMEOUT_MILLIS);
  const JSON drives = room.page().evaluate(DRIVES_OF, JSON(0));
  report.check("room: the card shows that the pack of the drive is from the computer", drives[0]["pack"] == JSON("games.dsk (from your computer)"), drives.stringify());
  const JSON cycles = room.page().evaluate("() => Module.roomCycles(0)");
  report.check("room: the Alto goes on running when its pack changes", cycles.asNumber() > RUNNING_CYCLES, cycles.stringify());
  const JSON offered = JSON::array({ offeredBefore, room.page().evaluate(OFFERS_TO_START) });
  report.check("room: Start from it is offered once the pack of drive 0 has changed", offered.stringify() == "[[false,false],[true,false]]", offered.stringify());
  const std::string    games = TestSite::readFile(_resources.file(Resources::GAMES));
  const Page::Download pack  = room.page().download("#altoCard0 .drive .downloadPack");
  report.check("room: Download gives the pack from the computer under its own name", pack.name == "games.dsk" && pack.bytes.size() == games.size() && PackText::of(pack.bytes) != PackText::of(TestSite::readFile(_resources.file(Resources::XMSMALL))), JSON(pack.name).stringify());
  room.saveThePage(_tests.build().output("room-pack-from-the-computer.png"));
  room.page().click("#altoCard0 .startFromPack");
  const bool restarted = room.page().waitedForFunction("cycles => Module.roomCycles(0) < cycles", JSON(RUNNING_CYCLES), App::CYCLES_TIMEOUT_MILLIS);
  const bool executive = room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halts     = room.page().evaluate("() => window.interimHalts");
  report.check("room: Start from it starts the Alto again with the pack from the computer, and it runs past its Executive with no halt", restarted && executive && halts.size() == 0, App::withCycles(halts.stringify(), room.page()));
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardStartsOnlyItsAltoAgain(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a pack from the computer leaves every Alto running, and Start from it starts only its own again")) {
    return;
  }
  const JSON three = JSON::parse(R"json({"machines":[{"label":"Alone","drive0":"contralto2/Disks/xmsmall.dsk"},
                                         {"label":"Client","hostAddress":"101","drive0":"contralto2/Disks/xmsmall.dsk"},
                                         {"label":"Server","hostAddress":"102","drive0":"contralto2/Disks/xmsmall.dsk"}]})json");
  const Room room(_tests, "?room=rooms/three.json", { { "**/rooms/three.json", App::servedRun(three) } });
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => [0, 1, 2].every(machine => Module.roomCycles(machine) > cycles)", JSON(RUNNING_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().evaluate(RECORD_LOWEST_CYCLES);
  room.page().click("#altoTitle2 .name");
  room.page().chooseFile("#altoCard2 .drive .choosePack", _resources.file(Resources::GAMES));
  room.page().waitedForFunction(HAS_GAMES, JSON(2), App::STATUS_TIMEOUT_MILLIS);
  const JSON changed = room.page().evaluate(CYCLES_NOW_AND_LATER);
  const JSON goingOn = changed["lowest"];
  report.check("room: a pack from the computer leaves its Alto, the one on its cable and the others running",
               goingOn[0].asNumber() >= RUNNING_CYCLES && goingOn[1].asNumber() >= RUNNING_CYCLES && goingOn[2].asNumber() >= RUNNING_CYCLES, changed.stringify());
  const JSON packs = room.page().evaluate("() => [0, 1, 2].map(machine => document.querySelector('#altoCard' + machine + ' .pack').textContent)");
  report.check("room: only the Alto whose drive was changed holds the pack from the computer", packs.stringify() == R"json(["contralto2/Disks/xmsmall.dsk","contralto2/Disks/xmsmall.dsk","games.dsk (from your computer)"])json", packs.stringify());
  room.page().click("#altoCard2 .startFromPack");
  const bool restarted = room.page().waitedForFunction("cycles => window.interimLowest[2] < cycles && Module.roomCycles(2) > cycles", JSON(RUNNING_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON seen      = room.page().evaluate(CYCLES_NOW_AND_LATER);
  const JSON lowest    = seen["lowest"];
  report.check("room: Start from it starts only that Alto again, and the one on its cable goes on",
               restarted && lowest[0].asNumber() >= RUNNING_CYCLES && lowest[1].asNumber() >= RUNNING_CYCLES && lowest[2].asNumber() < RUNNING_CYCLES, seen.stringify());
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardTakesAPackOfADiablo44(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a pack of a Diablo 44 from the computer keeps its name")) {
    return;
  }
  const TemporaryFolder folder;
  const Room            room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  room.page().click("#altoTitle0 .name");
  room.page().chooseFile("#altoCard0 .drive .choosePack", folder.write("blank.dsk44", std::string(DIABLO_44_BYTES, '\0')));
  room.page().waitedForFunction("() => document.querySelector('#altoCard0 .pack').textContent.startsWith('blank')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON drives = room.page().evaluate(DRIVES_OF, JSON(0));
  report.check("room: a pack of a Diablo 44 from the computer keeps its name, which tells the model of its drive", drives[0]["pack"] == JSON("blank.dsk44 (from your computer)"), drives.stringify());
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardKeepsItsPackWhenTheNewOneIsNotAPack(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "an Alto keeps its pack when the file of the computer is not one")) {
    return;
  }
  const TemporaryFolder folder;
  const Room            room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  room.page().click("#altoTitle0 .name");
  room.page().chooseFile("#altoCard0 .drive .choosePack", folder.write("letter.dsk", "not a pack"));
  room.page().waitedForFunction("() => document.getElementById('roomNotice').className === 'warning'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON status = room.page().textContent("#roomStatus");
  report.check("room: a file that is not a pack is refused, and the page says why", status.asString().rfind("Drive 0 keeps its pack: ", 0) == 0 && status.asString().find("letter.dsk holds 10 bytes") != std::string::npos, status.stringify());
  const JSON drives = room.page().evaluate(DRIVES_OF, JSON(0));
  report.check("room: the card still shows the pack that stayed in the drive", drives[0]["pack"] == JSON("contralto2/Disks/xmsmall.dsk"), drives.stringify());
  const JSON cycles = room.page().evaluate("() => Module.roomCycles(0)");
  room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles", cycles, App::CYCLES_TIMEOUT_MILLIS);
  report.check("room: the Alto goes on running with it", room.page().evaluate("() => Module.roomCycles(0)").asNumber() > cycles.asNumber(), App::withCycles(cycles.stringify(), room.page()));
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardShowsTheSheetsItsAltoPrints(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto shows the sheets it prints")) {
    return;
  }
  const JSON printing = JSON::parse(R"json({"machines":[{"label":"Client","drive0":null},{"label":"Server","printer":"dover","drive0":null},{"label":"Writer","utilityPort":"hytype","drive0":null}]})json");
  const Room room(_tests, "?room=rooms/printing.json", { { "**/rooms/printing.json", App::servedRun(printing) } });
  room.statusOnceSettled();
  const JSON client = room.page().evaluate(PRINTER_OF, JSON(0));
  const JSON server = room.page().evaluate(PRINTER_OF, JSON(1));
  const JSON writer = room.page().evaluate(PRINTER_OF, JSON(2));
  report.check("room: only the cards of an Alto with a Dover and of one with a HyType show the Printer, with no page yet and Download PDF disabled",
               client["shown"] == JSON(false) && server == JSON::object({ { "shown", true }, { "empty", true }, { "sheets", 0 }, { "pdf", false } }) && writer == server, JSON::object({ { "client", client }, { "server", server }, { "writer", writer } }).stringify());
  const JSON typed  = room.page().evaluate(PRINT_TWO_SHEETS, JSON::array({ 2, SheetPNG::byteList() }));
  const JSON imaged = room.page().evaluate(PRINT_TWO_SHEETS, JSON::array({ 1, SheetPNG::byteList() }));
  const JSON orders = JSON::object({ { "hytype", typed }, { "dover", imaged } });
  report.check("room: the first sheet printed stays the first with a HyType and goes under the next one with a Dover, which prints the last page first, and the one at the top is always Page 1",
               orders.stringify() == R"({"hytype":{"first":0,"titles":["Page 1","Page 2"]},"dover":{"first":1,"titles":["Page 1","Page 2"]}})", orders.stringify());
  const JSON printed = room.page().evaluate(PRINTER_OF, JSON(1));
  const JSON status  = room.page().textContent("#roomStatus");
  report.check("room: the card shows a thumbnail of each sheet its Alto prints, and the status says whose card has them",
               printed == JSON::object({ { "shown", true }, { "empty", false }, { "sheets", 2 }, { "pdf", true } }) && status == JSON("Sheet 2 is in the card of Server."), JSON::object({ { "printed", printed }, { "status", status } }).stringify());
  room.page().click("#altoTitle1 .name");
  room.saveThePage(_tests.build().output("room-printer.png"));
  const Page::Download png = room.page().download("#altoCard1 .printer figure:nth-child(2) .downloadPNG");
  report.check("room: Download PNG of a sheet gives its PNG, named after its Alto and the page", png.name == "printing-2-page-2.png" && png.bytes == SheetPNG::bytes(), JSON::object({ { "name", png.name }, { "size", static_cast<int>(png.bytes.size()) } }).stringify());
  const Page::Download pdf = room.page().download("#altoCard1 .downloadPDF");
  report.check("room: Download PDF gives the pages its Alto printed, through the Worker, as a PDF named after it", pdf.name == "printing-2.pdf" && pdf.bytes.compare(0, 5, "%PDF-") == 0, JSON::object({ { "name", pdf.name }, { "start", pdf.bytes.substr(0, 5) } }).stringify());
  checkASheetOpensThePDF(report, room);
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::checkASheetOpensThePDF(Report& report, const Room& room) const {
  room.page().evaluate(RECORD_TABS_OPENED);
  room.page().click("#altoCard1 .printer figure:nth-child(2) .openPDF");
  const JSON opened = room.page().evaluate(PDF_OF_THE_TAB);
  report.check("room: a click on a sheet opens one tab with the PDF of all of them, through the Worker", opened == JSON::object({ { "tabs", 1 }, { "type", "application/pdf" }, { "start", "%PDF-" } }), opened.stringify());
  room.page().evaluate("() => { window.open = () => null; }");
  const Page::Download pdf = room.page().download("#altoCard1 .printer figure:nth-child(2) .openPDF");
  report.check("room: a click on a sheet downloads the PDF when the browser does not let a tab open", pdf.name == "printing-2.pdf" && pdf.bytes.compare(0, 5, "%PDF-") == 0, pdf.name);
}
