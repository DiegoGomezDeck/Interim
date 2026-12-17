#include "AltoAlan_Emscripten.hpp"
#include "banner/AltoBanner.hpp"
#include "platform/DiskPackFile.hpp"
#include "platform/PROMImageFiles.hpp"

#include <emscripten/bind.h>

#include <cstdio>
#include <exception>
#include <string>


static const char* const CANVAS_ID = "altoScreen";
static const int         DRIVE_0   = 0;

static PROMImageFiles*      proms = NULL;
static DiskPackFile*        pack  = NULL;
static AltoAlan_Emscripten* alto  = NULL;

static void forgetAlto() {
  delete alto;
  delete pack;
  delete proms;
  alto  = NULL;
  pack  = NULL;
  proms = NULL;
}

static void createAlto(const std::string& promFolder, const std::string& diskPath) {
  proms = new PROMImageFiles(promFolder);
  alto  = new AltoAlan_Emscripten(CANVAS_ID, proms);
  if (!diskPath.empty()) {
    pack = new DiskPackFile(diskPath);
    alto->loadPack(DRIVE_0, pack);
  }
}

static std::string startAlto(const std::string& promFolder, const std::string& diskPath) {
  if (alto != NULL) {
    return "the Alto is already running";
  }
  try {
    createAlto(promFolder, diskPath);
  }
  catch (const std::exception& failure) {
    forgetAlto();
    return failure.what();
  }
  alto->start();
  return "";
}

static double altoCycles() {
  return alto == NULL ? 0 : (double) alto->cycles();
}

EMSCRIPTEN_BINDINGS(AltoAlanAppEmscripten) {
  emscripten::function("startAlto", &startAlto);
  emscripten::function("altoCycles", &altoCycles);
}

int main() {
  printf("%s\n", AltoBanner::text().c_str());
  return 0;
}
