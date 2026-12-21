#include "FetchedRunFolder.hpp"
#include "Interim_Emscripten.hpp"
#include "JSONFileName.hpp"
#include "LauncherRooms_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "MarkedTextElement_Emscripten.hpp"
#include "MonospaceConsoleText.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomPlan.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunCommand.hpp"
#include "RunObject_Emscripten.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/RoomView.hpp"
#include "session/SystemName.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <exception>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using emscripten::val;


static const char* const CANVAS_ID    = "altoScreen";
static const int         RUN_ALTO     = 0;
static const char* const ROOM_SCREENS = "roomScreens";
static const double      ROOM_GAP     = 8;
static const int         NOT_FOCUSED  = -1;
static const PageSize    ALTO_SCREEN(606, 808);

static Interim_Emscripten*       interim = NULL;
static std::unique_ptr<RoomView> roomView;

static void forgetAlto() {
  roomView = nullptr;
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

static val roomPlan(const std::string& file, const std::string& text) {
  val plan = val::object();
  try {
    const RoomPlan room   = RoomJSON::read(file, text);
    val            runs   = val::array();
    val            labels = val::array();
    for (int machine = 0; machine < room.size(); machine++) {
      runs.call<void>("push", JSONFileName::fileOf(room.machine(machine).run()));
      labels.call<void>("push", room.machine(machine).label());
    }
    plan.set("name", room.name());
    plan.set("description", room.description());
    plan.set("runs", runs);
    plan.set("labels", labels);
  }
  catch (const std::exception& refused) {
    plan.set("problem", std::string(refused.what()));
  }
  return plan;
}

static Room roomOf(const std::string& roomFile, const std::string& roomText, const std::vector<std::string>& runFiles, const std::vector<std::string>& runTexts) {
  FetchedRunFolder runs;
  for (size_t run = 0; run < runFiles.size(); run++) {
    runs.add(runFiles[run], runTexts.at(run));
  }
  const RunCatalogue catalogue(&runs);
  return Room::of(RoomJSON::read(roomFile, roomText), &catalogue);
}

static std::vector<std::string> roomCanvases(int machines) {
  std::vector<std::string> canvases;
  for (int machine = 0; machine < machines; machine++) {
    canvases.push_back(std::string(CANVAS_ID) + std::to_string(machine));
  }
  return canvases;
}

static std::string startRoom(const std::string& promFolder, const std::string& roomFile, const std::string& roomText, const val& runFiles, const val& runTexts, double width, double height) {
  forgetAlto();
  try {
    const Room room = roomOf(roomFile, roomText, emscripten::vecFromJSArray<std::string>(runFiles), emscripten::vecFromJSArray<std::string>(runTexts));
    interim  = new Interim_Emscripten(ROOM_SCREENS, roomCanvases(room.size()), promFolder, room);
    roomView = std::make_unique<RoomView>(interim->focus(), room.size(), PageRect(0, 0, width, height), ALTO_SCREEN, ROOM_GAP);
  }
  catch (const std::exception& failure) {
    forgetAlto();
    return failure.what();
  }
  interim->start();
  return "";
}

static val roomFrames() {
  val frames = val::array();
  for (int machine = 0; roomView != nullptr && machine < interim->size(); machine++) {
    const PageRect frame = roomView->frameOf(machine);
    val            shown = val::object();
    shown.set("x", frame.minX());
    shown.set("y", frame.minY());
    shown.set("width", frame.width());
    shown.set("height", frame.height());
    frames.call<void>("push", shown);
  }
  return frames;
}

static void resizeRoom(double width, double height) {
  if (roomView != nullptr) {
    roomView->resize(PageRect(0, 0, width, height));
  }
}

static bool tapRoom(double x, double y) {
  return roomView != nullptr && roomView->tap(PagePoint(x, y));
}

static void showRoomOverview() {
  if (roomView != nullptr) {
    roomView->showOverview();
  }
}

static int roomFocused() {
  const std::optional<int> focused = roomView == nullptr ? std::nullopt : roomView->focused();
  return focused.value_or(NOT_FOCUSED);
}

static double roomCycles(int machine) {
  return roomView == nullptr ? 0 : (double) interim->cycles(machine);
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
  emscripten::function("readRoom", &roomPlan);
  emscripten::function("startRoom", &startRoom);
  emscripten::function("roomFrames", &roomFrames);
  emscripten::function("resizeRoom", &resizeRoom);
  emscripten::function("tapRoom", &tapRoom);
  emscripten::function("showRoomOverview", &showRoomOverview);
  emscripten::function("roomFocused", &roomFocused);
  emscripten::function("roomCycles", &roomCycles);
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
  emscripten::class_<LauncherRooms_Emscripten>("LauncherRooms")
    .constructor<const val&, const val&, const val&, const val&>()
    .function("rooms", &LauncherRooms_Emscripten::rooms)
    .function("problems", &LauncherRooms_Emscripten::problems);
}

static void logBanner(const std::string& banner) {
  val::global("console").call<void>("log", MonospaceConsoleText::format(banner), MonospaceConsoleText::STYLE);
}

int main() {
  logBanner(AltoBanner::text());
  return 0;
}
