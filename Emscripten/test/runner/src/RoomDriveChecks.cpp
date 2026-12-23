#include "RoomDriveChecks.hpp"

#include "App.hpp"
#include "PackText.hpp"
#include "Room.hpp"
#include "SheetPNG.hpp"
#include "TestSite.hpp"


const std::string RoomDriveChecks::DRIVES_OF    = R"js(machine => Array.from(document.querySelectorAll('#altoCard' + machine + ' .drives .drive')).map(drive => ({
  label:    drive.querySelector('.label').textContent,
  pack:     drive.querySelector('.pack').textContent,
  download: !drive.querySelector('.downloadPack').disabled
})))js";
const std::string RoomDriveChecks::PRINTER_OF   = R"js(machine => {
  const printer = document.querySelector('#altoCard' + machine + ' .printer');
  return printer === null ? null : { shown: !printer.hidden, empty: !printer.querySelector('p').hidden, sheets: printer.querySelectorAll('img').length, pdf: !printer.querySelector('.downloadPDF').disabled };
})js";
const std::string RoomDriveChecks::COMMAND_LINE = "new.txt _ user.cm\r";

RoomDriveChecks::RoomDriveChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void RoomDriveChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCardDownloadsThePackOfADrive(report); });
  checks.add([this](Report& report) { testCardShowsTheSheetsItsAltoPrints(report); });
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
  report.check("room: the card of an Alto shows the pack of each drive, with Download pack for the drive that holds one",
               drives.stringify() == R"([{"label":"Drive 0","pack":"contralto2/Disks/xmsmall.dsk","download":true},{"label":"Drive 1","pack":"none","download":false}])", drives.stringify());
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().click("#altoTitle1 .name");
  room.page().click("#altoCard1 button.type");
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles", JSON(App::EXECUTIVE_CYCLE + COMMAND_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().click("#altoTitle1 .name");
  room.page().click("#altoCard1 .drives summary");
  room.saveThePage(_tests.build().output("room-drives.png"));
  const std::string    original = TestSite::readFile(_resources.file(Resources::XMSMALL));
  const Page::Download pack     = room.page().download("#altoCard1 .drive .downloadPack");
  const bool           holds    = PackText::of(pack.bytes).find(COMMAND_LINE) != std::string::npos;
  report.check("room: Download pack gives the pack of the drive, through the Worker, under its name, with what its Alto wrote into it",
               pack.name == "xmsmall.dsk" && pack.bytes.size() == original.size() && holds, JSON::object({ { "name", pack.name }, { "size", pack.bytes.size() }, { "holds", holds } }).stringify());
  room.page().click("#altoTitle0 .name");
  room.page().click("#altoCard0 .drives summary");
  const Page::Download idle = room.page().download("#altoCard0 .drive .downloadPack");
  report.check("room: Download pack of another Alto gives its own pack, without what the first one wrote", idle.bytes.size() == original.size() && PackText::of(idle.bytes).find(COMMAND_LINE) == std::string::npos, JSON(idle.name).stringify());
  room.checkNoPageErrors(report);
}

void RoomDriveChecks::testCardShowsTheSheetsItsAltoPrints(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto shows the sheets it prints")) {
    return;
  }
  const JSON printing = JSON::parse(R"json({"machines":[{"label":"Client","drive0":null},{"label":"Server","printer":"dover","drive0":null}]})json");
  const Room room(_tests, "?room=rooms/printing.json", { { "**/rooms/printing.json", App::servedRun(printing) } });
  room.statusOnceSettled();
  const JSON client = room.page().evaluate(PRINTER_OF, JSON(0));
  const JSON server = room.page().evaluate(PRINTER_OF, JSON(1));
  report.check("room: only the card of an Alto with a Dover shows the Printer, with no page yet and Download PDF disabled",
               client["shown"] == JSON(false) && server == JSON::object({ { "shown", true }, { "empty", true }, { "sheets", 0 }, { "pdf", false } }), JSON::object({ { "client", client }, { "server", server } }).stringify());
  for (const int pages : { 1, 2 }) {
    room.page().evaluate("([pages, bytes]) => Module.onAltoPagePrinted(1, pages, new Uint8Array(bytes))", JSON::array({ pages, SheetPNG::byteList() }));
  }
  const JSON printed = room.page().evaluate(PRINTER_OF, JSON(1));
  const JSON status  = room.page().textContent("#roomStatus");
  report.check("room: the card shows a thumbnail of each sheet its Dover prints, and the status says whose card has them",
               printed == JSON::object({ { "shown", true }, { "empty", false }, { "sheets", 2 }, { "pdf", true } }) && status == JSON("Page 2 of the Dover is in the card of Server."), JSON::object({ { "printed", printed }, { "status", status } }).stringify());
  room.page().click("#altoTitle1 .name");
  room.saveThePage(_tests.build().output("room-printer.png"));
  const Page::Download png = room.page().download("#altoCard1 .printer figure:nth-child(2) button");
  report.check("room: Download PNG of a sheet gives its PNG, named after its Alto and the page", png.name == "printing-2-page-2.png" && png.bytes == SheetPNG::bytes(), JSON::object({ { "name", png.name }, { "size", static_cast<int>(png.bytes.size()) } }).stringify());
  const Page::Download pdf = room.page().download("#altoCard1 .downloadPDF");
  report.check("room: Download PDF gives the pages its Alto printed, through the Worker, as a PDF named after it", pdf.name == "printing-2.pdf" && pdf.bytes.compare(0, 5, "%PDF-") == 0, JSON::object({ { "name", pdf.name }, { "start", pdf.bytes.substr(0, 5) } }).stringify());
  room.checkNoPageErrors(report);
}
