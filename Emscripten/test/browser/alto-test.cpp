#include "Interim_Emscripten.hpp"
#include "ControlRAMSize.hpp"
#include "SystemName.hpp"
#include "TestReport.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>
#include <emscripten/val.h>

#include <string>

using emscripten::val;


static const char* const CANVAS_ID         = "altoScreen";
static const char* const MICROCODE_PROMS[] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const CONSTANT_PROMS[]  = { "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM     = "ACSOURCE.NEW";
static const int         MICROCODE_WORDS   = 1024;
static const int         CONSTANT_WORDS    = 256;
static const int         DISPATCH_WORDS    = 256;
static const int         WAIT_MILLIS       = 300;

static PROMImagesFake erasedPROMs;
static int            framesRequestedBefore = 0;

EM_JS(void, countFramesRequested, (), {
  window.interimFramesRequested = 0;
  const requestAnimationFrame = window.requestAnimationFrame;
  window.requestAnimationFrame = function(...parameters) {
    window.interimFramesRequested++;
    return requestAnimationFrame.apply(window, parameters);
  };
});

static int framesRequested() {
  return val::global("interimFramesRequested").as<int>();
}

static void createCanvas() {
  val document = val::global("document");
  val canvas   = document.call<val>("createElement", std::string("canvas"));
  canvas.set("id", std::string(CANVAS_ID));
  document["body"].call<void>("appendChild", canvas);
}

static void erasePROMs() {
  for (const char* prom : MICROCODE_PROMS) {
    erasedPROMs.erase(prom, MICROCODE_WORDS);
  }
  for (const char* prom : CONSTANT_PROMS) {
    erasedPROMs.erase(prom, CONSTANT_WORDS);
  }
  erasedPROMs.erase(DISPATCH_PROM, DISPATCH_WORDS);
}

static void checkNoMoreFramesRequested(void*) {
  const int requested = framesRequested() - framesRequestedBefore;
  TestReport::check("Interim_Emscripten stops its main loop when it is deleted: no frame requested once it is gone, so a new Alto can run alone", requested == 0, std::to_string(requested));
  TestReport::done();
}

static void countFramesAfterTheDeletion(void*) {
  framesRequestedBefore = framesRequested();
  emscripten_async_call(checkNoMoreFramesRequested, NULL, WAIT_MILLIS);
}

int main() {
  countFramesRequested();
  createCanvas();
  erasePROMs();
  Interim_Emscripten* alto = new Interim_Emscripten(CANVAS_ID, &erasedPROMs, &SystemName::named("Alto II XM"), &ControlRAMSize::named("1K"), AltoHardware::DEFAULT_HOST_ADDRESS);
  alto->start();
  delete alto;
  emscripten_async_call(countFramesAfterTheDeletion, NULL, WAIT_MILLIS);
  return 0;
}
