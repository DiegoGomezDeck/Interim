#import "QuestionViewController.h"
#import "RoomPalette.h"

#import <XCTest/XCTest.h>

static NSString* const       PACKS       = @"The app was built without music.dsk.";
static const CGRect          IPHONE_PAGE = { { 0, 0 }, { 440, 956 } };
static const CGRect          LOW_PAGE    = { { 0, 0 }, { 667, 200 } };
static const CGFloat         WIDEST      = 340;
static const CGFloat         LEAST_TOUCH = 44;
static const CGFloat         ROUNDING    = 0.5;
static const NSTimeInterval  LIMIT       = 5;

@interface QuestionViewControllerTests : XCTestCase
@end

@implementation QuestionViewControllerTests {
  UIWindow*               _window;
  QuestionViewController* _question;
  int                     _confirmed;
  int                     _cancelled;
}

- (void)setUp {
  __weak QuestionViewControllerTests* weakSelf = self;
  _question = [[QuestionViewController alloc] initWithTitle:@"Power off Alan?" message:@"Whatever it has in memory is lost."];
  [_question offer:@"Cancel" andThen:^{
    [weakSelf cancelled];
  }];
  [_question offerFirst:@"Power off" andThen:^{
    [weakSelf confirmed];
  }];
}

- (void)confirmed {
  _confirmed++;
}

- (void)cancelled {
  _cancelled++;
}

- (void)layOut:(QuestionViewController*)question in:(CGRect)page {
  question.view.frame = page;
  [question.view setNeedsLayout];
  [question.view layoutIfNeeded];
}

- (void)testSaysItsQuestionAndWhatHappens {
  XCTAssertEqualObjects(_question.title, @"Power off Alan?");
  XCTAssertEqualObjects(_question.message, @"Whatever it has in memory is lost.");
  [_question loadViewIfNeeded];
  XCTAssertEqualObjects(_question.titleLabel.text, @"Power off Alan?");
  XCTAssertEqualObjects(_question.messageLabel.text, @"Whatever it has in memory is lost.");
}

- (void)testShowsOtherWordsOnceItIsUp {
  [_question loadViewIfNeeded];
  _question.message = @"Not that one.";
  XCTAssertEqualObjects(_question.messageLabel.text, @"Not that one.");
}

- (void)testIsADarkCardInTheMiddleOfTheDimmedPage {
  [self layOut:_question in:IPHONE_PAGE];
  const CGRect card = _question.card.frame;
  XCTAssertEqualObjects(_question.card.backgroundColor, RoomPalette.surface);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(card), WIDEST, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMidX(card), CGRectGetMidX(IPHONE_PAGE), ROUNDING);
  XCTAssertEqual(_question.modalPresentationStyle, UIModalPresentationOverFullScreen);
}

- (void)testPutsItsAnswersSideBySideWithTheMainOneLightBlueAtTheRight {
  [self layOut:_question in:IPHONE_PAGE];
  UIButton* cancel = _question.answers[0].button;
  UIButton* main   = _question.answers[1].button;
  XCTAssertEqualObjects(cancel.configuration.attributedTitle.string, @"Cancel");
  XCTAssertEqualObjects(main.configuration.attributedTitle.string, @"Power off");
  XCTAssertEqualObjects(main.configuration.background.backgroundColor, RoomPalette.accent);
  XCTAssertEqualObjects(cancel.configuration.background.backgroundColor, UIColor.clearColor);
  XCTAssertGreaterThan(CGRectGetMinX(main.frame), CGRectGetMaxX(cancel.frame));
  XCTAssertEqualWithAccuracy(CGRectGetWidth(main.frame), CGRectGetWidth(cancel.frame), ROUNDING);
  XCTAssertGreaterThanOrEqual(CGRectGetHeight(main.frame), LEAST_TOUCH);
}

- (void)testKeepsItsAnswersInSightOnALowPage {
  _question.message = [@"" stringByPaddingToLength:900 withString:@"Whatever it has in memory is lost. " startingAtIndex:0];
  [self layOut:_question in:LOW_PAGE];
  UIButton* main = _question.answers[1].button;
  XCTAssertTrue(CGRectContainsRect(LOW_PAGE, [main convertRect:main.bounds toView:_question.view]));
}

- (void)testTellsSomethingWithOneAnswer {
  QuestionViewController* told = [QuestionViewController telling:@"Not saved" because:PACKS];
  XCTAssertEqualObjects(told.title, @"Not saved");
  XCTAssertEqualObjects(told.message, PACKS);
  XCTAssertEqualObjects([told.answers valueForKey:@"title"], (@[ @"OK" ]));
}

- (void)testAsksForAConfirmationAfterCancel {
  QuestionViewController* asked = [QuestionViewController asking:@"Back to the Lobby?" warning:@"It is lost." confirmation:@"Back to the Lobby" andThen:^{}];
  XCTAssertEqualObjects([asked.answers valueForKey:@"title"], (@[ @"Cancel", @"Back to the Lobby" ]));
}

- (void)testShowsAFieldWithTheTextProposed {
  UITextField* field = [_question askForTextLike:@"101"];
  [self layOut:_question in:IPHONE_PAGE];
  XCTAssertEqualObjects(field.text, @"101");
  XCTAssertTrue([field isDescendantOfView:_question.card]);
  XCTAssertGreaterThan(CGRectGetHeight(field.frame), 0);
}

- (void)testAnswersWithReturnAndEscapeOfAHardwareKeyboard {
  XCTAssertTrue(_question.canBecomeFirstResponder);
  XCTAssertEqualObjects([_question.keyCommands valueForKey:@"input"], (@[ @"\r", UIKeyInputEscape ]));
}

- (void)testDoesNotAnswerWithReturnWhileTheMainAnswerIsDisabled {
  _question.answers[1].button.enabled = NO;
  [_question answerWithReturn];
  XCTAssertFalse(_question.isAnswered);
}

- (void)testReturnGivesTheMainAnswer {
  [self present:_question];
  [_question answerWithReturn];
  [self waitUntilClosed];
  XCTAssertEqual(_confirmed, 1);
  XCTAssertEqual(_cancelled, 0);
}

- (void)testReturnCancelsWhatNeedsAConfirmation {
  __weak QuestionViewControllerTests* weakSelf = self;
  QuestionViewController*             asked    = [QuestionViewController asking:@"Back to the Lobby?" warning:@"It is lost." confirmation:@"Back to the Lobby" andThen:^{
    [weakSelf confirmed];
  }];
  [self present:asked];
  [asked answerWithReturn];
  [self waitUntilClosed];
  XCTAssertTrue(asked.isAnswered);
  XCTAssertNil(_window.rootViewController.presentedViewController);
  XCTAssertEqual(_confirmed, 0);
}

- (void)testClosesAndThenDoesWhatItsAnswerSays {
  [self present:_question];
  [_question.answers[1].button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_question.answers[1].button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [self waitUntilClosed];
  XCTAssertNil(_window.rootViewController.presentedViewController);
  XCTAssertEqual(_confirmed, 1);
  XCTAssertEqual(_cancelled, 0);
}

- (void)present:(QuestionViewController*)question {
  UIWindowScene* scene       = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  _window                    = [[UIWindow alloc] initWithWindowScene:scene];
  _window.rootViewController = [[UIViewController alloc] init];
  _window.hidden             = NO;
  [_window.rootViewController presentViewController:question animated:NO completion:nil];
}

- (void)waitUntilClosed {
  NSDate* const limit = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (_window.rootViewController.presentedViewController != nil && limit.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.02]];
  }
  [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.02]];
}

@end
