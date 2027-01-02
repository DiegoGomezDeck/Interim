#include "BackgroundObject_Emscripten.hpp"
#include "Credits_Emscripten.hpp"
#include "HelpText_Emscripten.hpp"
#include "KeyboardEventCodes.hpp"
#include "LaneWorker_Emscripten.hpp"
#include "LauncherRooms_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "LobbySelection_Emscripten.hpp"
#include "MarkedTextElement_Emscripten.hpp"
#include "MonospaceConsoleText.hpp"
#include "NamedSnapshot.hpp"
#include "Origins_Emscripten.hpp"
#include "PageLog_Emscripten.hpp"
#include "PasteShortcut.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RectObject_Emscripten.hpp"
#include "RoomPage_Emscripten.hpp"
#include "Run.hpp"
#include "RunObject_Emscripten.hpp"
#include "RunText.hpp"
#include "SetupObject_Emscripten.hpp"
#include "TurnGuide_Emscripten.hpp"
#include "activity/ActivityText.hpp"
#include "activity/TaskGroup.hpp"
#include "banner/AltoBanner.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "input/MouseEventButtons.hpp"
#include "log/HaltText.hpp"
#include "panels/RoomButton.hpp"
#include "panels/BackToLobby.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "panels/PowerOffQuestion.hpp"
#include "panels/SizeText.hpp"
#include "panels/StartText.hpp"
#include "printing/SheetCountText.hpp"
#include "room/RoomText.hpp"
#include "room/AltoPortrait.hpp"
#include "room/RoomWiring.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "screen/ScreenRGBA.hpp"
#include "session/SystemName.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "snapshots/SnapshotContents.hpp"
#include "snapshots/SnapshotProposal.hpp"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <ctime>
#include <exception>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

using emscripten::val;


static const int         NOT_FOCUSED  = -1;
static const PageSize    ALTO_SCREEN(FrameBuffer::WIDTH, FrameBuffer::HEIGHT);
static const std::string MODULE_FILES = "";

static std::unique_ptr<RoomPage_Emscripten>   roomPage;
static std::unique_ptr<LaneWorker_Emscripten> laneWorker;

static bool isApplePlatform() {
  return PasteShortcut::isApplePlatform(val::global("navigator")["platform"].as<std::string>());
}

static val snapshotsOf(const Room& room) {
  val snapshots = val::array();
  for (const NamedSnapshot& named : room.snapshots()) {
    val snapshot = val::object();
    snapshot.set("label", named.label());
    snapshot.set("name", named.name());
    snapshot.set("file", named.file());
    snapshot.set("help", named.help());
    snapshots.call<void>("push", snapshot);
  }
  return snapshots;
}

static val roomPlan(const std::string& file, const std::string& text) {
  val plan = val::object();
  try {
    const Room room   = RoomJSON::read(file, text);
    val        runs   = val::array();
    val        labels = val::array();
    for (int machine = 0; machine < room.size(); machine++) {
      runs.call<void>("push", RunObject_Emscripten::inTheBrowser(RoomJSON::nameOfMachine(file, room, machine), room.machine(machine).run()));
      labels.call<void>("push", room.machine(machine).label());
    }
    plan.set("name", room.name());
    plan.set("description", room.description());
    plan.set("help", RoomText::help(room));
    plan.set("entry", room.entry());
    plan.set("runs", runs);
    plan.set("labels", labels);
    plan.set("snapshots", snapshotsOf(room));
    plan.set("origins", Origins_Emscripten::of(room));
    BackgroundObject_Emscripten::addTo(&plan, room.background());
  }
  catch (const std::exception& refused) {
    plan.set("problem", std::string(refused.what()));
  }
  return plan;
}

static val questionOf(const std::string& question, const std::string& warning, const std::string& confirmation) {
  val asked = val::object();
  asked.set("question", question);
  asked.set("warning", warning);
  asked.set("confirmation", confirmation);
  return asked;
}

static val backToLobby(int altos) {
  return questionOf(BackToLobby::question(), BackToLobby::warning(altos), BackToLobby::confirmation());
}

static val roomButton() {
  val texts = val::object();
  texts.set("howToBringBack", RoomButton::howToBringBack());
  texts.set("noticeMillis", RoomButton::NOTICE_SECONDS * 1000);
  texts.set("holdMillis", RoomButton::HOLD_SECONDS * 1000);
  return texts;
}

static bool isStill(double startX, double startY, double x, double y) {
  return RoomButton::isStill(PagePoint(startX, startY), PagePoint(x, y));
}

static val powerOffQuestion(const std::string& alto) {
  return questionOf(PowerOffQuestion::question(alto), PowerOffQuestion::warning(), PowerOffQuestion::confirmation());
}

static RoomSnapshot snapshotIn(const val& bytes) {
  return RoomSnapshot::from(emscripten::convertJSArrayToNumberVector<unsigned char>(bytes));
}

static val bytesOf(const std::vector<unsigned char>& bytes) {
  return val(emscripten::typed_memory_view(bytes.size(), bytes.data())).call<val>("slice");
}

static val pictureOf(const FrameBuffer& frame) {
  const FrameBufferScreen screen(&frame);
  ScreenRGBA              rgba(&screen);
  val                     picture = val::object();
  rgba.paint();
  picture.set("width", screen.width());
  picture.set("height", screen.height());
  picture.set("rgba", val(emscripten::typed_memory_view((size_t) rgba.byteCount(), rgba.bytes())).call<val>("slice"));
  return picture;
}

static val screensOf(const RoomSnapshot& snapshot) {
  val screens = val::array();
  for (int machine = 0; machine < snapshot.size(); machine++) {
    const std::unique_ptr<FrameBuffer> screen = std::make_unique<FrameBuffer>();
    snapshot.restoreScreen(machine, screen.get());
    screens.call<void>("push", pictureOf(*screen));
  }
  return screens;
}

static val roomCarriedBy(const val& bytes) {
  val carried = val::object();
  try {
    const RoomSnapshot snapshot = snapshotIn(bytes);
    const RoomFile&    file     = snapshot.roomFile();
    const std::string  refusal  = snapshot.refusalFor(snapshot.roomOr(file.room()));
    if (!refusal.empty()) {
      throw std::runtime_error(refusal);
    }
    carried.set("file", file.demo());
    carried.set("text", file.json());
    carried.set("notes", snapshot.notes().text());
    carried.set("hasPROMs", snapshot.hasPROMs());
    carried.set("screens", screensOf(snapshot));
    carried.set("packs", val::array(OriginalPacks::neededBy(snapshot, snapshot.roomOr(file.room()))));
  }
  catch (const std::exception& refused) {
    carried.set("problem", std::string(refused.what()));
  }
  return carried;
}

static val readSnapshot(const std::string& roomFile, const std::string& roomText, const val& bytes) {
  val read    = val::object();
  val screens = val::array();
  try {
    const RoomSnapshot snapshot = snapshotIn(bytes);
    const RoomFile     today(roomFile, roomText);
    read.set("refusal", snapshot.refusalFor(snapshot.roomOr(today.room())));
    read.set("roomText", snapshot.roomFileOr(today).json());
    read.set("hasPROMs", snapshot.hasPROMs());
    read.set("notes", snapshot.notes().text());
    screens = screensOf(snapshot);
    read.set("packs", val::array(OriginalPacks::neededBy(snapshot, snapshot.roomOr(today.room()))));
  }
  catch (const std::exception& failure) {
    read.set("refusal", std::string(failure.what()));
  }
  read.set("screens", screens);
  return read;
}

static val snapshotToSave(const std::string& roomFile, const std::string& roomText, const val& lanes, const val& notes, bool withDisks, bool withPROMs) {
  val saved = val::object();
  try {
    const RoomFile            file(roomFile, roomText);
    const Room                room = file.room();
    std::vector<RoomSnapshot> taken;
    for (const val& lane : emscripten::vecFromJSArray<val>(lanes)) {
      taken.push_back(snapshotIn(lane));
    }
    const RoomSnapshot whole   = RoomSnapshot::ofLanes(room, taken).withRoomFile(file);
    const std::string  refusal = whole.refusalFor(room);
    if (!refusal.empty()) {
      throw std::runtime_error(refusal);
    }
    const SnapshotContents contents(withDisks, withPROMs, SnapshotNotes(notes["description"].as<std::string>(), notes["author"].as<std::string>()));
    saved.set("bytes", bytesOf(contents.chosenFrom(whole, room, OriginalPacks(MODULE_FILES)).bytes()));
  }
  catch (const std::exception& refused) {
    saved.set("problem", std::string(refused.what()));
  }
  return saved;
}

static val wholeSnapshot(const std::string& roomFile, const std::string& roomText, const val& bytes) {
  val whole = val::object();
  try {
    whole.set("bytes", bytesOf(OriginalPacks(MODULE_FILES).putBackIn(snapshotIn(bytes), RoomJSON::read(roomFile, roomText)).bytes()));
  }
  catch (const std::exception& refused) {
    whole.set("problem", std::string(refused.what()));
  }
  return whole;
}

static std::string startRoom(const std::string& roomFile, const std::string& roomText) {
  roomPage = nullptr;
  try {
    roomPage = std::make_unique<RoomPage_Emscripten>(RoomJSON::read(roomFile, roomText), ALTO_SCREEN);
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

static val roomPlacement() {
  return roomPage == nullptr ? val::null() : roomPage->placement();
}

static val roomCard(int machine, double width, double height) {
  return roomPage == nullptr ? val::null() : RectObject_Emscripten::of(roomPage->stage()->cardOf(machine, PageSize(width, height)));
}

static void resizeRoom(const val& page, const val& window, double devicePixelRatio) {
  if (roomPage != nullptr) {
    roomPage->stage()->resize(RectObject_Emscripten::read(page), RectObject_Emscripten::read(window), devicePixelRatio);
  }
}

static void showRoomTitleBars(bool shown) {
  if (roomPage != nullptr) {
    roomPage->stage()->showTitleBars(shown);
  }
}

static void showRoomPanelButton(bool shown) {
  if (roomPage != nullptr) {
    roomPage->stage()->showPanelButton(shown);
  }
}

static std::vector<Run> runsWithTheirPacks(const Room& room, const val& drives) {
  std::vector<Run> runs;
  for (int machine = 0; machine < room.size(); machine++) {
    const val packs = drives[machine];
    runs.push_back(room.machine(machine).run().withPacks(packs[0].as<std::string>(), packs[1].as<std::string>()));
  }
  return runs;
}

static void wireRoom(const std::string& roomFile, const std::string& roomText, const val& drives) {
  if (roomPage != nullptr) {
    const Room room = RoomJSON::read(roomFile, roomText);
    roomPage->stage()->wire(RoomWiring::of(room, runsWithTheirPacks(room, drives)));
  }
}

static void drawRoomAltosAs(int portrait) {
  if (roomPage != nullptr) {
    roomPage->stage()->drawAltosAs(static_cast<AltoPortrait>(portrait));
  }
}

static void chooseRoomAltos(int portrait) {
  if (roomPage != nullptr) {
    roomPage->stage()->choosePortrait(static_cast<AltoPortrait>(portrait));
  }
}

static bool isRoomWired() {
  return roomPage != nullptr && roomPage->stage()->isWired();
}

static bool isRoomWiringShown() {
  return roomPage != nullptr && roomPage->stage()->isWiringShown();
}

static void showRoomWiring(bool shown) {
  if (roomPage != nullptr) {
    roomPage->stage()->showWiring(shown);
  }
}

static void showRoomPower(int machine, bool isOn) {
  if (roomPage != nullptr) {
    roomPage->stage()->showPower(machine, isOn);
  }
}

static bool tapRoom(double x, double y) {
  return roomPage != nullptr && roomPage->stage()->tap(PagePoint(x, y));
}

static bool focusRoom(int machine) {
  return roomPage != nullptr && roomPage->stage()->focus(machine);
}

static void beginRoomPinch() {
  if (roomPage != nullptr) {
    roomPage->fingersBegan();
  }
}

static bool pinchRoom(double scale, double x, double y) {
  return roomPage != nullptr && roomPage->fingersMoved(scale, PagePoint(x, y));
}

static bool turnRoomWheel(double delta, double millis, double x, double y) {
  return roomPage != nullptr && roomPage->wheelTurned(delta, millis, PagePoint(x, y));
}

static void enlargeInTheRoom(int machine) {
  if (roomPage != nullptr) {
    roomPage->stage()->enlarge(machine);
  }
}

static void reduceInTheRoom() {
  if (roomPage != nullptr) {
    roomPage->stage()->reduce();
  }
}

static void showRoomOverview() {
  if (roomPage != nullptr) {
    roomPage->stage()->showOverview();
  }
}

static val cableLit(int machine, const val& lights) {
  return roomPage == nullptr ? val::null() : roomPage->cableLit(machine, lights);
}

static int roomFocused() {
  const std::optional<int> focused = roomPage == nullptr ? std::nullopt : roomPage->stage()->focused();
  return focused.value_or(NOT_FOCUSED);
}

static void playAltoSound(int machine, const val& cycles, const val& samples) {
  if (roomPage != nullptr) {
    roomPage->play(machine, cycles, samples);
  }
}

static void playAltoNoises(int machine, const val& cycles, const val& noises, const val& sizes) {
  if (roomPage != nullptr) {
    roomPage->playNoises(machine, cycles, noises, sizes);
  }
}

static bool isHardwareSoundOn() {
  return roomPage != nullptr && roomPage->isHardwareSoundOn();
}

static void switchHardwareSoundTo(bool on) {
  if (roomPage != nullptr) {
    roomPage->switchHardwareSoundTo(on);
  }
}

static bool areFansAndMotorsOn() {
  return roomPage != nullptr && roomPage->areFansAndMotorsOn();
}

static void switchFansAndMotorsTo(bool on) {
  if (roomPage != nullptr) {
    roomPage->switchFansAndMotorsTo(on);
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

static std::string startLaneMadeBy(const std::function<std::unique_ptr<LaneWorker_Emscripten>()>& make, int focused) {
  laneWorker = nullptr;
  try {
    laneWorker = make();
  }
  catch (const std::exception& failure) {
    laneWorker = nullptr;
    return failure.what();
  }
  laneWorker->focus(focused);
  laneWorker->start();
  return "";
}

static std::string startLane(const std::string& promFolder, const std::string& roomFile, const std::string& roomText, int lane, int focused, const val& drives) {
  return startLaneMadeBy([&]() {
    const Room room = RoomJSON::read(roomFile, roomText);
    return std::make_unique<LaneWorker_Emscripten>(promFolder, runsWithTheirPacks(room, drives), room.lanes().at((size_t) lane), isApplePlatform());
  }, focused);
}

static std::string startLaneFromSnapshot(const std::string& promFolder, const std::string& roomFile, const std::string& roomText, int lane, int focused, const val& snapshot) {
  return startLaneMadeBy([&]() {
    const RoomSnapshot saved = snapshotIn(snapshot);
    const Room         room  = saved.roomOr(RoomJSON::read(roomFile, roomText));
    return std::make_unique<LaneWorker_Emscripten>(promFolder, room, saved, room.lanes().at((size_t) lane), isApplePlatform());
  }, focused);
}

static void laneFocus(int machine) {
  if (laneWorker != nullptr) {
    laneWorker->focus(machine);
  }
}

static void lanePause() {
  if (laneWorker != nullptr) {
    laneWorker->pause();
  }
}

static void laneResume() {
  if (laneWorker != nullptr) {
    laneWorker->resume();
  }
}

static void lanePowerOff(int machine) {
  if (laneWorker != nullptr) {
    laneWorker->powerOff(machine);
  }
}

static void lanePowerOn(int machine) {
  if (laneWorker != nullptr) {
    laneWorker->powerOn(machine);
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

static void laneModifiersSeen(bool shiftKey, bool ctrlKey) {
  if (laneWorker != nullptr) {
    laneWorker->input()->modifiersSeen(shiftKey, ctrlKey);
  }
}

static void laneReleaseAll() {
  if (laneWorker != nullptr) {
    laneWorker->input()->releaseAll();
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

static DiskUnit diskUnit(int unit) {
  return unit == 0 ? DiskUnit::DP0 : DiskUnit::DP1;
}

static std::string laneChangePack(int machine, int unit, const std::string& path) {
  try {
    laneWorker->changePack(machine, diskUnit(unit), path);
  }
  catch (const std::exception& refused) {
    return refused.what();
  }
  return "";
}

static val lanePackImage(int machine, int unit) {
  return laneWorker == nullptr ? val::null() : bytesOf(laneWorker->packImage(machine, diskUnit(unit)));
}

static val lanePrintedPagesPDF(int machine) {
  return laneWorker == nullptr ? val::null() : bytesOf(laneWorker->printedPagesPDF(machine));
}

static val laneSnapshot() {
  val                      taken  = val::object();
  const std::optional<int> halted = laneWorker->haltedMachine();
  if (halted.has_value()) {
    taken.set("halted", *halted);
    return taken;
  }
  try {
    taken.set("bytes", bytesOf(laneWorker->snapshot().bytes()));
  }
  catch (const std::exception& refused) {
    taken.set("problem", std::string(refused.what()));
  }
  return taken;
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

static val taskGroups() {
  return val::array(TaskGroup::all());
}

static val activityText() {
  val text = val::object();
  text.set("off", ActivityText::off());
  text.set("note", ActivityText::note());
  return text;
}

static val startText() {
  val text = val::object();
  text.set("fromScratch", StartText::fromScratch());
  text.set("aboutScratch", StartText::aboutScratch());
  text.set("snapshots", StartText::snapshots());
  return text;
}

static std::string haltText(const std::string& alto, const std::string& reason, double cycles) {
  return HaltText::of(alto, reason, (long long) cycles);
}

static std::string snapshotProposal(const std::string& demo) {
  return SnapshotProposal::of(demo, std::time(nullptr));
}

EMSCRIPTEN_BINDINGS(InterimAppEmscripten) {
  emscripten::function("readRoom", &roomPlan);
  emscripten::function("roomSetup", &SetupObject_Emscripten::of);
  emscripten::function("setupStarted", &SetupObject_Emscripten::started);
  emscripten::function("setupChanged", &SetupObject_Emscripten::changed);
  emscripten::function("putSetupIn", &SetupObject_Emscripten::putIn);
  emscripten::function("setupWords", &SetupObject_Emscripten::words);
  emscripten::function("backToLobby", &backToLobby);
  emscripten::function("roomButton", &roomButton);
  emscripten::function("isStill", &isStill);
  emscripten::function("powerOffQuestion", &powerOffQuestion);
  emscripten::function("readSnapshot", &readSnapshot);
  emscripten::function("roomCarriedBy", &roomCarriedBy);
  emscripten::function("wholeSnapshot", &wholeSnapshot);
  emscripten::function("snapshotToSave", &snapshotToSave);
  emscripten::function("startRoom", &startRoom);
  emscripten::function("roomPlacement", &roomPlacement);
  emscripten::function("roomCard", &roomCard);
  emscripten::function("resizeRoom", &resizeRoom);
  emscripten::function("showRoomTitleBars", &showRoomTitleBars);
  emscripten::function("showRoomPanelButton", &showRoomPanelButton);
  emscripten::function("wireRoom", &wireRoom);
  emscripten::function("isRoomWired", &isRoomWired);
  emscripten::function("drawRoomAltosAs", &drawRoomAltosAs);
  emscripten::function("chooseRoomAltos", &chooseRoomAltos);
  emscripten::function("isRoomWiringShown", &isRoomWiringShown);
  emscripten::function("showRoomWiring", &showRoomWiring);
  emscripten::function("showRoomPower", &showRoomPower);
  emscripten::function("tapRoom", &tapRoom);
  emscripten::function("focusRoom", &focusRoom);
  emscripten::function("beginRoomPinch", &beginRoomPinch);
  emscripten::function("pinchRoom", &pinchRoom);
  emscripten::function("turnRoomWheel", &turnRoomWheel);
  emscripten::function("enlargeInTheRoom", &enlargeInTheRoom);
  emscripten::function("reduceInTheRoom", &reduceInTheRoom);
  emscripten::function("showRoomOverview", &showRoomOverview);
  emscripten::function("cableLit", &cableLit);
  emscripten::function("roomFocused", &roomFocused);
  emscripten::function("roomLanes", &roomLanes);
  emscripten::function("playAltoSound", &playAltoSound);
  emscripten::function("playAltoNoises", &playAltoNoises);
  emscripten::function("isHardwareSoundOn", &isHardwareSoundOn);
  emscripten::function("switchHardwareSoundTo", &switchHardwareSoundTo);
  emscripten::function("areFansAndMotorsOn", &areFansAndMotorsOn);
  emscripten::function("switchFansAndMotorsTo", &switchFansAndMotorsTo);
  emscripten::function("takesKey", &takesKey);
  emscripten::function("isPasteShortcut", &isPasteShortcut);
  emscripten::function("takesMouseButton", &takesMouseButton);
  emscripten::function("startLane", &startLane);
  emscripten::function("startLaneFromSnapshot", &startLaneFromSnapshot);
  emscripten::function("laneFocus", &laneFocus);
  emscripten::function("lanePause", &lanePause);
  emscripten::function("laneResume", &laneResume);
  emscripten::function("lanePowerOff", &lanePowerOff);
  emscripten::function("lanePowerOn", &lanePowerOn);
  emscripten::function("laneKeyDown", &laneKeyDown);
  emscripten::function("laneKeyUp", &laneKeyUp);
  emscripten::function("laneMouseDown", &laneMouseDown);
  emscripten::function("laneMouseUp", &laneMouseUp);
  emscripten::function("laneMouseMoved", &laneMouseMoved);
  emscripten::function("laneModifiersSeen", &laneModifiersSeen);
  emscripten::function("laneReleaseAll", &laneReleaseAll);
  emscripten::function("laneTouchBegan", &laneTouchBegan);
  emscripten::function("laneTouchMoved", &laneTouchMoved);
  emscripten::function("laneTouchEnded", &laneTouchEnded);
  emscripten::function("laneTouchCancelled", &laneTouchCancelled);
  emscripten::function("lanePaste", &lanePaste);
  emscripten::function("laneSnapshot", &laneSnapshot);
  emscripten::function("laneChangePack", &laneChangePack);
  emscripten::function("lanePackImage", &lanePackImage);
  emscripten::function("lanePrintedPagesPDF", &lanePrintedPagesPDF);
  emscripten::function("systemPROMs", &systemPROMs);
  emscripten::function("taskGroups", &taskGroups);
  emscripten::function("activityText", &activityText);
  emscripten::function("startText", &startText);
  emscripten::function("largerText", &SizeText::largerWhen);
  emscripten::function("largerTile", &SizeText::larger);
  emscripten::function("smallerText", &SizeText::smallerWhen);
  emscripten::function("smallerTile", &SizeText::smaller);
  emscripten::function("seeTheSheetsText", &SheetCountText::seeThem);
  emscripten::function("haltText", &haltText);
  emscripten::function("snapshotProposal", &snapshotProposal);
  emscripten::function("notOnTheServer", &RunText::notOnTheServer);
  emscripten::function("credits", &Credits_Emscripten::credits);
  emscripten::function("origins", &Origins_Emscripten::origins);
  emscripten::function("helpSections", &HelpText_Emscripten::sections);
  emscripten::function("helpDescription", &HelpText_Emscripten::description);
  emscripten::function("helpHTML", &HelpText_Emscripten::html);
  emscripten::function("showMarkedText", &MarkedTextElement_Emscripten::show);
  emscripten::class_<PageLog_Emscripten>("PageLog")
    .constructor<>()
    .function("version", &PageLog_Emscripten::version)
    .function("startsFromScratch", &PageLog_Emscripten::startsFromScratch)
    .function("startsFromSnapshot", &PageLog_Emscripten::startsFromSnapshot)
    .function("notStarted", &PageLog_Emscripten::notStarted)
    .function("ready", &PageLog_Emscripten::ready)
    .function("ran", &PageLog_Emscripten::ran)
    .function("halted", &PageLog_Emscripten::halted)
    .function("powered", &PageLog_Emscripten::powered)
    .function("pause", &PageLog_Emscripten::pause)
    .function("resume", &PageLog_Emscripten::resume)
    .function("snapshotSaved", &PageLog_Emscripten::snapshotSaved)
    .function("snapshotNotSaved", &PageLog_Emscripten::snapshotNotSaved)
    .function("snapshotRefused", &PageLog_Emscripten::snapshotRefused);
  emscripten::class_<TurnGuide_Emscripten>("TurnGuide")
    .constructor<>()
    .constructor<const std::string&, const val&, const val&, const val&, const std::string&>()
    .function("room", &TurnGuide_Emscripten::room)
    .function("moreCommands", &TurnGuide_Emscripten::moreCommands)
    .function("cardCommands", &TurnGuide_Emscripten::cardCommands)
    .function("goTo", &TurnGuide_Emscripten::goTo)
    .function("guides", &TurnGuide_Emscripten::guides)
    .function("turnOf", &TurnGuide_Emscripten::turnOf)
    .function("machineOf", &TurnGuide_Emscripten::machineOf)
    .function("titleOf", &TurnGuide_Emscripten::titleOf)
    .function("stepsOf", &TurnGuide_Emscripten::stepsOf);
  emscripten::class_<LauncherRuns_Emscripten>("LauncherRuns")
    .constructor<const val&, const val&, const val&>()
    .function("runs", &LauncherRuns_Emscripten::runs)
    .function("problems", &LauncherRuns_Emscripten::problems);
  emscripten::class_<LauncherRooms_Emscripten>("LauncherRooms")
    .constructor<const val&, const val&, const val&>()
    .function("rooms", &LauncherRooms_Emscripten::rooms)
    .function("problems", &LauncherRooms_Emscripten::problems);
  emscripten::class_<LobbySelection_Emscripten>("LobbySelection")
    .constructor<const LauncherRooms_Emscripten&, const LauncherRuns_Emscripten&>()
    .function("filters", &LobbySelection_Emscripten::filters)
    .function("filter", &LobbySelection_Emscripten::filter)
    .function("choose", &LobbySelection_Emscripten::choose)
    .function("text", &LobbySelection_Emscripten::text)
    .function("search", &LobbySelection_Emscripten::search)
    .function("shows", &LobbySelection_Emscripten::shows)
    .function("commandFoundIn", &LobbySelection_Emscripten::commandFoundIn);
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
