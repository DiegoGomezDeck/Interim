#include "BackgroundObject_Emscripten.hpp"
#include "Credits_Emscripten.hpp"
#include "FetchedRunFolder.hpp"
#include "Interim_Emscripten.hpp"
#include "JSONFileName.hpp"
#include "KeyboardEventCodes.hpp"
#include "LaneWorker_Emscripten.hpp"
#include "LauncherRooms_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "MarkedTextElement_Emscripten.hpp"
#include "MonospaceConsoleText.hpp"
#include "PasteShortcut.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RoomPage_Emscripten.hpp"
#include "RoomPlan.hpp"
#include "RunCatalogue.hpp"
#include "RunJSON.hpp"
#include "RunObject_Emscripten.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "input/MouseEventButtons.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "screen/AntialiasedScaling.hpp"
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
static const double      ROOM_GAP     = 8;
static const double      ROOM_CAPTION = 20;
static const int         NOT_FOCUSED  = -1;
static const PageSize    ALTO_SCREEN(606, 808);

static Interim_Emscripten*                    interim = NULL;
static std::unique_ptr<RoomPage_Emscripten>   roomPage;
static std::unique_ptr<LaneWorker_Emscripten> laneWorker;

static void forgetAlto() {
  delete interim;
  interim = NULL;
}

static bool isApplePlatform() {
  return PasteShortcut::isApplePlatform(val::global("navigator")["platform"].as<std::string>());
}

static std::string startAlto(const std::string& promFolder, const std::string& runFile, const std::string& runText, const std::string& pack0, const std::string& pack1) {
  forgetAlto();
  try {
    interim = new Interim_Emscripten(CANVAS_ID, { CANVAS_ID }, promFolder, Room(RunJSON::read(runFile, runText).withPacks(pack0, pack1)));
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
    plan.set("help", room.help());
    plan.set("runs", runs);
    plan.set("labels", labels);
    BackgroundObject_Emscripten::addTo(&plan, room.background());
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

static std::string startRoom(const std::string& roomFile, const std::string& roomText, const val& runFiles, const val& runTexts, double width, double height) {
  roomPage = nullptr;
  try {
    const Room room = roomOf(roomFile, roomText, emscripten::vecFromJSArray<std::string>(runFiles), emscripten::vecFromJSArray<std::string>(runTexts));
    roomPage = std::make_unique<RoomPage_Emscripten>(room, PageRect(0, 0, width, height), ALTO_SCREEN, ROOM_GAP, ROOM_CAPTION);
  }
  catch (const std::exception& failure) {
    roomPage = nullptr;
    return failure.what();
  }
  return "";
}

static val roomLanes() {
  return roomPage == nullptr ? val::array() : roomPage->lanes();
}

static val rectObject(const PageRect& rect) {
  val shown = val::object();
  shown.set("x", rect.minX());
  shown.set("y", rect.minY());
  shown.set("width", rect.width());
  shown.set("height", rect.height());
  return shown;
}

static val roomFrames() {
  val frames = val::array();
  for (int machine = 0; roomPage != nullptr && machine < roomPage->size(); machine++) {
    frames.call<void>("push", rectObject(roomPage->view()->frameOf(machine)));
  }
  return frames;
}

static val roomCaptions() {
  val captions = val::array();
  for (int machine = 0; roomPage != nullptr && machine < roomPage->size(); machine++) {
    captions.call<void>("push", rectObject(roomPage->view()->captionOf(machine)));
  }
  return captions;
}

static val roomRuns() {
  return roomPage == nullptr ? val::array() : roomPage->runs();
}

static val roomScreens(double devicePixelRatio) {
  const AntialiasedScaling scaling;
  val                      screens = val::array();
  for (int machine = 0; roomPage != nullptr && machine < roomPage->size(); machine++) {
    screens.call<void>("push", rectObject(scaling.screenInView(roomPage->view()->frameOf(machine), ALTO_SCREEN, devicePixelRatio)));
  }
  return screens;
}

static void resizeRoom(double width, double height) {
  if (roomPage != nullptr) {
    roomPage->view()->resize(PageRect(0, 0, width, height));
  }
}

static bool tapRoom(double x, double y) {
  return roomPage != nullptr && roomPage->view()->tap(PagePoint(x, y));
}

static void showRoomOverview() {
  if (roomPage != nullptr) {
    roomPage->view()->showOverview();
  }
}

static int roomFocused() {
  const std::optional<int> focused = roomPage == nullptr ? std::nullopt : roomPage->view()->focused();
  return focused.value_or(NOT_FOCUSED);
}

static void playRoomSound(const val& cycles, const val& samples) {
  if (roomPage != nullptr) {
    roomPage->play(cycles, samples);
  }
}

static bool takesKey(const std::string& code) {
  const KeyboardEventCodes codes;
  return codes.isAltoKey(code) || codes.isKeysetKey(code);
}

static bool isPasteShortcut(const std::string& key, bool ctrlKey, bool metaKey) {
  return PasteShortcut(isApplePlatform()).isPaste(key, ctrlKey, metaKey);
}

static bool takesMouseButton(int button) {
  return MouseEventButtons::isMouseButton(button);
}

static std::string startLane(const std::string& promFolder, const std::string& roomFile, const std::string& roomText, const val& runFiles, const val& runTexts, int lane, int focused) {
  laneWorker = nullptr;
  try {
    const Room room = roomOf(roomFile, roomText, emscripten::vecFromJSArray<std::string>(runFiles), emscripten::vecFromJSArray<std::string>(runTexts));
    laneWorker = std::make_unique<LaneWorker_Emscripten>(promFolder, room, room.lanes().at((size_t) lane), isApplePlatform());
  }
  catch (const std::exception& failure) {
    laneWorker = nullptr;
    return failure.what();
  }
  laneWorker->focus(focused);
  laneWorker->start();
  return "";
}

static void laneFocus(int machine) {
  if (laneWorker != nullptr) {
    laneWorker->focus(machine);
  }
}

static void laneKeyDown(const std::string& code) {
  if (laneWorker != nullptr) {
    laneWorker->input()->keyDown(code);
  }
}

static void laneKeyUp(const std::string& code) {
  if (laneWorker != nullptr) {
    laneWorker->input()->keyUp(code);
  }
}

static void laneMouseDown(int button, bool optionKey) {
  if (laneWorker != nullptr) {
    laneWorker->input()->mouseDown(button, optionKey);
  }
}

static void laneMouseUp(int button) {
  if (laneWorker != nullptr) {
    laneWorker->input()->mouseUp(button);
  }
}

static void laneMouseMoved(int dx, int dy) {
  if (laneWorker != nullptr) {
    laneWorker->input()->mouseMoved(dx, dy);
  }
}

static void laneTouchBegan(int finger, double x, double y, double millis) {
  if (laneWorker != nullptr) {
    laneWorker->input()->touchBegan(finger, PagePoint(x, y), millis);
  }
}

static void laneTouchMoved(int finger, double x, double y, double millis) {
  if (laneWorker != nullptr) {
    laneWorker->input()->touchMoved(finger, PagePoint(x, y), millis);
  }
}

static void laneTouchEnded(int finger, double millis) {
  if (laneWorker != nullptr) {
    laneWorker->input()->touchEnded(finger, millis);
  }
}

static void laneTouchCancelled(int finger) {
  if (laneWorker != nullptr) {
    laneWorker->input()->touchCancelled(finger);
  }
}

static void lanePaste(const std::string& text) {
  if (laneWorker != nullptr) {
    laneWorker->input()->paste(text);
  }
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

static void pressMouseButton(int button) {
  if (interim != NULL) {
    interim->mouseButtonDown(button);
  }
}

static void releaseMouseButton(int button) {
  if (interim != NULL) {
    interim->mouseButtonUp(button);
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
  emscripten::function("roomScreens", &roomScreens);
  emscripten::function("resizeRoom", &resizeRoom);
  emscripten::function("tapRoom", &tapRoom);
  emscripten::function("showRoomOverview", &showRoomOverview);
  emscripten::function("roomFocused", &roomFocused);
  emscripten::function("roomLanes", &roomLanes);
  emscripten::function("roomCaptions", &roomCaptions);
  emscripten::function("roomRuns", &roomRuns);
  emscripten::function("playRoomSound", &playRoomSound);
  emscripten::function("takesKey", &takesKey);
  emscripten::function("isPasteShortcut", &isPasteShortcut);
  emscripten::function("takesMouseButton", &takesMouseButton);
  emscripten::function("startLane", &startLane);
  emscripten::function("laneFocus", &laneFocus);
  emscripten::function("laneKeyDown", &laneKeyDown);
  emscripten::function("laneKeyUp", &laneKeyUp);
  emscripten::function("laneMouseDown", &laneMouseDown);
  emscripten::function("laneMouseUp", &laneMouseUp);
  emscripten::function("laneMouseMoved", &laneMouseMoved);
  emscripten::function("laneTouchBegan", &laneTouchBegan);
  emscripten::function("laneTouchMoved", &laneTouchMoved);
  emscripten::function("laneTouchEnded", &laneTouchEnded);
  emscripten::function("laneTouchCancelled", &laneTouchCancelled);
  emscripten::function("lanePaste", &lanePaste);
  emscripten::function("systemPROMs", &systemPROMs);
  emscripten::function("altoCycles", &altoCycles);
  emscripten::function("packImage", &packImage);
  emscripten::function("typeOnAlto", &typeOnAlto);
  emscripten::function("pressMouseButton", &pressMouseButton);
  emscripten::function("releaseMouseButton", &releaseMouseButton);
  emscripten::function("printedPagesPDF", &printedPagesPDF);
  emscripten::function("readRun", &RunObject_Emscripten::read);
  emscripten::function("credits", &Credits_Emscripten::credits);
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

static bool isOnAPage() {
  return !val::global("document").isUndefined();
}

int main() {
  if (isOnAPage()) {
    logBanner(AltoBanner::text());
  }
  return 0;
}
