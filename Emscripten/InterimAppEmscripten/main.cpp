#include "Interim_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "MarkedTextElement_Emscripten.hpp"
#include "MonospaceConsoleText.hpp"
#include "RunObject_Emscripten.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFiles.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <exception>
#include <string>
#include <vector>

using emscripten::val;


static const char* const CANVAS_ID = "altoScreen";

static PROMImageFiles*     proms        = NULL;
static DiskPackFile*       pack0        = NULL;
static DiskPackFile*       pack1        = NULL;
static TridentPackFiles*   tridentPacks = NULL;
static Interim_Emscripten* alto         = NULL;

static void forgetAlto() {
  delete alto;
  delete pack0;
  delete pack1;
  delete tridentPacks;
  delete proms;
  alto         = NULL;
  pack0        = NULL;
  pack1        = NULL;
  tridentPacks = NULL;
  proms        = NULL;
}

static DiskPackFile* loadPack(DiskUnit unit, const std::string& diskPath) {
  if (diskPath.empty()) {
    return NULL;
  }
  DiskPackFile* pack = new DiskPackFile(diskPath);
  alto->loadPack(unit, pack);
  return pack;
}

static void connectTrident(const std::vector<std::string>& tridents) {
  tridentPacks = new TridentPackFiles(tridents);
  if (tridents.empty()) {
    return;
  }
  alto->connectTrident();
  for (int drive = 0; drive < tridentPacks->drives(); drive++) {
    if (tridentPacks->pack(drive) != NULL) {
      alto->loadTridentPack(drive, tridentPacks->pack(drive));
    }
  }
}

static void createAlto(const std::string& promFolder, const std::string& system, const std::string& controlRAM, int hostAddress, const std::string& disk0Path, const std::string& disk1Path,
                       const std::vector<std::string>& tridents) {
  proms = new PROMImageFiles(promFolder);
  alto  = new Interim_Emscripten(CANVAS_ID, proms, &SystemName::named(system), &ControlRAMSize::named(controlRAM), hostAddress);
  pack0 = loadPack(DiskUnit::DP0, disk0Path);
  pack1 = loadPack(DiskUnit::DP1, disk1Path);
  connectTrident(tridents);
}

static std::string startAlto(const std::string& promFolder, const std::string& system, const std::string& controlRAM, int hostAddress, const std::string& disk0Path, const std::string& disk1Path,
                             const val& tridents) {
  forgetAlto();
  try {
    createAlto(promFolder, system, controlRAM, hostAddress, disk0Path, disk1Path, emscripten::vecFromJSArray<std::string>(tridents));
  }
  catch (const std::exception& failure) {
    forgetAlto();
    return failure.what();
  }
  alto->start();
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
  return alto == NULL ? 0 : (double) alto->cycles();
}

static void typeOnAlto(const std::string& text) {
  if (alto != NULL) {
    alto->paste(text);
  }
}

static val packImage(int unit) {
  const DiskPackFile* pack = unit == 0 ? pack0 : pack1;
  if (pack == NULL) {
    return val::null();
  }
  const std::vector<unsigned char>& image = pack->bytes();
  return val(emscripten::typed_memory_view(image.size(), image.data())).call<val>("slice");
}

EMSCRIPTEN_BINDINGS(InterimAppEmscripten) {
  emscripten::function("startAlto", &startAlto);
  emscripten::function("systemPROMs", &systemPROMs);
  emscripten::function("altoCycles", &altoCycles);
  emscripten::function("packImage", &packImage);
  emscripten::function("typeOnAlto", &typeOnAlto);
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
