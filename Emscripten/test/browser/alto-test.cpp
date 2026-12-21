#include "Interim_Emscripten.hpp"
#include "TestReport.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "microcode/Task.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>
#include <emscripten/val.h>

#include <string>

using emscripten::val;


static const char* const CANVAS_ID         = "altoScreen";
static const char* const MICROCODE_PROMS[] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const CONSTANT_PROMS[]  = { "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM     = "ACSOURCE.OLD";
static const int         MICROCODE_WORDS   = 1024;
static const int         CONSTANT_WORDS    = 256;
static const int         DISPATCH_WORDS    = 256;
static const int         WAIT_MILLIS       = 300;
static const char* const REFUSAL           = "task 0 (emulator) mpc 0: F2 17 not emulated yet";

static PROMImagesFake        erasedPROMs;
static PROMImagesFake        refusingPROMs         = AltoIIPROMImagesFake::refusing();
static RefusingFunctionsFake refusing;
static int                   framesRequestedBefore = 0;
static Interim_Emscripten*   haltingAlto           = NULL;

EM_JS(void, countFramesRequested, (), {
  window.interimFramesRequested = 0;
  const requestAnimationFrame = window.requestAnimationFrame;
  window.requestAnimationFrame = function(...parameters) {
    window.interimFramesRequested++;
    return requestAnimationFrame.apply(window, parameters);
  };
});

EM_JS(void, recordHalts, (), {
  window.interimHalts = [];
  Module.onAltoHalted = function(reason, cycles) {
    window.interimHalts.push({ reason: reason, cycles: cycles });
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

static std::string halts() {
  return val::global("JSON").call<std::string>("stringify", val::global("interimHalts"));
}

static void checkNoFrameRequestedAfterTheHalt(void*) {
  const int requested = framesRequested() - framesRequestedBefore;
  TestReport::check("Interim_Emscripten stops its main loop when the Alto halts: no frame requested after it", requested == 0, std::to_string(requested));
  delete haltingAlto;
  TestReport::done();
}

static void checkTheHaltToldOnce(void*) {
  const val  told    = val::global("interimHalts");
  const bool onceWhy = told["length"].as<int>() == 1 && told[0]["reason"].as<std::string>() == REFUSAL && told[0]["cycles"].as<double>() == 0;
  TestReport::check("Interim_Emscripten tells the page once, with Module.onAltoHalted, that the Alto halted, why and at which cycle: PROMs whose every microinstruction is the emulator's F2 17B, refused by a RefusingFunctionsFake connected as the emulator's task-specific functions, halt it at cycle 0 with that refusal", onceWhy, halts());
  framesRequestedBefore = framesRequested();
  emscripten_async_call(checkNoFrameRequestedAfterTheHalt, NULL, WAIT_MILLIS);
}

static void runAnAltoThatHalts() {
  recordHalts();
  haltingAlto = new Interim_Emscripten(CANVAS_ID, &refusingPROMs, &SystemName::named("Alto II XM"), &ControlRAMSize::named("1K"), AltoHardware::DEFAULT_HOST_ADDRESS);
  haltingAlto->machine()->connect(Task::EMULATOR, &refusing);
  haltingAlto->start();
  emscripten_async_call(checkTheHaltToldOnce, NULL, WAIT_MILLIS);
}

static void checkNoMoreFramesRequested(void*) {
  const int requested = framesRequested() - framesRequestedBefore;
  TestReport::check("Interim_Emscripten stops its main loop when it is deleted: no frame requested once it is gone, so a new Alto can run alone", requested == 0, std::to_string(requested));
  runAnAltoThatHalts();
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
