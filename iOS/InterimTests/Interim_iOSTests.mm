#import "InterimBundle.hpp"
#import "Interim_iOS.hpp"
#import "ActivityView.h"
#import "AltoCardView.h"
#import "AltoScreenView.h"
#import "AltoSpeedView.h"
#import "AltoTitleView.h"
#import "InfoView.h"
#import "MillisClockFake.hpp"
#import "PanelPartView.h"
#import "PrintTrayView.h"
#import "SoundEngineFake.h"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomMachine.hpp"
#include "Background.hpp"
#include "Run.hpp"
#include "RunJSON.hpp"
#include "disk/DiskUnit.hpp"
#include "dover/PrintedPage.hpp"
#include "files/DiskPackFile.hpp"
#include "files/InstalledPROMs.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "fakes/LogSinkSpy.hpp"
#include "hashing/FNV1a.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "room/RoomStage.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "running/StartFromScratch.hpp"
#include "running/StartFromSnapshot.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/PrintTray.hpp"
#include "session/SystemName.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "timing/AltoTiming.hpp"

#include <algorithm>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static const double       STEP_MILLIS           = 50;
static const int          STEPS_TO_EXECUTIVE    = 204;
static const long long    EXECUTIVE_CYCLES      = 60000000;
static const long long    PACER_ROUNDING_CYCLES = 1;
static const double       MILLIS_PER_SECOND     = 1000;
static const double       EXECUTIVE_MILLIS      = EXECUTIVE_CYCLES * MILLIS_PER_SECOND / AltoTiming::CYCLES_PER_SECOND;
static const double       LAST_STEP_MILLIS      = EXECUTIVE_MILLIS - STEPS_TO_EXECUTIVE * STEP_MILLIS;

static const int          IDLE_STEPS            = 40;
static const int          TYPING_STEPS          = 20;
static const int          STEPS_WITH_NO_PACK    = 20;
static const double       MILLIS_OF_A_CALL      = 600000;
static const char* const  XMSMALL_RUN           = "xmsmall.json";
static const char* const  MUSIC_RUN             = "music.json";

static Run bundledRun(const std::string& file) {
  return RunJSON::read(file, RunFolderFiles(InterimBundle::runFolder()).text(file));
}

static Run xmsmallRun() {
  return bundledRun(XMSMALL_RUN);
}

static Room musicAndXmsmallRoom() {
  return Room("Music and Smalltalk-76", "", "", "", false, {}, "", "", { RoomMachine("Alto I", bundledRun(MUSIC_RUN), false), RoomMachine("Alto II XM", xmsmallRun(), false) }, {});
}

static Room twoStationsRoom() {
  return RoomJSON::read("two-stations.json", RunFolderFiles(InterimBundle::roomFolder()).text("two-stations.json"));
}

static PagePoint middleOf(const PageRect& frame) {
  return PagePoint(frame.midX(), frame.midY());
}

static const PageRect IPAD_LANDSCAPE(0, 0, 1194, 834);
static const double   PIXELS_PER_POINT = 2;

static Run runOnTheCable() {
  return Run("cable.json", "On the cable", "", "", "", "Alto II XM", "1K", 0101, "udp", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
}

static const int          STEPS_TO_MEASURE      = 21;
static const int          SMALL_MOVES           = 50;
static const int          MOUSE_STEPS           = 4;

static const NSTimeInterval MAIN_QUEUE_POLL_SECONDS = 0.01;
static const NSTimeInterval LANE_SECONDS            = 5;
static const NSTimeInterval SECONDS_OF_SOME_FRAMES  = 0.1;

class SpiedLog {
protected:
  LogSinkSpy _logged;

};

class SteppedInterim_iOS : private SpiedLog, public Interim_iOS {
private:
  double _nowMillis;

public:
  explicit SteppedInterim_iOS(const Run& run) :
    Interim_iOS(InterimBundle::installedPROMs(), Room(run), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::HOST, [[SoundEngineFake alloc] init], &_logged),
    _nowMillis(0)
  {
  }

  explicit SteppedInterim_iOS(const Room& room) :
    Interim_iOS(InterimBundle::installedPROMs(), room, StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::HOST, [[SoundEngineFake alloc] init], &_logged),
    _nowMillis(0)
  {
  }

  SteppedInterim_iOS(const Room& room, const RoomSnapshot& snapshot) :
    Interim_iOS(InterimBundle::installedPROMs(), room, StartFromSnapshot(snapshot), RoomThreads::HOST, [[SoundEngineFake alloc] init], &_logged),
    _nowMillis(0)
  {
  }

  std::vector<std::string> logged() const {
    return _logged.lines();
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void stepAfter(double millis) {
    _nowMillis += millis;
    step();
  }

  void stepToTheExecutive() {
    for (int frame = 0; frame < STEPS_TO_EXECUTIVE; frame++) {
      stepAfter(STEP_MILLIS);
    }
    stepAfter(LAST_STEP_MILLIS);
  }

};

static unsigned int frameHash(const AltoScreen* screen) {
  FNV1a hash;
  for (int scanline = 0; scanline < screen->height(); scanline++) {
    for (int word = 0; word < screen->scanlineWords(); word++) {
      hash.addWord16(screen->word(scanline, word));
    }
  }
  return hash.hash();
}

static bool onAnotherThreadAndWait(dispatch_block_t block) {
  __block bool         offTheMainThread = false;
  dispatch_semaphore_t done             = dispatch_semaphore_create(0);
  dispatch_queue_t     other            = dispatch_queue_create("com.consultar.interim.tests.other", DISPATCH_QUEUE_SERIAL);
  dispatch_async(other, ^{
    offTheMainThread = !NSThread.isMainThread;
    block();
    dispatch_semaphore_signal(done);
  });
  dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
  return offTheMainThread;
}

static void untilTheMainQueueIsDrained() {
  __block bool drained = false;
  dispatch_async(dispatch_get_main_queue(), ^{
    drained = true;
  });
  while (!drained) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:MAIN_QUEUE_POLL_SECONDS]];
  }
}

static void untilTheAltoPasses(const Interim_iOS& interim, long long cycles) {
  NSDate* giveUp = [NSDate dateWithTimeIntervalSinceNow:LANE_SECONDS];
  while (interim.machine(0)->cycles() <= cycles && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:MAIN_QUEUE_POLL_SECONDS]];
  }
}

@interface Interim_iOSTests : XCTestCase
@end

@implementation Interim_iOSTests

- (void)testShowsEachPageItsDoverPrintsInTheCardOfItsAlto {
  SteppedInterim_iOS interim(TestRuns::printing());
  PrintTray          tray(interim.shownMachine());
  const std::unique_ptr<PrintedPage> page(new PrintedPage());
  tray.pagePrinted(*page);
  tray.pagePrinted(*page);
  XCTAssertEqual(interim.shownMachine()->cardView().printTrayView.pageImages.count, (NSUInteger) 2);
}

- (void)testShowsInTheCardOfItsAltoThePagesPrintedBeforeTheSnapshotItOpensAndThoseItPrintsAfterThem {
  const PROMImageFiles               proms(InterimBundle::promFolder());
  std::ostringstream                 out;
  MillisClockFake                    clock;
  ConsoleSessionHost                 host(&clock, out);
  RunSession                         session(TestRuns::printing(), &proms, "", &host);
  const std::unique_ptr<PrintedPage> page(new PrintedPage());
  session.session()->putBackInPrintTray(*page);
  session.session()->putBackInPrintTray(*page);
  SteppedInterim_iOS interim(Room(TestRuns::printing()), RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }));
  PrintTrayView*     view = interim.shownMachine()->cardView().printTrayView;
  XCTAssertEqual(view.pageImages.count, (NSUInteger) 2);
  XCTAssertTrue(view.shareButton.enabled);
  XCTAssertEqualObjects(view.countText, @"2 sheets");
  PrintTray tray(interim.shownMachine());
  tray.pagePrinted(*page);
  XCTAssertEqual(view.pageImages.count, (NSUInteger) 3);
}

- (void)testShowsTheFrameInItsScreenViewAtEachStep {
  SteppedInterim_iOS interim(xmsmallRun());
  XCTAssertNil(interim.screenView().screenLayer.contents);
  interim.step();
  XCTAssertNotNil(interim.screenView().screenLayer.contents);
}

- (void)testGivesTheCardOfItsAltoTheScreenItShows {
  SteppedInterim_iOS interim(xmsmallRun());
  AltoCardView*      card = interim.shownMachine()->cardView();
  XCTAssertNil(card.screenProvider());
  interim.step();
  XCTAssertNotNil(card.screenProvider());
}

- (void)testShowsTheFrameActivityAndHaltOfAnAltoSteppedOffTheMainThreadOnTheMainThreadAfterwards {
  SteppedInterim_iOS  interim(xmsmallRun());
  SteppedInterim_iOS* stepped = &interim;
  InterimMachine_iOS* machine = interim.shownMachine();
  XCTAssertTrue(onAnotherThreadAndWait(^{
    machine->runSession()->session()->step();
    stepped->stepAfter(STEP_MILLIS);
    machine->showHalt("Unimplemented task", 1234);
  }));
  XCTAssertNil(interim.screenView().screenLayer.contents);
  untilTheMainQueueIsDrained();
  XCTAssertNotNil(interim.screenView().screenLayer.contents);
  XCTAssertTrue([interim.shownMachine()->cardView().activityView.chart.accessibilityLabel hasPrefix:@"emulator "], @"%@", interim.shownMachine()->cardView().activityView.chart.accessibilityLabel);
  XCTAssertTrue([interim.shownMachine()->cardView().statusLabel.text hasPrefix:@"Halted at cycle 1234"], @"%@", interim.shownMachine()->cardView().statusLabel.text);
}

- (void)testShowsWhereItsPacksComeFromInTheInfoViewOfThePanelAndTheStatusInTheCard {
  SteppedInterim_iOS interim(xmsmallRun());
  XCTAssertTrue([interim.panelInfoView().textView.text containsString:@"PACKS AND PROMS"]);
  XCTAssertEqualObjects(interim.shownMachine()->cardView().statusLabel.text, @"Running");
}

- (void)testShowsTheSpeedOfTheAltoInItsCardAndItsTitleOnceItIsMeasured {
  SteppedInterim_iOS interim(xmsmallRun());
  interim.step();
  XCTAssertNil(interim.shownMachine()->titleView().speedView.figureLabel.text);
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertTrue([interim.shownMachine()->cardView().statusLabel.text containsString:@"Mcycles/s"], @"%@", interim.shownMachine()->cardView().statusLabel.text);
  XCTAssertTrue([interim.shownMachine()->titleView().speedView.figureLabel.text hasSuffix:@"×"], @"%@", interim.shownMachine()->titleView().speedView.figureLabel.text);
}

- (void)testShowsTheActivityOfEachFrameInTheCardOfTheAlto {
  SteppedInterim_iOS interim(xmsmallRun());
  interim.step();
  interim.stepAfter(STEP_MILLIS);
  XCTAssertTrue([interim.shownMachine()->cardView().activityView.chart.accessibilityLabel hasPrefix:@"emulator "], @"%@", interim.shownMachine()->cardView().activityView.chart.accessibilityLabel);
  XCTAssertEqualObjects(interim.shownMachine()->cardView().activityPart.detailLabel.text, @"Running");
}

- (void)testShowsWhereTheAltoHaltedInItsCard {
  SteppedInterim_iOS interim(xmsmallRun());
  interim.shownMachine()->showHalt("Unimplemented task", 1234);
  XCTAssertTrue([interim.shownMachine()->cardView().statusLabel.text hasPrefix:@"Halted at cycle 1234"], @"%@", interim.shownMachine()->cardView().statusLabel.text);
}

- (void)testLogsThatEachAltoIsReadyAndWhereItHaltedWithoutTheSpeedOfEachSecond {
  SteppedInterim_iOS interim(xmsmallRun());
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  interim.shownMachine()->showHalt("Unimplemented task", 1234);
  const std::vector<std::string> lines = interim.logged();
  XCTAssertTrue(std::any_of(lines.begin(), lines.end(), [](const std::string& line) { return line.find(" is ready in ") != std::string::npos; }));
  XCTAssertTrue(std::any_of(lines.begin(), lines.end(), [](const std::string& line) { return line.find(" halted at cycle 1234: Unimplemented task") != std::string::npos; }));
  XCTAssertTrue(std::none_of(lines.begin(), lines.end(), [](const std::string& line) { return line.find("Mcycles/s") != std::string::npos; }));
}

- (void)testBootsXmsmallToTheFrameTheCoreAltoShowsAfterAsManyCyclesWhereTheDisplayAcceptanceTestReadsTheExecutiveBanner {
  const Run          run = xmsmallRun();
  SteppedInterim_iOS interim(run);
  interim.step();
  interim.stepToTheExecutive();
  XCTAssertEqualWithAccuracy(interim.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  const PROMImageFiles proms(InterimBundle::promFolder());
  DiskPackFile         pack(run.drive0In(InterimBundle::restrictedFolder()));
  Alto                 alto(&proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards(run.hasTridentBoard(), run.printsOnDover()));
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.run((int) interim.cycles());
  const FrameBufferScreen core(&alto.frameBuffer());
  XCTAssertEqual(frameHash(interim.screen()), frameHash(&core));
}

- (void)testShowsTheCursorAtTheSamePlaceAfterALongMoveOrManySmallOnesOrFollowingAPointThere {
  SteppedInterim_iOS longMove(xmsmallRun());
  SteppedInterim_iOS smallMoves(xmsmallRun());
  SteppedInterim_iOS followed(xmsmallRun());
  for (SteppedInterim_iOS* interim : { &longMove, &smallMoves, &followed }) {
    interim->step();
    interim->stepToTheExecutive();
  }
  const unsigned int executive = frameHash(longMove.screen());
  longMove.input()->mouseMoved(SMALL_MOVES * 5, SMALL_MOVES * 3);
  for (int move = 0; move < SMALL_MOVES; move++) {
    smallMoves.input()->mouseMoved(5, 3);
  }
  followed.pointer()->moveTo(SMALL_MOVES * 5, SMALL_MOVES * 3);
  for (int step = 0; step < MOUSE_STEPS; step++) {
    followed.stepAfter(STEP_MILLIS);
    longMove.stepAfter(STEP_MILLIS);
    smallMoves.stepAfter(STEP_MILLIS);
  }
  XCTAssertNotEqual(frameHash(longMove.screen()), executive);
  XCTAssertEqual(frameHash(smallMoves.screen()), frameHash(longMove.screen()));
  XCTAssertEqual(frameHash(followed.screen()), frameHash(longMove.screen()));
}

- (void)testMovesTheAltoMouseWithAFingerFromWhereThePointerLeftItAndNotBack {
  SteppedInterim_iOS pointed(xmsmallRun());
  SteppedInterim_iOS dragged(xmsmallRun());
  for (SteppedInterim_iOS* interim : { &pointed, &dragged }) {
    interim->step();
    interim->stepToTheExecutive();
  }
  pointed.pointer()->moveTo(300, 200);
  dragged.pointer()->moveTo(200, 150);
  for (int step = 0; step < MOUSE_STEPS; step++) {
    pointed.stepAfter(STEP_MILLIS);
    dragged.stepAfter(STEP_MILLIS);
  }
  dragged.input()->mouseMoved(100, 50);
  dragged.pointer()->moveTo(200, 150);
  for (int step = 0; step < MOUSE_STEPS; step++) {
    pointed.stepAfter(STEP_MILLIS);
    dragged.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqual(frameHash(dragged.screen()), frameHash(pointed.screen()));
}

- (void)testTypesTheKeysOfTheIPadAtTheExecutive {
  SteppedInterim_iOS     interim(xmsmallRun());
  std::set<unsigned int> idleFrames;
  interim.step();
  interim.stepToTheExecutive();
  for (int step = 0; step < IDLE_STEPS; step++) {
    interim.stepAfter(STEP_MILLIS);
    idleFrames.insert(frameHash(interim.screen()));
  }
  for (const UIKeyboardHIDUsage usage : { UIKeyboardHIDUsageKeyboardA, UIKeyboardHIDUsageKeyboardL, UIKeyboardHIDUsageKeyboardT, UIKeyboardHIDUsageKeyboardO }) {
    interim.input()->keyDown((int) usage);
    interim.input()->keyUp((int) usage);
  }
  for (int step = 0; step < TYPING_STEPS; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqual(idleFrames.count(frameHash(interim.screen())), 0u);
  [self attachScreenOf:interim named:@"typed-at-the-executive"];
}


- (void)testRunsARunWithNoPackThoughTheAltoBootsNothing {
  SteppedInterim_iOS interim(TestRuns::blank());
  interim.step();
  for (int step = 0; step < STEPS_WITH_NO_PACK; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertGreaterThan(interim.cycles(), 0);
}

- (void)testSoundsAsTheHardwareOfItsAltosUntilItIsSwitchedOff {
  LogSinkSpy         logged;
  SoundEngineFake*   engine = [[SoundEngineFake alloc] init];
  Interim_iOS        interim(InterimBundle::installedPROMs(), Room(TestRuns::blank()), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::HOST, engine, &logged);
  std::vector<float> levels((size_t) SOUND_ENGINE_FAKE_FRAMES_PER_SECOND / 10);
  interim.step();
  engine.render(levels.data(), (int) levels.size());
  XCTAssertNotEqual(levels.back(), 0.0f);
  interim.switchHardwareSoundTo(false);
  engine.render(levels.data(), (int) levels.size());
  XCTAssertEqual(levels.back(), 0.0f);
}

- (void)testPlugsTheAltoOfARunOnTheUDPCableIntoAPeerCableOnAPortOfItsOwn {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), Room(runOnTheCable()), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::HOST, [[SoundEngineFake alloc] init], &logged);
  XCTAssertTrue(interim.peerCable() != nullptr);
  XCTAssertGreaterThan(interim.peerCable()->localPort(), 0);
}

- (void)testRunsAnAltoWithTheROMsThatItsRunNamesWhereThereAreNoneOfXerox {
  NSString* const resources = [NSTemporaryDirectory() stringByAppendingPathComponent:@"InterimTests-OwnROMs"];
  NSString* const roms      = [resources stringByAppendingPathComponent:@"roms"];
  [NSFileManager.defaultManager removeItemAtPath:resources error:nil];
  [NSFileManager.defaultManager createDirectoryAtPath:roms withIntermediateDirectories:YES attributes:nil error:nil];
  [NSFileManager.defaultManager copyItemAtPath:@(InterimBundle::promFolder().c_str()) toPath:[roms stringByAppendingPathComponent:@"sieve"] error:nil];
  const Room  room = RoomJSON::read("sieve.json", "{\"roms\": \"roms/sieve\", \"drive0\": null}");
  LogSinkSpy  logged;
  Interim_iOS interim(InstalledPROMs(resources.UTF8String, "nowhere"), room, StartFromScratch("nowhere"), RoomThreads::HOST, [[SoundEngineFake alloc] init], &logged);
  XCTAssertFalse(interim.machine(0)->isOff());
}

- (void)testLeavesTheAltoOfARunOnNoCableUnplugged {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), Room(TestRuns::blank()), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::HOST, [[SoundEngineFake alloc] init], &logged);
  XCTAssertTrue(interim.peerCable() == nullptr);
}

- (void)testRunsTheTridentRunsWithTheirTridentPacks {
  for (const char* file : {"spruce-server-trident.json", "ifs-trident.json", "trident-blank.json"}) {
    SteppedInterim_iOS interim(bundledRun(file));
    interim.step();
    for (int step = 0; step < STEPS_WITH_NO_PACK; step++) {
      interim.stepAfter(STEP_MILLIS);
    }
    XCTAssertGreaterThan(interim.cycles(), 0);
  }
}

- (void)attachScreenOf:(const Interim_iOS&)interim named:(NSString*)name {
  XCTAttachment* attachment = [XCTAttachment attachmentWithImage:[UIImage imageWithCGImage:(__bridge CGImageRef) interim.screenView().screenLayer.contents]];
  attachment.name     = name;
  attachment.lifetime = XCTAttachmentLifetimeKeepAlways;
  [self addAttachment:attachment];
}

- (void)testStartsARoomOfTwoAltosInTheOverviewShowingTheFirstAltosScreen {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  XCTAssertEqual(interim.size(), 2);
  XCTAssertEqual(interim.stage()->focused().value_or(-1), 0);
  XCTAssertEqual(interim.shownMachine(), interim.machine(0));
  XCTAssertEqual(interim.screenView(), interim.machine(0)->screenView());
}

- (void)testStepsEveryAltoOfTheRoom {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  for (int step = 0; step < IDLE_STEPS; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertGreaterThan(interim.machine(0)->cycles(), 0);
  XCTAssertGreaterThan(interim.machine(1)->cycles(), 0);
}

- (void)testStopsEveryAltoOfTheRoomWhileItIsPausedAndGoesOnFromWhereTheyWere {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  SteppedInterim_iOS neverPaused(musicAndXmsmallRoom());
  for (SteppedInterim_iOS* room : { &interim, &neverPaused }) {
    room->step();
    room->stepAfter(STEP_MILLIS);
  }
  const long long cycles = interim.machine(0)->cycles();
  interim.pause();
  XCTAssertTrue(interim.isPaused());
  interim.stepAfter(MILLIS_OF_A_CALL);
  XCTAssertEqual(interim.machine(0)->cycles(), cycles);
  interim.resume();
  XCTAssertFalse(interim.isPaused());
  for (SteppedInterim_iOS* room : { &interim, &neverPaused }) {
    room->stepAfter(STEP_MILLIS);
  }
  XCTAssertGreaterThan(interim.machine(0)->cycles(), cycles);
  XCTAssertEqual(interim.machine(0)->cycles(), neverPaused.machine(0)->cycles());
  XCTAssertEqual(interim.machine(1)->cycles(), neverPaused.machine(1)->cycles());
}

- (void)testKeepsTheTextTypedWhileItIsPausedForTheAltoToReadOnceItGoesOn {
  SteppedInterim_iOS     interim(xmsmallRun());
  std::set<unsigned int> idleFrames;
  interim.step();
  interim.stepToTheExecutive();
  for (int step = 0; step < IDLE_STEPS; step++) {
    interim.stepAfter(STEP_MILLIS);
    idleFrames.insert(frameHash(interim.screen()));
  }
  interim.pause();
  interim.input()->paste("alto");
  interim.resume();
  for (int step = 0; step < TYPING_STEPS; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqual(idleFrames.count(frameHash(interim.screen())), 0u);
}

- (void)testShowsTheScreenOfTheAltoATapFocusesAndKeepsTheRoomInThePanel {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  InfoView* const    panel = interim.panelInfoView();
  interim.stage()->resize(IPAD_LANDSCAPE, IPAD_LANDSCAPE, PIXELS_PER_POINT);
  XCTAssertTrue(interim.stage()->tap(middleOf(interim.stage()->placement().frameOf(1))));
  XCTAssertEqual(interim.shownMachine(), interim.machine(1));
  XCTAssertEqual(interim.screenView(), interim.machine(1)->screenView());
  XCTAssertEqual(interim.panelInfoView(), panel);
  interim.stage()->showOverview();
  XCTAssertEqual(interim.shownMachine(), interim.machine(1));
}

- (void)testGivesOnePointerThatIsOfNoAltoAndMovesTheMouseOfTheAltoTheRoomFocusesNowWithTheRoomLocked {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  Pointer*           pointer = interim.pointer();
  XCTAssertNotEqual(pointer, interim.machine(0)->runSession()->session()->pointer());
  XCTAssertNotEqual(pointer, interim.machine(1)->runSession()->session()->pointer());
  interim.stage()->resize(IPAD_LANDSCAPE, IPAD_LANDSCAPE, PIXELS_PER_POINT);
  XCTAssertTrue(interim.stage()->tap(middleOf(interim.stage()->placement().frameOf(1))));
  XCTAssertEqual(interim.pointer(), pointer);
  XCTAssertNotEqual(pointer, interim.machine(1)->runSession()->session()->pointer());
}

- (void)testRunsEachAltoOfARoomWithNoCableOnTheThreadOfItsLaneWithNoStepOfTheHost {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), musicAndXmsmallRoom(), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  NSDate*     giveUp = [NSDate dateWithTimeIntervalSinceNow:LANE_SECONDS];
  while ((interim.machine(0)->screenView().screenLayer.contents == nil || interim.machine(1)->screenView().screenLayer.contents == nil) && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:MAIN_QUEUE_POLL_SECONDS]];
  }
  XCTAssertNotNil(interim.machine(0)->screenView().screenLayer.contents);
  XCTAssertNotNil(interim.machine(1)->screenView().screenLayer.contents);
}

- (void)testRunsTheAltosOnTheCableOfARoomOnTheThreadOfTheirOneLaneWithNoStepOfTheHost {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), twoStationsRoom(), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  NSDate*     giveUp = [NSDate dateWithTimeIntervalSinceNow:LANE_SECONDS];
  while ((interim.machine(0)->screenView().screenLayer.contents == nil || interim.machine(1)->screenView().screenLayer.contents == nil) && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:MAIN_QUEUE_POLL_SECONDS]];
  }
  XCTAssertNotNil(interim.machine(0)->screenView().screenLayer.contents);
  XCTAssertNotNil(interim.machine(1)->screenView().screenLayer.contents);
}

- (void)testStopsTheAltosOnTheThreadsOfTheLanesWhileItIsPausedAndRunsThemOnAfterwards {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), musicAndXmsmallRoom(), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  untilTheAltoPasses(interim, 0);
  interim.pause();
  const long long cycles = interim.machine(0)->cycles();
  [NSThread sleepForTimeInterval:SECONDS_OF_SOME_FRAMES];
  XCTAssertGreaterThan(cycles, 0);
  XCTAssertEqual(interim.machine(0)->cycles(), cycles);
  interim.resume();
  untilTheAltoPasses(interim, cycles);
  XCTAssertGreaterThan(interim.machine(0)->cycles(), cycles);
}

- (void)testRunsNothingOfARoomThatWaitsUntilItBeginsThoughItShowsItsScreens {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), musicAndXmsmallRoom(), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, RoomOpening::WAITING, [[SoundEngineFake alloc] init], &logged);
  interim.showScreens();
  interim.step();
  [NSThread sleepForTimeInterval:SECONDS_OF_SOME_FRAMES];
  XCTAssertNotNil(interim.machine(0)->screenView().screenLayer.contents);
  XCTAssertEqual(interim.machine(0)->cycles(), 0);
  XCTAssertEqual(interim.machine(1)->cycles(), 0);
  interim.begin();
  untilTheAltoPasses(interim, 0);
  XCTAssertFalse(interim.isPaused());
  XCTAssertGreaterThan(interim.machine(0)->cycles(), 0);
}

- (void)testStopsTheThreadsOfTheLanesOnceItIsSwitchedOff {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), musicAndXmsmallRoom(), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  NSDate*     giveUp = [NSDate dateWithTimeIntervalSinceNow:LANE_SECONDS];
  while (![interim.machine(0)->cardView().statusLabel.text containsString:@"Mcycles/s"] && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:MAIN_QUEUE_POLL_SECONDS]];
  }
  interim.switchOff();
  const long long cycles = interim.machine(0)->cycles();
  [NSThread sleepForTimeInterval:SECONDS_OF_SOME_FRAMES];
  XCTAssertGreaterThan(cycles, 0);
  XCTAssertEqual(interim.machine(0)->cycles(), cycles);
}

- (void)testStepsTheAltosOnTheCableOfARoomAsOneLaneOnTheHostThreadWithOnePacer {
  SteppedInterim_iOS interim(twoStationsRoom());
  interim.stepAfter(STEP_MILLIS);
  interim.stepAfter(STEP_MILLIS);
  XCTAssertGreaterThan(interim.machine(0)->cycles(), 0);
  XCTAssertEqualWithAccuracy(interim.machine(0)->cycles(), interim.machine(1)->cycles(), interim.machine(0)->cycles() / 1000);
}

- (void)testStepsARoomOfOneOnTheHostThreadThoughAskedForLaneThreads {
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), Room(xmsmallRun()), StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  untilTheMainQueueIsDrained();
  XCTAssertNil(interim.screenView().screenLayer.contents);
  interim.step();
  XCTAssertNotNil(interim.screenView().screenLayer.contents);
}

- (void)testKnowsTheRunOfEachAltoOfTheRoomForTheCommandsTypeOffers {
  SteppedInterim_iOS interim(musicAndXmsmallRoom());
  XCTAssertEqual(interim.machine(0)->run().drive0(), std::string("contralto2/Disks/music.dsk"));
  XCTAssertEqual(interim.machine(1)->run().drive0(), std::string("contralto2/Disks/xmsmall.dsk"));
}

- (void)testOffersEachAltoOfTheTwoStationsTheCommandsItsRoomGivesIt {
  const Room         room = twoStationsRoom();
  SteppedInterim_iOS interim(twoStationsRoom());
  for (int machine = 0; machine < room.size(); machine++) {
    const std::vector<RunCommand>& given   = room.machine(machine).run().commands();
    const std::vector<RunCommand>& offered = interim.machine(machine)->run().commands();
    XCTAssertEqual(offered.size(), given.size());
    for (size_t command = 0; command < given.size() && command < offered.size(); command++) {
      XCTAssertEqual(offered[command].typed(), given[command].typed());
    }
  }
}

- (void)testOffersTheCommandsOfTheFocusedAltoOnlyInTheOverviewToo {
  SteppedInterim_iOS interim(twoStationsRoom());
  interim.stage()->resize(IPAD_LANDSCAPE, IPAD_LANDSCAPE, PIXELS_PER_POINT);
  XCTAssertTrue(interim.stage()->tap(middleOf(interim.stage()->placement().frameOf(1))));
  const std::vector<RunCommand>& given   = interim.machine(1)->run().commands();
  const std::vector<RunCommand>  offered = interim.offeredCommands();
  XCTAssertGreaterThan(given.size(), 0u);
  XCTAssertEqual(offered.size(), given.size());
  XCTAssertEqual(offered.at(0).typed(), given.at(0).typed());
  interim.stage()->showOverview();
  XCTAssertEqual(interim.offeredCommands().size(), given.size());
}

- (void)testShowsTheDescriptionOfTheRoomInThePanelAndEachAltoInACardOfItsOwn {
  const Room         room = twoStationsRoom();
  SteppedInterim_iOS interim(twoStationsRoom());
  NSString*          text = interim.panelInfoView().textView.text;
  XCTAssertTrue([text containsString:[NSString stringWithUTF8String:room.description().substr(0, room.description().find('.')).c_str()]], @"%@", text);
  for (int machine = 0; machine < room.size(); machine++) {
    AltoCardView* card = interim.machine(machine)->cardView();
    XCTAssertEqualObjects(card.nameLabel.text, [NSString stringWithUTF8String:room.machine(machine).label().c_str()]);
    XCTAssertFalse(card.altoPart.folded);
  }
}

- (void)testShowsTheOnlyAltoOfARunFocused {
  SteppedInterim_iOS interim(TestRuns::blank());
  XCTAssertTrue(interim.stage()->focused().has_value());
  XCTAssertEqual(interim.shownMachine(), interim.machine(0));
}

- (void)testTakesASnapshotOfTheRoomFromWhichItGoesOnWhereItWas {
  const Room         room = twoStationsRoom();
  SteppedInterim_iOS interim(room);
  interim.stepAfter(STEP_MILLIS);
  interim.stepAfter(STEP_MILLIS);
  const RoomSnapshot taken = interim.snapshot();
  SteppedInterim_iOS again(room, taken);
  XCTAssertEqual(taken.refusalFor(room), "");
  XCTAssertGreaterThan(again.machine(0)->cycles(), 0);
  XCTAssertEqual(again.machine(0)->cycles(), interim.machine(0)->cycles());
  XCTAssertEqual(again.machine(1)->cycles(), interim.machine(1)->cycles());
  again.stepAfter(STEP_MILLIS);
  again.stepAfter(STEP_MILLIS);
  XCTAssertGreaterThan(again.machine(0)->cycles(), interim.machine(0)->cycles());
  XCTAssertGreaterThan(again.machine(1)->cycles(), interim.machine(1)->cycles());
}

- (void)testPowersOneAltoOffAndOnWhileTheOtherOnItsCableGoesOn {
  SteppedInterim_iOS interim(twoStationsRoom());
  interim.stepAfter(STEP_MILLIS);
  interim.stepAfter(STEP_MILLIS);
  const long long    cycles = interim.machine(1)->cycles();
  AltoScreenView*    screen = interim.machine(0)->screenView();
  AltoCardView*      card   = interim.machine(0)->cardView();
  interim.powerOff(0);
  untilTheMainQueueIsDrained();
  XCTAssertTrue(interim.machine(0)->isOff());
  XCTAssertFalse(screen.powerOnButton.hidden);
  XCTAssertEqualObjects(card.statusLabel.text, @"Off");
  XCTAssertEqualObjects(card.activityView.chart.accessibilityLabel, @"The Alto is off.");
  XCTAssertNil(interim.machine(0)->titleView().speedView.figureLabel.text);
  interim.stepAfter(STEP_MILLIS);
  XCTAssertEqual(interim.machine(0)->cycles(), 0);
  XCTAssertGreaterThan(interim.machine(1)->cycles(), cycles);
  interim.powerOn(0);
  untilTheMainQueueIsDrained();
  interim.stepAfter(STEP_MILLIS);
  XCTAssertTrue(screen.powerOnButton.hidden);
  XCTAssertEqualObjects(card.statusLabel.text, @"Running");
  XCTAssertGreaterThan(interim.machine(0)->cycles(), 0);
}

- (void)testShowsTheAltoOfARunWhosePowerIsItsButtonOffAndBlackUntilItIsPoweredOn {
  SteppedInterim_iOS interim(TestRuns::powered(Run::BUTTON));
  XCTAssertFalse(interim.screenView().powerOnButton.hidden);
  XCTAssertNotNil(interim.screenView().screenLayer.contents);
  XCTAssertEqualObjects(interim.shownMachine()->cardView().statusLabel.text, @"Off");
  interim.stepAfter(STEP_MILLIS);
  XCTAssertEqual(interim.cycles(), 0);
  interim.powerOn(0);
  interim.stepAfter(STEP_MILLIS);
  interim.stepAfter(STEP_MILLIS);
  XCTAssertGreaterThan(interim.cycles(), 0);
}

- (void)testShowsNothingRunningOnAnAltoPoweredOffThoughItsLastFrameWasStillOnItsWay {
  SteppedInterim_iOS  interim(xmsmallRun());
  SteppedInterim_iOS* stepped = &interim;
  XCTAssertTrue(onAnotherThreadAndWait(^{
    stepped->stepAfter(STEP_MILLIS);
    stepped->shownMachine()->showHalt("Unimplemented task", 1234);
  }));
  interim.powerOff(0);
  untilTheMainQueueIsDrained();
  XCTAssertEqualObjects(interim.shownMachine()->cardView().statusLabel.text, @"Off");
  XCTAssertEqualObjects(interim.shownMachine()->cardView().activityView.chart.accessibilityLabel, @"The Alto is off.");
  XCTAssertFalse(interim.screenView().powerOnButton.hidden);
}

- (void)testTakesASnapshotOfARoomWithAnAltoOffWhichOpensOff {
  const Room         room = twoStationsRoom();
  SteppedInterim_iOS interim(room);
  interim.stepAfter(STEP_MILLIS);
  interim.powerOff(0);
  const RoomSnapshot taken = interim.snapshot();
  SteppedInterim_iOS again(room, taken);
  XCTAssertTrue(again.machine(0)->isOff());
  XCTAssertFalse(again.machine(0)->screenView().powerOnButton.hidden);
  XCTAssertFalse(again.machine(1)->isOff());
}

- (void)testTakesASnapshotOfARoomWhoseLanesRunOnTheirThreads {
  const Room  room = twoStationsRoom();
  LogSinkSpy  logged;
  Interim_iOS interim(InterimBundle::installedPROMs(), room, StartFromScratch(InterimBundle::restrictedFolder()), RoomThreads::LANES, [[SoundEngineFake alloc] init], &logged);
  [NSThread sleepForTimeInterval:SECONDS_OF_SOME_FRAMES];
  XCTAssertEqual(interim.snapshot().refusalFor(room), "");
  const long long cycles = interim.machine(0)->cycles();
  [NSThread sleepForTimeInterval:SECONDS_OF_SOME_FRAMES];
  XCTAssertGreaterThan(interim.machine(0)->cycles(), cycles);
}

@end
