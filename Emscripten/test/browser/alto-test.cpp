#include "FetchedRunFolder.hpp"
#include "Interim_Emscripten.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "BackgroundColor.hpp"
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


static const char* const CANVAS_ID         = "altoScreen";
static const char* const ERASED_PROMS      = "/erased-proms";
static const char* const REFUSING_PROMS    = "/refusing-proms";
static const char* const MICROCODE_PROMS[] = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const CONSTANT_PROMS[]  = { "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM     = "ACSOURCE.OLD";
static const int         MICROCODE_WORDS   = 1024;
static const int         CONSTANT_WORDS    = 256;
static const int         DISPATCH_WORDS    = 256;
static const int         WAIT_MILLIS       = 300;
static const char* const REFUSAL           = "task 0 (emulator) mpc 0: F2 17 not emulated yet";
static const mode_t      FOLDER_MODE       = 0755;

static PROMImagesFake        erasedPROMs;
static PROMImagesFake        refusingPROMs         = AltoIIPROMImagesFake::refusing();
static RefusingFunctionsFake refusing;
static int                   framesRequestedBefore = 0;
static Interim_Emscripten*   haltingAlto           = NULL;
static Interim_Emscripten*   haltingRoom           = NULL;
static long long             goingOnCycles         = 0;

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
  Module.onAltoHalted = function(machine, reason, cycles) {
    window.interimHalts.push({ machine: machine, reason: reason, cycles: cycles });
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
  const std::vector<std::string> noTridents;
  const bool                     featured      = false;
  const bool                     printsOnDover = false;
  return Run(none, none, none, none, none, "Alto II XM", "1K", AltoHardware::DEFAULT_HOST_ADDRESS, none, none, none, featured, printsOnDover, noCommands, noTridents, BackgroundColor::BLACK);
}

static std::string halts() {
  return val::global("JSON").call<std::string>("stringify", val::global("interimHalts"));
}

static Room twoAltoIIsWithNoPacks() {
  FetchedRunFolder runs;
  runs.add("blank.json", "{\"name\": \"Blank\", \"drive0\": null}");
  const RunCatalogue catalogue(&runs);
  return Room::of(RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"blank\", \"label\": \"Halting\"}, {\"run\": \"blank\", \"label\": \"Going on\"}]}"), &catalogue);
}

static void checkTheOtherAltoGoesOn(void*) {
  const int  requested = framesRequested() - framesRequestedBefore;
  const bool goesOn    = requested > 0 && haltingRoom->cycles(1) > goingOnCycles;
  TestReport::check("Interim_Emscripten keeps running the other Altos of a room when one halts: its main loop goes on and the second Alto's cycles grow", goesOn,
                    std::to_string(requested) + " frames, " + std::to_string(goingOnCycles) + " then " + std::to_string(haltingRoom->cycles(1)) + " cycles");
  const long long halted = haltingRoom->cycles(0);
  TestReport::check("Interim_Emscripten runs no more the Alto of a room that halted: its cycles stay at the halt's", halted == 0, std::to_string(halted));
  delete haltingRoom;
  TestReport::done();
}

static void checkTheRoomsHaltTold(void*) {
  const bool once = val::global("interimHalts")["length"].as<int>() == 1 && val::global("interimHalts")[0]["machine"].as<int>() == 0;
  TestReport::check("Interim_Emscripten tells the page once that the first Alto of a room of two halted, and no more", once, halts());
  framesRequestedBefore = framesRequested();
  goingOnCycles         = haltingRoom->cycles(1);
  emscripten_async_call(checkTheOtherAltoGoesOn, NULL, WAIT_MILLIS);
}

static void runARoomWhoseFirstAltoHalts() {
  recordHalts();
  haltingRoom = new Interim_Emscripten(CANVAS_ID, { CANVAS_ID, CANVAS_ID }, REFUSING_PROMS, twoAltoIIsWithNoPacks());
  haltingRoom->machine(0)->connect(Task::EMULATOR, &refusing);
  haltingRoom->start();
  emscripten_async_call(checkTheRoomsHaltTold, NULL, WAIT_MILLIS);
}

static void checkNoFrameRequestedAfterTheHalt(void*) {
  const int requested = framesRequested() - framesRequestedBefore;
  TestReport::check("Interim_Emscripten stops its main loop when the Alto halts: no frame requested after it", requested == 0, std::to_string(requested));
  delete haltingAlto;
  runARoomWhoseFirstAltoHalts();
}

static void checkTheHaltToldOnce(void*) {
  const val  told    = val::global("interimHalts");
  const bool onceWhy = told["length"].as<int>() == 1 && told[0]["machine"].isNumber() && told[0]["machine"].as<int>() == 0 && told[0]["reason"].as<std::string>() == REFUSAL && told[0]["cycles"].as<double>() == 0;
  TestReport::check("Interim_Emscripten tells the page once, with Module.onAltoHalted, that the Alto halted, which Alto of the room, the first, why and at which cycle: PROMs whose every microinstruction is the emulator's F2 17B, refused by a RefusingFunctionsFake connected as the emulator's task-specific functions, halt it at cycle 0 with that refusal", onceWhy, halts());
  framesRequestedBefore = framesRequested();
  emscripten_async_call(checkNoFrameRequestedAfterTheHalt, NULL, WAIT_MILLIS);
}

static void runAnAltoThatHalts() {
  recordHalts();
  haltingAlto = new Interim_Emscripten(CANVAS_ID, { CANVAS_ID }, REFUSING_PROMS, Room(altoIIWithNoPacks()));
  haltingAlto->machine(0)->connect(Task::EMULATOR, &refusing);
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
  writePROMs(ERASED_PROMS, &erasedPROMs);
  writePROMs(REFUSING_PROMS, &refusingPROMs);
  Interim_Emscripten* alto = new Interim_Emscripten(CANVAS_ID, { CANVAS_ID }, ERASED_PROMS, Room(altoIIWithNoPacks()));
  alto->start();
  delete alto;
  emscripten_async_call(countFramesAfterTheDeletion, NULL, WAIT_MILLIS);
  return 0;
}
