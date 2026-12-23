#import "HelpView.h"

#import <XCTest/XCTest.h>

static NSString* const      PRESS_THE_BUTTON = @"document.querySelector('button.type').click()";
static const NSTimeInterval ANSWER_SECONDS  = 10;

@interface HelpTypingRecorder : NSObject <HelpViewDelegate>

@property(nonatomic, readonly) NSString*     text;
@property(nonatomic, readonly) NSInteger     machine;
@property(nonatomic, readonly) NSString*     demo;
@property(nonatomic) XCTestExpectation*      asked;

@end

@implementation HelpTypingRecorder

- (void)helpView:(HelpView*)helpView didAskToType:(NSString*)text onMachine:(NSInteger)machine {
  _text    = text;
  _machine = machine;
  [self.asked fulfill];
}

- (void)helpView:(HelpView*)helpView didAskToOpen:(NSString*)demo {
  _demo = demo;
}

@end

@interface HelpViewTests : XCTestCase
@end

@implementation HelpViewTests {
  HelpTypingRecorder* _recorder;
  HelpView*           _view;
}

- (void)setUp {
  _recorder      = [[HelpTypingRecorder alloc] init];
  _view          = [[HelpView alloc] initWithPage:"<button class=\"type\">Ftp</button><script>document.querySelector('button').onclick = function() { window.webkit.messageHandlers.type.postMessage({ machine: 1, typed: 'Ftp\\r' }); };</script>"
                                           folder:"/"];
  _view.delegate = _recorder;
  _view.frame    = CGRectMake(0, 0, 300, 400);
  [_view layoutIfNeeded];
}

- (void)testShowsItsPageOverItsWholeFrameAndLetsThePanelShowThrough {
  XCTAssertTrue(CGRectEqualToRect(_view.webView.frame, _view.bounds), @"%@", NSStringFromCGRect(_view.webView.frame));
  XCTAssertFalse(_view.webView.opaque);
  XCTAssertEqual(CGColorGetAlpha(_view.webView.backgroundColor.CGColor), 0);
}

- (void)testAsksToTypeWhatTheButtonPressedInThePageSays {
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:_view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  _recorder.asked = [self expectationWithDescription:@"asked to type"];
  [_view.webView evaluateJavaScript:PRESS_THE_BUTTON completionHandler:nil];
  [self waitForExpectations:@[_recorder.asked] timeout:ANSWER_SECONDS];
  XCTAssertEqualObjects(_recorder.text, @"Ftp\r");
  XCTAssertEqual(_recorder.machine, 1);
}

- (void)testAsksToOpenTheDemoTheLinkOfThePageSays {
  [_view takeDemo:@"runs/keytest.json"];
  XCTAssertEqualObjects(_recorder.demo, @"runs/keytest.json");
}

- (void)testLetsGoOfItsPageWithTheRoom {
  __weak HelpView* weakView = nil;
  @autoreleasepool {
    HelpView* view = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
    weakView       = view;
  }
  XCTAssertNil(weakView);
}

@end
