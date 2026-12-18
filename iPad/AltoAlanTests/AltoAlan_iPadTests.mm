#import "AltoAlanBundle.hpp"
#import "AltoAlan_iPad.hpp"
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
  return RunJSON::read(file, RunFolderFiles(AltoAlanBundle::runFolder()).text(file));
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

class SteppedAltoAlan_iPad : public AltoAlan_iPad {
private:
  double _nowMillis;

public:
  explicit SteppedAltoAlan_iPad(const Run& run) :
    AltoAlan_iPad(AltoAlanBundle::promFolder(), run, AltoAlanBundle::restrictedFolder()),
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

@interface AltoAlan_iPadTests : XCTestCase
@end

@implementation AltoAlan_iPadTests

- (void)testShowsTheFrameInItsScreenViewAtEachStep {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  XCTAssertNil(altoAlan.screenView().screenLayer.contents);
  altoAlan.step();
  XCTAssertNotNil(altoAlan.screenView().screenLayer.contents);
}

- (void)testShowsItsRunInItsInfoView {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  XCTAssertTrue([altoAlan.infoView().textView.text hasPrefix:[NSString stringWithUTF8String:xmsmallRun().name().c_str()]]);
  XCTAssertEqualObjects(altoAlan.infoView().statusLabel.text, @"Running.");
}

- (void)testShowsTheSpeedOfTheAltoInItsInfoViewOnceItIsMeasured {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertTrue([altoAlan.infoView().statusLabel.text hasPrefix:@"Running at "], @"%@", altoAlan.infoView().statusLabel.text);
}

- (void)testShowsItsRunInTheInfoViewOfThePanelToo {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  XCTAssertNotEqual(altoAlan.panelInfoView(), altoAlan.infoView());
  XCTAssertEqualObjects(altoAlan.panelInfoView().textView.text, altoAlan.infoView().textView.text);
  XCTAssertEqualObjects(altoAlan.panelInfoView().statusLabel.text, @"Running.");
}

- (void)testShowsTheSpeedOfTheAltoInTheInfoViewOfThePanelToo {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_MEASURE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualObjects(altoAlan.panelInfoView().statusLabel.text, altoAlan.infoView().statusLabel.text);
}

- (void)testShowsWhereTheAltoHaltedInBothInfoViews {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  altoAlan.showHalt("Unimplemented task", 1234);
  XCTAssertTrue([altoAlan.infoView().statusLabel.text hasPrefix:@"Halted at cycle 1234"], @"%@", altoAlan.infoView().statusLabel.text);
  XCTAssertEqualObjects(altoAlan.panelInfoView().statusLabel.text, altoAlan.infoView().statusLabel.text);
}

- (void)testBootsXmsmallToTheSameExecutiveFrameAsContrAlto2 {
  SteppedAltoAlan_iPad altoAlan(xmsmallRun());
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualWithAccuracy(altoAlan.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  XCTAssertEqual(frameHash(altoAlan.screen()), CONTRALTO_2_EXECUTIVE);
}

- (void)testShowsTheCursorAtTheSamePlaceAfterALongMoveOrManySmallOnesOrFollowingAPointThere {
  SteppedAltoAlan_iPad longMove(xmsmallRun());
  SteppedAltoAlan_iPad smallMoves(xmsmallRun());
  SteppedAltoAlan_iPad followed(xmsmallRun());
  for (SteppedAltoAlan_iPad* altoAlan : { &longMove, &smallMoves, &followed }) {
    altoAlan->step();
    for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
      altoAlan->stepAfter(STEP_MILLIS);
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
  SteppedAltoAlan_iPad pointed(xmsmallRun());
  SteppedAltoAlan_iPad dragged(xmsmallRun());
  for (SteppedAltoAlan_iPad* altoAlan : { &pointed, &dragged }) {
    altoAlan->step();
    for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
      altoAlan->stepAfter(STEP_MILLIS);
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
  SteppedAltoAlan_iPad   altoAlan(xmsmallRun());
  std::set<unsigned int> idleFrames;
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  for (int step = 0; step < IDLE_STEPS; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
    idleFrames.insert(frameHash(altoAlan.screen()));
  }
  for (const UIKeyboardHIDUsage usage : { UIKeyboardHIDUsageKeyboardA, UIKeyboardHIDUsageKeyboardL, UIKeyboardHIDUsageKeyboardT, UIKeyboardHIDUsageKeyboardO }) {
    altoAlan.input()->keyDown((int) usage);
    altoAlan.input()->keyUp((int) usage);
  }
  for (int step = 0; step < TYPING_STEPS; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqual(idleFrames.count(frameHash(altoAlan.screen())), 0u);
  [self attachScreenOf:altoAlan named:@"typed-at-the-executive"];
}


- (void)testBootsTheMusicRunOnTheAltoI {
  SteppedAltoAlan_iPad altoAlan(bundledRun(MUSIC_RUN));
  altoAlan.step();
  const unsigned int blank = frameHash(altoAlan.screen());
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualWithAccuracy(altoAlan.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  XCTAssertNotEqual(frameHash(altoAlan.screen()), blank);
  [self attachScreenOf:altoAlan named:@"music-on-the-alto-i"];
}

- (void)testRunsARunWithNoPackThoughTheAltoBootsNothing {
  SteppedAltoAlan_iPad altoAlan(runWithNoPack());
  altoAlan.step();
  for (int step = 0; step < STEPS_WITH_NO_PACK; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertGreaterThan(altoAlan.cycles(), 0);
}

- (void)attachScreenOf:(const AltoAlan_iPad&)altoAlan named:(NSString*)name {
  XCTAttachment* attachment = [XCTAttachment attachmentWithImage:[UIImage imageWithCGImage:(__bridge CGImageRef) altoAlan.screenView().screenLayer.contents]];
  attachment.name     = name;
  attachment.lifetime = XCTAttachmentLifetimeKeepAlways;
  [self addAttachment:attachment];
}

@end
