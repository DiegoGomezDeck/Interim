#include "Background.hpp"
#include "BrowserClock_Emscripten.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "LaneWorker_Emscripten.hpp"
#include "RoomLane.hpp"
#include "Run.hpp"
#include "RunCommand.hpp"
#include "TestReport.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>
#include <emscripten/val.h>

#include <sys/stat.h>

#include <fstream>
#include <string>
#include <vector>

using emscripten::val;


static const char* const ERASED_PROMS      = "/erased-proms";
static const char* const REFUSING_PROMS    = "/refusing-proms";
static const char* const MICROCODE_PROMS[] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const CONSTANT_PROMS[]  = { "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM     = "ACSOURCE.OLD";
static const int         MICROCODE_WORDS   = 1024;
static const int         CONSTANT_WORDS    = 256;
static const int         DISPATCH_WORDS    = 256;
static const int         WAIT_MILLIS       = 300;
static const int         THIRD             = 2;
static const bool        NOT_APPLE         = false;
static const bool        OFF_THE_CABLE     = false;
static const char* const REFUSAL           = "task 0 (emulator) mpc 0: F2 17 not emulated yet";
static const mode_t      FOLDER_MODE       = 0755;

static PROMImagesFake             erasedPROMs;
static PROMImagesFake             refusingPROMs = AltoIIPROMImagesFake::refusing();
static RefusingFunctionsFake      refusing;
static LaneWorker_Emscripten*     lane                  = NULL;
static BrowserClock_Emscripten    browserClock;
static InterimMachine_Emscripten* haltingAlto           = NULL;
static int                        framesRequestedBefore = 0;

EM_JS(void, countFramesRequested, (), {
  window.interimFramesRequested = 0;
  const requestAnimationFrame = window.requestAnimationFrame;
  window.requestAnimationFrame = function(...parameters) {
    window.interimFramesRequested++;
    return requestAnimationFrame.apply(window, parameters);
  };
});

EM_JS(void, postNothing, (), {
  Module.takeAltoFrameBuffer = function() { return null; };
  Module.onAltoCycles        = function() {};
  Module.onAltoNoises        = function() {};
});

EM_JS(void, recordHalts, (), {
  window.interimHalts = [];
  Module.onAltoHalted = function(machine, reason, cycles) {
    window.interimHalts.push({ machine: machine, reason: reason, cycles: cycles });
  };
});

static int framesRequested() {
  return val::global("interimFramesRequested").as<int>();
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

static Run altoIIWithNoPacks() {
  const std::string              none;
  const std::vector<RunCommand>  noCommands;
  const std::vector<std::string> noTopics;
  const std::vector<std::string> noTridents;
  const bool                     featured       = false;
  const bool                     printsOnDover  = false;
  const bool                     playsAudioDAC  = false;
  return Run(none, none, none, none, none, "Alto II XM", "1K", AltoHardware::DEFAULT_HOST_ADDRESS, none, none, none, featured, printsOnDover, none, playsAudioDAC, noTopics, noCommands, noTridents, Background::none(), Run::AUTO_AND_BUTTON, "");
}

static std::string halts() {
  return val::global("JSON").call<std::string>("stringify", val::global("interimHalts"));
}

static void checkTheHaltToldOnce(void*) {
  haltingAlto->runSession()->session()->step();
  haltingAlto->runSession()->session()->step();
  const val  told    = val::global("interimHalts");
  const bool onceWhy = told["length"].as<int>() == 1 && told[0]["machine"].isNumber() && told[0]["machine"].as<int>() == THIRD && told[0]["reason"].as<std::string>() == REFUSAL && told[0]["cycles"].as<double>() == 0;
  TestReport::check("InterimMachine_Emscripten tells the page once, with Module.onAltoHalted, that the Alto halted, which Alto of the room, the third, why and at which cycle: PROMs whose every microinstruction is the emulator's F2 17B, refused by a RefusingFunctionsFake connected as the emulator's task-specific functions, halt it at cycle 0 with that refusal", onceWhy, halts());
  TestReport::check("InterimMachine_Emscripten says it is halted, so its lane steps it no more", haltingAlto->runSession()->session()->isHalted(), haltingAlto->runSession()->session()->isHalted() ? "halted" : "running");
  delete haltingAlto;
  TestReport::done();
}

static void runAnAltoThatHalts() {
  recordHalts();
  haltingAlto = new InterimMachine_Emscripten(THIRD, REFUSING_PROMS, altoIIWithNoPacks(), &browserClock);
  haltingAlto->runSession()->session()->machine()->connect(Task::EMULATOR, &refusing);
  haltingAlto->runSession()->session()->step();
  emscripten_async_call(checkTheHaltToldOnce, NULL, WAIT_MILLIS);
}

static void checkNoMoreFramesRequested(void*) {
  const int requested = framesRequested() - framesRequestedBefore;
  TestReport::check("LaneWorker_Emscripten stops its main loop when it is deleted: no frame requested once it is gone, so a new lane can run alone", requested == 0, std::to_string(requested));
  runAnAltoThatHalts();
}

static void countFramesAfterTheDeletion(void*) {
  framesRequestedBefore = framesRequested();
  emscripten_async_call(checkNoMoreFramesRequested, NULL, WAIT_MILLIS);
}

static void deleteTheLane(void*) {
  const int requested = framesRequested();
  TestReport::check("LaneWorker_Emscripten runs its lane from the browser's main loop: a frame requested after each frame", requested > 1, std::to_string(requested));
  delete lane;
  emscripten_async_call(countFramesAfterTheDeletion, NULL, WAIT_MILLIS);
}

int main() {
  countFramesRequested();
  postNothing();
  erasePROMs();
  writePROMs(ERASED_PROMS, &erasedPROMs);
  writePROMs(REFUSING_PROMS, &refusingPROMs);
  lane = new LaneWorker_Emscripten(ERASED_PROMS, { altoIIWithNoPacks() }, RoomLane(0, OFF_THE_CABLE), NOT_APPLE);
  lane->start();
  emscripten_async_call(deleteTheLane, NULL, WAIT_MILLIS);
  return 0;
}
