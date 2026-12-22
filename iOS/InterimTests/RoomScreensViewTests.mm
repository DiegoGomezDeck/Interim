#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AudioSinkSpy.hpp"
#import "FocusableMachineSpy.hpp"
#import "PageGeometry.hpp"
#import "RoomScreensView.h"

#import <XCTest/XCTest.h>

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomView.hpp"

#include <memory>

static const PageSize ALTO_SCREEN(606, 808);
static const double   SCREEN_GAP    = 8;
static const double   NO_CAPTION    = 0;
static const CGRect   IPAD_11_PAGE  = { { 0, 0 }, { 1194, 834 } };
static const CGRect   FREE_OF_PANEL = { { 40, 0 }, { 1154, 600 } };
static const CGFloat  ROUNDING      = 0.01;

@interface RoomScreensFocusRecorder : NSObject <RoomScreensViewDelegate>

@property(nonatomic, readonly) NSInteger changes;

@end

@implementation RoomScreensFocusRecorder

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens {
  _changes++;
}

@end

@interface RoomScreensViewTests : XCTestCase
@end

@implementation RoomScreensViewTests {
  FocusableMachineSpy        _first;
  FocusableMachineSpy        _second;
  AudioSinkSpy               _speaker;
  std::unique_ptr<RoomFocus> _focus;
  std::unique_ptr<RoomView>  _roomView;
  AltoScreenFake             _screen;
  AltoScreenView*            _firstScreen;
  AltoScreenView*            _secondScreen;
  RoomScreensFocusRecorder*  _recorder;
  RoomScreensView*           _view;
}

- (void)setUp {
  _focus             = std::make_unique<RoomFocus>(std::vector<FocusableMachine*>{ &_first, &_second }, &_speaker);
  _roomView          = std::make_unique<RoomView>(_focus.get(), 2, PageRect(0, 0, 0, 0), ALTO_SCREEN, SCREEN_GAP, NO_CAPTION);
  _firstScreen       = [[AltoScreenView alloc] initWithScreen:&_screen];
  _secondScreen      = [[AltoScreenView alloc] initWithScreen:&_screen];
  _recorder          = [[RoomScreensFocusRecorder alloc] init];
  _view              = [[RoomScreensView alloc] initWithScreenViews:@[_firstScreen, _secondScreen] view:_roomView.get()];
  _view.delegate     = _recorder;
  _view.frame        = IPAD_11_PAGE;
  [_view layoutIfNeeded];
}

- (void)testShowsTheScreenOfEveryAltoOfTheRoom {
  XCTAssertEqual(_firstScreen.superview, _view);
  XCTAssertEqual(_secondScreen.superview, _view);
}

- (void)testLetsTheBackgroundOfThePageShowAroundTheScreens {
  XCTAssertEqualObjects(_view.backgroundColor, UIColor.clearColor);
}

- (void)testPlacesEachScreenWhereTheRoomViewPutsItOnItsBounds {
  [self checkScreen:_firstScreen isAt:_roomView->frameOf(0)];
  [self checkScreen:_secondScreen isAt:_roomView->frameOf(1)];
}

- (void)testTakesThePageFreeOfThePanels {
  XCTAssertTrue(CGRectEqualToRect([_view frameInPage:IPAD_11_PAGE free:FREE_OF_PANEL], FREE_OF_PANEL));
}

- (void)testFocusesTheAltoTappedAndPlacesTheScreensAgainAndSaysSo {
  [_view tapAt:[self middleOf:_secondScreen]];
  XCTAssertEqual(_roomView->focused().value_or(-1), 1);
  XCTAssertEqual(_recorder.changes, 1);
  [_view layoutIfNeeded];
  [self checkScreen:_secondScreen isAt:_roomView->frameOf(1)];
  [self checkScreen:_firstScreen isAt:_roomView->frameOf(0)];
}

- (void)testSaysNothingOfATapOnTheFocusedAlto {
  [_view tapAt:[self middleOf:_firstScreen]];
  [_view layoutIfNeeded];
  [_view tapAt:[self middleOf:_firstScreen]];
  XCTAssertEqual(_roomView->focused().value_or(-1), 0);
  XCTAssertEqual(_recorder.changes, 1);
}

- (void)testGoesBackToTheOverviewAndSaysSo {
  [_view tapAt:[self middleOf:_secondScreen]];
  [_view showOverview];
  XCTAssertTrue(_roomView->showsOverview());
  XCTAssertEqual(_recorder.changes, 2);
  [_view layoutIfNeeded];
  [self checkScreen:_secondScreen isAt:_roomView->frameOf(1)];
}

- (void)testKeepsThePixelPerfectScreenOfAThumbnailInsideIt {
  [_view tapAt:[self middleOf:_secondScreen]];
  [_secondScreen showPixelPerfect];
  [_view layoutIfNeeded];
  [_view tapAt:[self middleOf:_firstScreen]];
  [_view layoutIfNeeded];
  [_secondScreen layoutIfNeeded];
  XCTAssertTrue(CGRectContainsRect(CGRectInset(_secondScreen.bounds, -ROUNDING, -ROUNDING), _secondScreen.screenLayer.frame), @"%@ in %@", NSStringFromCGRect(_secondScreen.screenLayer.frame), NSStringFromCGRect(_secondScreen.bounds));
}

- (void)testListensForTapsOnTheRoom {
  XCTAssertEqual(_view.gestureRecognizers.count, (NSUInteger) 1);
  XCTAssertTrue([_view.gestureRecognizers.firstObject isKindOfClass:UITapGestureRecognizer.class]);
}

- (CGPoint)middleOf:(UIView*)screen {
  return CGPointMake(CGRectGetMidX(screen.frame), CGRectGetMidY(screen.frame));
}

- (void)checkScreen:(AltoScreenView*)screen isAt:(const PageRect&)frame {
  XCTAssertTrue(CGRectEqualToRect(screen.frame, PageGeometry::cgRectOf(frame)), @"%@", NSStringFromCGRect(screen.frame));
}

@end
