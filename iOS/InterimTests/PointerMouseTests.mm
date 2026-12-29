#import "AltoScreenView.h"
#import "PointerMouse.h"

#import <XCTest/XCTest.h>

#include "MouseMicrocodeFake.hpp"
#include "audio/AudioDAC.hpp"
#include "display/FrameBuffer.hpp"
#include "input/HostPointer.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"
#include "input/NoPointer.hpp"
#include "input/PacedInput.hpp"
#include "memory/XMMainMemory.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <memory>

static const int    FRAMES                      = 10;
static const int    FRAME_POLLS                 = 400;
static const CGRect PAGE_AROUND_THE_SCREEN      = { { 0, 0 }, { 1400, 1800 } };
static const CGRect TWICE_THE_ALTO_SCREEN_WIDER = { { 0, 0 }, { 1312, 1616 } };

@interface HoverFake : UIHoverGestureRecognizer
@property(nonatomic) CGPoint                  location;
@property(nonatomic) UIGestureRecognizerState state;
@end

@implementation HoverFake

@synthesize state = _state;

- (CGPoint)locationInView:(UIView*)view {
  return self.location;
}

@end

@interface TouchFake : UITouch
@property(nonatomic) CGPoint location;
@end

@implementation TouchFake

- (CGPoint)locationInView:(UIView*)view {
  return self.location;
}

@end

@interface PointerMouseTests : XCTestCase
@end

@implementation PointerMouseTests {
  FrameBuffer                        _frame;
  InputDevices                       _devices;
  std::unique_ptr<FrameBufferScreen> _screen;
  std::unique_ptr<AudioDAC>          _dac;
  std::unique_ptr<XMMainMemory>      _mainMemory;
  std::unique_ptr<MouseLocation>     _mouseLocation;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<MouseFollower>     _mouseFollower;
  std::shared_ptr<HostPointer>       _pointer;
  UIView*                            _page;
  AltoScreenView*                    _screenView;
  PointerMouse*                      _mouse;
}

- (void)setUp {
  _screen           = std::make_unique<FrameBufferScreen>(&_frame);
  _dac              = std::make_unique<AudioDAC>(&_devices);
  _mainMemory       = std::make_unique<XMMainMemory>(_dac.get());
  _mouseLocation    = std::make_unique<MouseLocation>(_mainMemory.get());
  _paced            = std::make_unique<PacedInput>(&_devices);
  _mouseFollower    = std::make_unique<MouseFollower>(_mouseLocation.get(), _paced.get());
  _pointer          = std::make_shared<HostPointer>(_mouseLocation.get(), _mouseFollower.get(), _screen->width(), _screen->height());
  _screenView       = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _screenView.frame = TWICE_THE_ALTO_SCREEN_WIDER;
  [_screenView layoutIfNeeded];
  _page = [[UIView alloc] initWithFrame:PAGE_AROUND_THE_SCREEN];
  [_page addSubview:_screenView];
  _mouse = [[PointerMouse alloc] initWithPage:_page screenView:_screenView pointer:_pointer];
}

- (void)testMovesTheAltoMouseUnderTheHoveringPointer {
  [self hoverAt:CGPointMake(50 + 200, 300)];
  [self checkAltoMouseIsAtX:100 y:150];
}

- (void)testLeavesTheAltoMouseWhereItIsWhenIPadOSStopsFollowingThePointerAndPlacesItAtZero {
  [self hoverAt:CGPointMake(50 + 200, 300)];
  [self checkAltoMouseIsAtX:100 y:150];
  [self hoverAt:CGPointZero state:UIGestureRecognizerStateCancelled];
  [self checkAltoMouseIsAtX:100 y:150];
  [self hoverAt:CGPointZero state:UIGestureRecognizerStateEnded];
  [self checkAltoMouseIsAtX:100 y:150];
}

- (void)testLeavesTheAltoMouseAloneWhileItsScreenIsOnAnotherPage {
  [self hoverAt:CGPointMake(50 + 200, 300)];
  [_screenView removeFromSuperview];
  [self hoverAt:CGPointMake(50 + 20, 40)];
  [self checkAltoMouseIsAtX:100 y:150];
}

- (void)testFollowsThePointerWhileAMouseButtonIsDown {
  TouchFake* touch = [[TouchFake alloc] init];
  touch.location = CGPointMake(50 + 20, 40);
  [_mouse touchesBegan:[NSSet setWithObject:touch] withEvent:[[UIEvent alloc] init]];
  [self checkAltoMouseIsAtX:10 y:20];
  touch.location = CGPointMake(50 + 400, 600);
  [_mouse touchesMoved:[NSSet setWithObject:touch] withEvent:[[UIEvent alloc] init]];
  [self checkAltoMouseIsAtX:200 y:300];
}

- (void)testKeepsTheAltoMouseOnTheScreenWhenThePointerIsOutOfIt {
  [self hoverAt:CGPointMake(10, -5)];
  [self checkAltoMouseIsAtX:0 y:0];
  [self hoverAt:CGPointMake(1300, 1710)];
  [self checkAltoMouseIsAtX:605 y:807];
}

- (void)testHearsThePointerOnAllThePageSoTheAltoMouseReachesTheEdgesAndComesBackWithIt {
  NSUInteger hovers = 0;
  for (UIGestureRecognizer* recognizer in _page.gestureRecognizers) {
    hovers += [recognizer isKindOfClass:UIHoverGestureRecognizer.class] ? 1 : 0;
  }
  XCTAssertEqual(hovers, 1u);
  XCTAssertTrue([_page.gestureRecognizers containsObject:_mouse]);
}

- (void)testKeepsThePointerItMovesForAsLongAsItLasts {
  _pointer.reset();
  [self hoverAt:CGPointMake(50 + 200, 300)];
  [self checkAltoMouseIsAtX:100 y:150];
}

- (void)testListensToThePointerAndNotToTheFingers {
  XCTAssertEqualObjects(_mouse.allowedTouchTypes, @[ @(UITouchTypeIndirectPointer) ]);
}

- (void)testHidesThePointerOfTheIPadOverTheScreen {
  UIPointerInteraction* interaction = (UIPointerInteraction*) _screenView.interactions.lastObject;
  XCTAssertTrue([interaction isKindOfClass:UIPointerInteraction.class]);
  XCTAssertEqualObjects([interaction.delegate pointerInteraction:interaction styleForRegion:[UIPointerRegion regionWithRect:_screenView.bounds identifier:nil]],
                        [UIPointerStyle hiddenPointerStyle]);
}

- (void)testShowsThePointerOfTheIPadOverTheScreenOfAnAltoThatIsOffToReachItsButton {
  UIPointerInteraction* interaction = (UIPointerInteraction*) _screenView.interactions.lastObject;
  [_screenView showPower:NO];
  XCTAssertNil([interaction.delegate pointerInteraction:interaction styleForRegion:[UIPointerRegion regionWithRect:_screenView.bounds identifier:nil]]);
}

- (void)hoverAt:(CGPoint)location {
  [self hoverAt:location state:UIGestureRecognizerStateChanged];
}

- (void)hoverAt:(CGPoint)location state:(UIGestureRecognizerState)state {
  HoverFake* hover = [[HoverFake alloc] init];
  hover.location = location;
  hover.state    = state;
  [_mouse pointerHovered:hover];
}

- (void)checkAltoMouseIsAtX:(int)x y:(int)y {
  MouseMicrocodeFake microcode(_devices.mouse(), _mainMemory.get());
  for (int frame = 0; frame < FRAMES; frame++) {
    _mouseFollower->step();
    microcode.pollAfterEachMRTWakeup(_paced->mouseHand(), FRAME_POLLS);
  }
  XCTAssertEqual(_mouseLocation->x(), x);
  XCTAssertEqual(_mouseLocation->y(), y);
}

- (void)testHidesThePointerOverTheScreenOfTheAltoTheRoomFocusesOnly {
  AltoScreenView* focused = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  [_mouse followScreenView:focused pointer:_pointer];
  XCTAssertEqual(_screenView.interactions.count, 0u);
  XCTAssertTrue([focused.interactions.lastObject isKindOfClass:UIPointerInteraction.class]);
}

- (void)testLeavesEveryAltoMouseAloneInTheOverviewOfARoom {
  [_mouse followScreenView:nil pointer:std::make_shared<NoPointer>()];
  [self hoverAt:CGPointMake(50 + 200, 300)];
  [self checkAltoMouseIsAtX:0 y:0];
}

@end
