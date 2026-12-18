#import "HardwareMouse.h"

@import GameController;
@import XCTest;

@interface MouseButtonFake : NSObject
@property(nonatomic, copy) GCControllerButtonValueChangedHandler pressedChangedHandler;
@end

@implementation MouseButtonFake
@end

@interface MouseInputFake : NSObject
@property(nonatomic, copy) GCMouseMoved     mouseMovedHandler;
@property(nonatomic) MouseButtonFake*       leftButton;
@property(nonatomic) MouseButtonFake*       middleButton;
@property(nonatomic) MouseButtonFake*       rightButton;
@end

@implementation MouseInputFake
@end

@interface MouseFake : NSObject
@property(nonatomic) MouseInputFake* mouseInput;
@end

@implementation MouseFake
@end

@interface HardwareMouseTests : XCTestCase <HardwareMouseListener>
@end

@implementation HardwareMouseTests {
  NSMutableArray<NSString*>* _heard;
  MouseInputFake*            _input;
  HardwareMouse*             _mouse;
}

- (void)setUp {
  _heard              = [NSMutableArray array];
  _input              = [[MouseInputFake alloc] init];
  _input.leftButton   = [[MouseButtonFake alloc] init];
  _input.middleButton = [[MouseButtonFake alloc] init];
  _input.rightButton  = [[MouseButtonFake alloc] init];
  _mouse              = [[HardwareMouse alloc] initWithListener:self];
  MouseFake* mouse = [[MouseFake alloc] init];
  mouse.mouseInput = _input;
  [NSNotificationCenter.defaultCenter postNotificationName:GCMouseDidConnectNotification object:mouse];
}

- (void)testTellsTheMovesOfAMouseThatConnectsWithDownPositive {
  _input.mouseMovedHandler((id) _input, 3, 2);
  XCTAssertEqualObjects(_heard, @[ @"moved 3 -2" ]);
}

- (void)testTellsThePressesAndReleasesOfItsThreeButtons {
  for (MouseButtonFake* button in @[ _input.leftButton, _input.middleButton, _input.rightButton ]) {
    button.pressedChangedHandler((id) button, 1, YES);
    button.pressedChangedHandler((id) button, 0, NO);
  }
  NSArray* expected = @[ @"left 1", @"left 0", @"middle 1", @"middle 0", @"right 1", @"right 0" ];
  XCTAssertEqualObjects(_heard, expected);
}

- (void)testReleasesItsThreeButtonsWhenTheMouseIsUnplugged {
  [NSNotificationCenter.defaultCenter postNotificationName:GCMouseDidDisconnectNotification object:nil];
  NSArray* expected = @[ @"left 0", @"middle 0", @"right 0" ];
  XCTAssertEqualObjects(_heard, expected);
}

- (void)mouseMovedByX:(double)dx y:(double)dy {
  [_heard addObject:[NSString stringWithFormat:@"moved %g %g", dx, dy]];
}

- (void)mouseLeftButtonPressed:(BOOL)pressed {
  [_heard addObject:[NSString stringWithFormat:@"left %d", pressed]];
}

- (void)mouseMiddleButtonPressed:(BOOL)pressed {
  [_heard addObject:[NSString stringWithFormat:@"middle %d", pressed]];
}

- (void)mouseRightButtonPressed:(BOOL)pressed {
  [_heard addObject:[NSString stringWithFormat:@"right %d", pressed]];
}

@end
