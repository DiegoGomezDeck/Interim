#include "AltoAlan_Emscripten.hpp"
#include "ControlRAMSize.hpp"
#include "MonospaceConsoleText.hpp"
#include "SystemName.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <exception>
#include <string>
#include <vector>

using emscripten::val;


static const char* const CANVAS_ID = "altoScreen";
static const char* const BANNER_ID = "altoBanner";

static PROMImageFiles*      proms = NULL;
static DiskPackFile*        pack0 = NULL;
static DiskPackFile*        pack1 = NULL;
static AltoAlan_Emscripten* alto  = NULL;

static void forgetAlto() {
  delete alto;
  delete pack0;
  delete pack1;
  delete proms;
  alto  = NULL;
  pack0 = NULL;
  pack1 = NULL;
  proms = NULL;
}

static DiskPackFile* loadPack(DiskUnit unit, const std::string& diskPath) {
  if (diskPath.empty()) {
    return NULL;
  }
  DiskPackFile* pack = new DiskPackFile(diskPath);
  alto->loadPack(unit, pack);
  return pack;
}

static void createAlto(const std::string& promFolder, const std::string& system, const std::string& controlRAM, const std::string& disk0Path, const std::string& disk1Path) {
  proms = new PROMImageFiles(promFolder);
  alto  = new AltoAlan_Emscripten(CANVAS_ID, proms, &SystemName::named(system), &ControlRAMSize::named(controlRAM));
  pack0 = loadPack(DiskUnit::DP0, disk0Path);
  pack1 = loadPack(DiskUnit::DP1, disk1Path);
}

static std::string startAlto(const std::string& promFolder, const std::string& system, const std::string& controlRAM, const std::string& disk0Path, const std::string& disk1Path) {
  forgetAlto();
  try {
    createAlto(promFolder, system, controlRAM, disk0Path, disk1Path);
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
  for (const std::string& prom : system.promNames()) {
    names.call<void>("push", prom);
  }
  val proms = val::object();
  proms.set("folder", system.promFolder());
  proms.set("names", names);
  return proms;
}

static double altoCycles() {
  return alto == NULL ? 0 : (double) alto->cycles();
}

static val packImage(int unit) {
  const DiskPackFile* pack = unit == 0 ? pack0 : pack1;
  if (pack == NULL) {
    return val::null();
  }
  const std::vector<unsigned char>& image = pack->bytes();
  return val(emscripten::typed_memory_view(image.size(), image.data())).call<val>("slice");
}

EMSCRIPTEN_BINDINGS(AltoAlanAppEmscripten) {
  emscripten::function("startAlto", &startAlto);
  emscripten::function("systemPROMs", &systemPROMs);
  emscripten::function("altoCycles", &altoCycles);
  emscripten::function("packImage", &packImage);
}

static void showBanner(const std::string& banner) {
  val::global("console").call<void>("log", MonospaceConsoleText::format(banner), MonospaceConsoleText::STYLE);
  val element = val::global("document").call<val>("getElementById", std::string(BANNER_ID));
  if (!element.isNull()) {
    element.set("textContent", banner);
  }
}

int main() {
  showBanner(AltoBanner::text());
  return 0;
}
