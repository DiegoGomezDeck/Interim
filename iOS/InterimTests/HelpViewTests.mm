#import "HelpView.h"
#import "InterimBundle.hpp"
#import "RunFolderFake.hpp"

#import <XCTest/XCTest.h>

#include "help/HelpPage.hpp"

static NSString* const      PRESS_THE_BUTTON = @"document.querySelector('button.type').click()";
static NSString* const      FOLLOW_THE_LINK  = @"document.querySelector('a').click()";
static NSString* const      SELECTABLE_TEXT  = @"['h3', 'button.type'].map(selector => getComputedStyle(document.querySelector(selector)).webkitUserSelect !== 'none').join(' ')";
static NSString* const      ALTO_ARTICLE     = @"https://en.wikipedia.org/wiki/Xerox_Alto";
static const NSTimeInterval ANSWER_SECONDS   = 10;

@interface HelpTypingRecorder : NSObject <HelpViewDelegate>

@property(nonatomic, readonly) NSString*     text;
@property(nonatomic, readonly) NSInteger     machine;
@property(nonatomic, readonly) NSString*     demo;
@property(nonatomic, readonly) NSURL*        site;
@property(nonatomic, readonly) NSString*     place;
@property(nonatomic, readonly) NSString*     entry;
@property(nonatomic, readonly) NSInteger     turn;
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

- (void)helpView:(HelpView*)helpView didAskToEnter:(NSString*)place {
  _place = place;
  [self.asked fulfill];
}

- (void)helpView:(HelpView*)helpView didAskToRead:(NSString*)entry {
  _entry = entry;
  [self.asked fulfill];
}

- (void)helpView:(HelpView*)helpView didAskForTurn:(NSInteger)turn {
  _turn = turn;
  [self.asked fulfill];
}

- (void)helpView:(HelpView*)helpView didAskToBrowse:(NSURL*)site {
  _site = site;
  [self.asked fulfill];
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

- (void)testLetsTheHelpBeSelectedButNotTheTextOfItsButtons {
  RunFolderFake help;
  help.add("about-interim.html", "<h3>Start</h3><p><code class=\"type\">Ftp</code></p>");
  HelpView*                  view   = [[HelpView alloc] initWithPage:HelpPage(&help).aboutInterim() folder:InterimBundle::helpFolder()];
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  XCTestExpectation* answered = [self expectationWithDescription:@"answered"];
  [view.webView evaluateJavaScript:SELECTABLE_TEXT
                 completionHandler:^(id selectable, NSError* error) {
                   XCTAssertEqualObjects(selectable, @"true false", @"%@", error);
                   [answered fulfill];
                 }];
  [self waitForExpectations:@[answered] timeout:ANSWER_SECONDS];
}

- (void)testAsksToOpenTheDemoTheLinkOfThePageSays {
  [_view takeDemo:@"runs/keytest.json"];
  XCTAssertEqualObjects(_recorder.demo, @"runs/keytest.json");
}

- (void)testAsksToBrowseTheSiteOfALinkAndKeepsItsPage {
  RunFolderFake help;
  help.add("about.html", "<a href=\"https://en.wikipedia.org/wiki/Xerox_Alto\" target=\"_blank\" rel=\"noopener\">Xerox Alto</a>");
  HelpView* view = [[HelpView alloc] initWithPage:HelpPage(&help).about() folder:"/"];
  view.delegate  = _recorder;
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  NSURL* page     = view.webView.URL;
  _recorder.asked = [self expectationWithDescription:@"asked to browse"];
  [view.webView evaluateJavaScript:FOLLOW_THE_LINK completionHandler:nil];
  [self waitForExpectations:@[_recorder.asked] timeout:ANSWER_SECONDS];
  XCTAssertEqualObjects(_recorder.site.absoluteString, ALTO_ARTICLE);
  XCTAssertEqualObjects(view.webView.URL, page);
}

- (void)testAsksToEnterThePlaceOfADoorOfItsPage {
  RunFolderFake help;
  help.add("about-interim.html", "<a class=\"door\" href=\"#credits\">Credits</a>");
  HelpView* view = [[HelpView alloc] initWithPage:HelpPage(&help).aboutInterim() folder:"/"];
  view.delegate  = _recorder;
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  _recorder.asked = [self expectationWithDescription:@"asked to enter"];
  [view.webView evaluateJavaScript:FOLLOW_THE_LINK completionHandler:nil];
  [self waitForExpectations:@[_recorder.asked] timeout:ANSWER_SECONDS];
  XCTAssertEqualObjects(_recorder.place, @"#credits");
}

- (void)checkThatTheLink:(const std::string&)href asksToRead:(NSString*)entry {
  RunFolderFake help;
  help.add("about.html", "<a class=\"entry\" href=\"" + href + "\">Encyclopedia</a>");
  HelpView* view = [[HelpView alloc] initWithPage:HelpPage(&help).about() folder:"/"];
  view.delegate  = _recorder;
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  _recorder.asked = [self expectationWithDescription:@"asked to read"];
  [view.webView evaluateJavaScript:FOLLOW_THE_LINK completionHandler:nil];
  [self waitForExpectations:@[_recorder.asked] timeout:ANSWER_SECONDS];
  XCTAssertEqualObjects(_recorder.entry, entry);
}

- (void)testAsksToReadTheEntryOfALinkToTheEncyclopedia {
  [self checkThatTheLink:"encyclopedia.html?entry=pygmalion" asksToRead:@"pygmalion"];
}

- (void)testAsksToReadNoEntryForALinkToTheListOfTheEncyclopedia {
  [self checkThatTheLink:"encyclopedia.html" asksToRead:@""];
}

- (HelpView*)turns {
  return [self loadedViewOf:"<ol class=\"turns\"><li><button class=\"turn\" data-turn=\"0\">101</button></li><li><button class=\"turn\" data-turn=\"1\">102</button></li></ol><a class=\"entry\" href=\"encyclopedia.html\">Encyclopedia</a>"];
}

- (HelpView*)loadedViewOf:(const std::string&)text {
  RunFolderFake help;
  help.add("about.html", text);
  HelpView* view = [[HelpView alloc] initWithPage:HelpPage(&help).about() folder:"/"];
  view.delegate  = _recorder;
  view.frame     = CGRectMake(0, 0, 300, 400);
  [view layoutIfNeeded];
  XCTNSPredicateExpectation* loaded = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"loading == NO"] object:view.webView];
  [self waitForExpectations:@[loaded] timeout:ANSWER_SECONDS];
  return view;
}

- (void)testAsksForTheTurnOfTheButtonPressed {
  HelpView* view  = [self turns];
  _recorder.asked = [self expectationWithDescription:@"asked for a turn"];
  [view.webView evaluateJavaScript:@"document.querySelectorAll('button.turn')[1].click()" completionHandler:nil];
  [self waitForExpectations:@[_recorder.asked] timeout:ANSWER_SECONDS];
  XCTAssertEqual(_recorder.turn, 1);
}

- (void)testMarksTheTurnTheRoomIsAt {
  HelpView*          view     = [self turns];
  XCTestExpectation* answered = [self expectationWithDescription:@"answered"];
  [view markTurn:1];
  [view.webView evaluateJavaScript:@"[...document.querySelectorAll('button.turn')].map(button => button.getAttribute('aria-pressed')).join(' ')"
                 completionHandler:^(id pressed, NSError* error) {
                   XCTAssertEqualObjects(pressed, @"false true", @"%@", error);
                   [answered fulfill];
                 }];
  [self waitForExpectations:@[answered] timeout:ANSWER_SECONDS];
}

- (void)testOpensTheSectionsOfAThingAndFoldsTheOnesOfOthers {
  HelpView*          view     = [self loadedViewOf:"<details data-section=\"keyboard\" open><summary>Keyboard</summary></details><details data-section=\"mouse\"><summary>Mouse</summary></details><details open><summary>Other</summary></details>"];
  XCTestExpectation* answered = [self expectationWithDescription:@"answered"];
  [view openSection:@"mouse"];
  [view.webView evaluateJavaScript:@"[...document.querySelectorAll('details[open] summary')].map(summary => summary.textContent).join(' ')"
                 completionHandler:^(id open, NSError* error) {
                   XCTAssertEqualObjects(open, @"Mouse Other", @"%@", error);
                   [answered fulfill];
                 }];
  [self waitForExpectations:@[answered] timeout:ANSWER_SECONDS];
}

- (void)testTellsTheHeightOfItsPageOnceItKnowsIt {
  XCTNSPredicateExpectation* measured = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"contentHeight > 0"] object:[self turns]];
  [self waitForExpectations:@[measured] timeout:ANSWER_SECONDS];
}

- (void)testSaysEachNewHeightOnce {
  __block int heights = 0;
  _view.heightListener = ^{
    heights++;
  };
  [_view takeHeight:@1234];
  [_view takeHeight:@1234];
  XCTAssertEqual(heights, 1);
  XCTAssertEqual(_view.contentHeight, 1234);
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
