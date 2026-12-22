#include "CanvasDisplays_Emscripten.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "Interim_Emscripten.hpp"
#include "Room.hpp"
#include "BackgroundColor.hpp"
#include "Run.hpp"
#include "RunCommand.hpp"
#include "TestReport.hpp"
#include "dover/PrintedPage.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "session/PrintTray.hpp"
#include "system/AltoHardware.hpp"

#include <emscripten/em_js.h>
#include <emscripten/val.h>

#include <sys/stat.h>

#include <fstream>
#include <memory>
#include <string>
#include <vector>

using emscripten::val;


static const char* const CANVAS_ID         = "altoScreen";
static const char* const ERASED_PROMS      = "/erased-proms";
static const char* const MICROCODE_PROMS[] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const CONSTANT_PROMS[]  = { "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM     = "ACSOURCE.OLD";
static const int         MICROCODE_WORDS   = 1024;
static const int         CONSTANT_WORDS    = 256;
static const int         DISPATCH_WORDS    = 256;
static const mode_t      FOLDER_MODE       = 0755;

static PROMImagesFake erasedPROMs;

EM_JS(void, listenToPagesPrinted, (), {
  window.interimPagesPrinted = [];
  Module.onAltoPagePrinted = function(machine, pages, png) {
    window.interimPagesPrinted.push({ machine: machine, pages: pages, png: Array.from(png.slice(0, 24)) });
  };
});

static void erasePROMs() {
  for (const char* prom : MICROCODE_PROMS) {
    erasedPROMs.erase(prom, MICROCODE_WORDS);
  }
  for (const char* prom : CONSTANT_PROMS) {
    erasedPROMs.erase(prom, CONSTANT_WORDS);
  }
  erasedPROMs.erase(DISPATCH_PROM, DISPATCH_WORDS);
}

static void write(const std::string& folder, const PROMImages* proms, const std::string& prom) {
  std::ofstream file(folder + "/" + prom, std::ios::binary);
  for (int address = 0; address < proms->size(prom); address++) {
    file.put((char) proms->read(prom, address));
  }
}

static void writePROMs(const std::string& folder, const PROMImages* proms) {
  mkdir(folder.c_str(), FOLDER_MODE);
  for (const char* prom : MICROCODE_PROMS) {
    write(folder, proms, prom);
  }
  for (const char* prom : CONSTANT_PROMS) {
    write(folder, proms, prom);
  }
  write(folder, proms, DISPATCH_PROM);
}

static void createCanvas() {
  val document = val::global("document");
  val canvas   = document.call<val>("createElement", std::string("canvas"));
  canvas.set("id", std::string(CANVAS_ID));
  document["body"].call<void>("appendChild", canvas);
}

static Run altoIIPrintingOnDover() {
  const std::string              none;
  const std::vector<RunCommand>  noCommands;
  const std::vector<std::string> noTridents;
  const bool                     featured      = false;
  const bool                     printsOnDover = true;
  return Run(none, none, none, none, none, "Alto II XM", "1K", AltoHardware::DEFAULT_HOST_ADDRESS, none, none, none, featured, printsOnDover, noCommands, noTridents, BackgroundColor::BLACK);
}

static std::string bytesText(const val& bytes, int from, int count) {
  std::string text;
  for (int index = from; index < from + count; index++) {
    text += (char) bytes[index].as<int>();
  }
  return text;
}

static int bigEndian(const val& bytes, int at) {
  return (bytes[at].as<int>() << 24) | (bytes[at + 1].as<int>() << 16) | (bytes[at + 2].as<int>() << 8) | bytes[at + 3].as<int>();
}

static void checkPagePrinted() {
  const int                       third = 2;
  const CanvasDisplays_Emscripten displays({ CANVAS_ID, CANVAS_ID, CANVAS_ID });
  InterimMachine_Emscripten       machine(third, &displays, ERASED_PROMS, altoIIPrintingOnDover());
  std::unique_ptr<PrintedPage>    page(new PrintedPage());
  page->setBitsPerInch(384);
  page->setWord(0, 0, 0100000);
  PrintTray tray(&machine);
  tray.pagePrinted(*page);
  val printed = val::global("interimPagesPrinted");
  TestReport::check("InterimMachine_Emscripten tells the page, Module.onAltoPagePrinted, once for each page the Dover prints", printed["length"].as<int>() == 1, std::to_string(printed["length"].as<int>()));
  TestReport::check("InterimMachine_Emscripten tells Module.onAltoPagePrinted first which Alto of the room printed the page, the third", printed[0]["machine"].isNumber() && printed[0]["machine"].as<int>() == third, printed[0]["machine"].isNumber() ? std::to_string(printed[0]["machine"].as<int>()) : "none");
  val         png  = printed[0]["png"];
  std::string size = std::to_string(bigEndian(png, 16)) + "x" + std::to_string(bigEndian(png, 20));
  TestReport::check("InterimMachine_Emscripten gives Module.onAltoPagePrinted the number of pages printed, 1, and the page as a PNG of 3500 by 4096", printed[0]["pages"].as<int>() == 1 && bytesText(png, 1, 3) == "PNG" && size == "3500x4096", size);
}

static void checkPagesPDF() {
  Interim_Emscripten               alto(CANVAS_ID, { CANVAS_ID }, ERASED_PROMS, Room(altoIIPrintingOnDover()));
  const std::vector<unsigned char> pdf   = alto.printedPagesPDF(0);
  const std::string                text(pdf.begin(), pdf.end());
  const std::string                start = text.substr(0, 5);
  TestReport::check("Interim_Emscripten writes the pages its first Alto's Dover printed as a PDF, one page each, none before it prints", start == "%PDF-" && text.find("/Count 0") != std::string::npos, start);
}

int main() {
  listenToPagesPrinted();
  createCanvas();
  erasePROMs();
  writePROMs(ERASED_PROMS, &erasedPROMs);
  checkPagePrinted();
  checkPagesPDF();
  TestReport::done();
  return 0;
}
