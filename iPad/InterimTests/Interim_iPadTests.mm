#import "InterimBundle.hpp"
#import "Interim_iPad.hpp"
#import "AltoScreenView.h"
#import "InfoView.h"

#import <XCTest/XCTest.h>

#include "Run.hpp"
#include "RunJSON.hpp"
#include "files/RunFolderFiles.hpp"
#include "hashing/FNV1a.hpp"

#include <set>
#include <string>

static const double       STEP_MILLIS           = 50;
static const int          STEPS_TO_EXECUTIVE    = 204;
static const long long    EXECUTIVE_CYCLES      = 60000000;
static const long long    PACER_ROUNDING_CYCLES = 1;
static const unsigned int CONTRALTO_2_EXECUTIVE = 0xF18CF414u;

static const int          IDLE_STEPS            = 40;
static const int          TYPING_STEPS          = 20;
static const int          STEPS_WITH_NO_PACK    = 20;
static const char* const  XMSMALL_RUN           = "xmsmall.json";
static const char* const  MUSIC_RUN             = "music.json";

static Run bundledRun(const std::string& file) {
  return RunJSON::read(file, RunFolderFiles(InterimBundle::runFolder()).text(file));
}

static Run xmsmallRun() {
  return bundledRun(XMSMALL_RUN);
}

static Run runWithNoPack() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", "", "", false);
}

static const int          STEPS_TO_MEASURE      = 21;
static const int          SMALL_MOVES           = 50;
static const int          MOUSE_STEPS           = 4;

class SteppedInterim_iPad : public Interim_iPad {
private:
  double _nowMillis;

public:
  explicit SteppedInterim_iPad(const Run& run) :
    Interim_iPad(InterimBundle::promFolder(), run, InterimBundle::restrictedFolder()),
    _nowMillis(0)
  {
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void stepAfter(double millis) {
    _nowMillis += millis;
    step();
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

@interface Interim_iPadTests : XCTestCase
@end

@implementation Interim_iPadTests

- (void)testShowsTheFrameInItsScreenViewAtEachStep {
  SteppedInterim_iPad interim(xmsmallRun());
  XCTAssertNil(interim.screenView().screenLayer.contents);
  interim.step();
  XCTAssertNotNil(interim.screenView().screenLayer.contents);
}

- (void)testShowsItsRunInItsInfoView {
  SteppedInterim_iPad interim(xmsmallRun());
  XCTAssertTrue([interim.infoView().textView.text hasPrefix:[NSString stringWithUTF8String:xmsmallRun().name().c_str()]]);
  XCTAssertEqualObjects(interim.infoView().statusLabel.text, @"Running.");
}

- (void)testShowsTheSpeedOfTheAltoInItsInfoViewOnceItIsMeasured {
  SteppedInterim_iPad interim(xmsmallRun());
  interim.step();
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertTrue([interim.infoView().statusLabel.text hasPrefix:@"Running at "], @"%@", interim.infoView().statusLabel.text);
}

- (void)testShowsItsRunInTheInfoViewOfThePanelToo {
  SteppedInterim_iPad interim(xmsmallRun());
  XCTAssertNotEqual(interim.panelInfoView(), interim.infoView());
  XCTAssertEqualObjects(interim.panelInfoView().textView.text, interim.infoView().textView.text);
  XCTAssertEqualObjects(interim.panelInfoView().statusLabel.text, @"Running.");
}

- (void)testShowsTheSpeedOfTheAltoInTheInfoViewOfThePanelToo {
  SteppedInterim_iPad interim(xmsmallRun());
  interim.step();
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualObjects(interim.panelInfoView().statusLabel.text, interim.infoView().statusLabel.text);
}

- (void)testShowsWhereTheAltoHaltedInBothInfoViews {
  SteppedInterim_iPad interim(xmsmallRun());
  interim.showHalt("Unimplemented task", 1234);
  XCTAssertTrue([interim.infoView().statusLabel.text hasPrefix:@"Halted at cycle 1234"], @"%@", interim.infoView().statusLabel.text);
  XCTAssertEqualObjects(interim.panelInfoView().statusLabel.text, interim.infoView().statusLabel.text);
}

- (void)testBootsXmsmallToTheSameExecutiveFrameAsContrAlto2 {
  SteppedInterim_iPad interim(xmsmallRun());
  interim.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualWithAccuracy(interim.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  XCTAssertEqual(frameHash(interim.screen()), CONTRALTO_2_EXECUTIVE);
}

- (void)testShowsTheCursorAtTheSamePlaceAfterALongMoveOrManySmallOnesOrFollowingAPointThere {
  SteppedInterim_iPad longMove(xmsmallRun());
  SteppedInterim_iPad smallMoves(xmsmallRun());
  SteppedInterim_iPad followed(xmsmallRun());
  for (SteppedInterim_iPad* interim : { &longMove, &smallMoves, &followed }) {
    interim->step();
    for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
      interim->stepAfter(STEP_MILLIS);
    }
  }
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
  XCTAssertNotEqual(frameHash(longMove.screen()), CONTRALTO_2_EXECUTIVE);
  XCTAssertEqual(frameHash(smallMoves.screen()), frameHash(longMove.screen()));
  XCTAssertEqual(frameHash(followed.screen()), frameHash(longMove.screen()));
}

- (void)testMovesTheAltoMouseWithAFingerFromWhereThePointerLeftItAndNotBack {
  SteppedInterim_iPad pointed(xmsmallRun());
  SteppedInterim_iPad dragged(xmsmallRun());
  for (SteppedInterim_iPad* interim : { &pointed, &dragged }) {
    interim->step();
    for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
      interim->stepAfter(STEP_MILLIS);
    }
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
  SteppedInterim_iPad    interim(xmsmallRun());
  std::set<unsigned int> idleFrames;
  interim.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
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


- (void)testBootsTheMusicRunOnTheAltoI {
  SteppedInterim_iPad interim(bundledRun(MUSIC_RUN));
  interim.step();
  const unsigned int blank = frameHash(interim.screen());
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualWithAccuracy(interim.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  XCTAssertNotEqual(frameHash(interim.screen()), blank);
  [self attachScreenOf:interim named:@"music-on-the-alto-i"];
}

- (void)testRunsARunWithNoPackThoughTheAltoBootsNothing {
  SteppedInterim_iPad interim(runWithNoPack());
  interim.step();
  for (int step = 0; step < STEPS_WITH_NO_PACK; step++) {
    interim.stepAfter(STEP_MILLIS);
  }
  XCTAssertGreaterThan(interim.cycles(), 0);
}

- (void)attachScreenOf:(const Interim_iPad&)interim named:(NSString*)name {
  XCTAttachment* attachment = [XCTAttachment attachmentWithImage:[UIImage imageWithCGImage:(__bridge CGImageRef) interim.screenView().screenLayer.contents]];
  attachment.name     = name;
  attachment.lifetime = XCTAttachmentLifetimeKeepAlways;
  [self addAttachment:attachment];
}

@end
