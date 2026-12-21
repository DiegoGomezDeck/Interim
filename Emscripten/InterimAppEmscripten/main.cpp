#include "Interim_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "MarkedTextElement_Emscripten.hpp"
#include "MonospaceConsoleText.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "RunCommand.hpp"
#include "RunObject_Emscripten.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "session/SystemName.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <exception>
#include <string>
#include <vector>

using emscripten::val;


static const char* const CANVAS_ID = "altoScreen";
static const int         RUN_ALTO  = 0;

static Interim_Emscripten* interim = NULL;

static void forgetAlto() {
  delete interim;
  interim = NULL;
}

static Run runOf(const std::string& system, const std::string& controlRAM, int hostAddress, const std::string& disk0Path, const std::string& disk1Path, const std::vector<std::string>& tridents,
                 bool printsOnDover) {
  const std::string             unnamed;
  const std::vector<RunCommand> noCommands;
  const bool                    featured = false;
  return Run(unnamed, unnamed, unnamed, unnamed, unnamed, system, controlRAM, hostAddress, unnamed, disk0Path, disk1Path, featured, printsOnDover, noCommands, tridents);
}

static std::string startAlto(const std::string& promFolder, const std::string& system, const std::string& controlRAM, int hostAddress, const std::string& disk0Path, const std::string& disk1Path,
                             const val& tridents, bool printsOnDover) {
  forgetAlto();
  try {
    interim = new Interim_Emscripten(CANVAS_ID, { CANVAS_ID }, promFolder, Room(runOf(system, controlRAM, hostAddress, disk0Path, disk1Path, emscripten::vecFromJSArray<std::string>(tridents), printsOnDover)));
  }
  catch (const std::exception& failure) {
    forgetAlto();
    return failure.what();
  }
  interim->start();
  return "";
}

static val systemPROMs(const std::string& name) {
  const AltoSystem& system = SystemName::named(name);
  val               names  = val::array();
  for (int prom = 0; prom < system.proms(); prom++) {
    names.call<void>("push", system.prom(prom));
  }
  val proms = val::object();
  proms.set("folder", system.promFolder());
  proms.set("names", names);
  proms.set("dispatch", system.dispatchPROMChip().prom());
  return proms;
}

static double altoCycles() {
  return interim == NULL ? 0 : (double) interim->cycles(RUN_ALTO);
}

static void typeOnAlto(const std::string& text) {
  if (interim != NULL) {
    interim->paste(text);
  }
}

static val packImage(int unit) {
  const DiskPackFile* pack = interim == NULL ? NULL : interim->pack(RUN_ALTO, unit == 0 ? DiskUnit::DP0 : DiskUnit::DP1);
  if (pack == NULL) {
    return val::null();
  }
  const std::vector<unsigned char>& image = pack->bytes();
  return val(emscripten::typed_memory_view(image.size(), image.data())).call<val>("slice");
}

static val printedPagesPDF() {
  if (interim == NULL) {
    return val::null();
  }
  const std::vector<unsigned char> pdf = interim->printedPagesPDF(RUN_ALTO);
  return val(emscripten::typed_memory_view(pdf.size(), pdf.data())).call<val>("slice");
}

EMSCRIPTEN_BINDINGS(InterimAppEmscripten) {
  emscripten::function("startAlto", &startAlto);
  emscripten::function("systemPROMs", &systemPROMs);
  emscripten::function("altoCycles", &altoCycles);
  emscripten::function("packImage", &packImage);
  emscripten::function("typeOnAlto", &typeOnAlto);
  emscripten::function("printedPagesPDF", &printedPagesPDF);
  emscripten::function("readRun", &RunObject_Emscripten::read);
  emscripten::function("showMarkedText", &MarkedTextElement_Emscripten::show);
  emscripten::class_<LauncherRuns_Emscripten>("LauncherRuns")
    .constructor<const val&, const val&>()
    .function("runs", &LauncherRuns_Emscripten::runs)
    .function("shown", &LauncherRuns_Emscripten::shown)
    .function("canToggle", &LauncherRuns_Emscripten::canToggle)
    .function("toggleTitle", &LauncherRuns_Emscripten::toggleTitle)
    .function("toggle", &LauncherRuns_Emscripten::toggle)
    .function("problems", &LauncherRuns_Emscripten::problems);
}

static void logBanner(const std::string& banner) {
  val::global("console").call<void>("log", MonospaceConsoleText::format(banner), MonospaceConsoleText::STYLE);
}

int main() {
  logBanner(AltoBanner::text());
  return 0;
}
