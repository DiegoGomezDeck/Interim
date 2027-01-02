#import "HelpView.h"
#import "PanelPartView.h"
#import "RightPanelView.h"
#import "SetupView.h"
#import "TileButton.h"

#import <XCTest/XCTest.h>

static const CGRect  RIGHT_PANEL      = { { 0, 0 }, { 399, 1100 } };
static const CGRect  SHORT_PANEL      = { { 0, 0 }, { 333, 372 } };
static const CGFloat PLACE_ACCURACY   = 0.01;
static const CGFloat LEAST_TOUCH_SIDE = 44;

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  RightPanelView* _view;
  HelpView*       _description;
  HelpView*       _help;
  HelpView*       _usingInterim;
}

- (void)setUp {
  _view       = [[RightPanelView alloc] init];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)showTheHelp {
  _description  = [[HelpView alloc] initWithPage:"<p>Description</p>" folder:"/"];
  _help         = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  _usingInterim = [[HelpView alloc] initWithPage:"<p>Using Interim</p>" folder:"/"];
  [_view showDescriptionView:_description helpView:_help usingInterimView:_usingInterim];
  [_description takeHeight:@100];
  [_view layoutIfNeeded];
}

- (void)tapTheTitleOf:(PanelPartView*)part {
  [part.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)testUnfoldsUsingInterimInPlaceOfTheOthersForTheHelpOfAThing {
  [self showTheHelp];
  [_view showUsingInterimOn:@"mouse"];
  XCTAssertTrue(_view.descriptionPart.folded);
  XCTAssertTrue(_view.helpPart.folded);
  XCTAssertFalse(_view.usingInterimPart.folded);
}

- (void)testRaisesItsLastPartOverTheRoundButton {
  const CGRect button = CGRectMake(335, 1044, 44, 44);
  [self showTheHelp];
  [_view placeTheRoundButtonAt:button shown:YES];
  [_view layoutIfNeeded];
  XCTAssertFalse(_view.roundButton.hidden);
  XCTAssertEqualObjects(_view.roundButton.accessibilityLabel, @"Close the panel");
  XCTAssertEqual(_view.subviews.lastObject, _view.roundButton);
  XCTAssertLessThanOrEqual([self bottomOfTheLastPartOnceScrolled], CGRectGetMinY(button));
  [self tapTheTitleOf:_view.usingInterimPart];
  XCTAssertLessThanOrEqual([self bottomOfTheLastPartOnceScrolled], CGRectGetMinY(button));
}

- (CGFloat)bottomOfTheLastPartOnceScrolled {
  UIScrollView* pieces = (UIScrollView*) _view.usingInterimPart.superview;
  return CGRectGetMinY(pieces.frame) + CGRectGetMaxY(_view.usingInterimPart.frame) - (pieces.contentSize.height - CGRectGetHeight(pieces.bounds));
}

- (void)testHasNoRoundButtonWhereItWouldCoverTheTiles {
  _view.frame = CGRectMake(0, 0, 400, 154);
  [_view placeTheRoundButtonAt:CGRectMake(336, 98, 44, 44) shown:YES];
  [_view layoutIfNeeded];
  XCTAssertTrue(_view.roundButton.hidden);
}

- (void)testHeadsThePanelWithTheButtonThatClosesItAndTheNameOfTheRoom {
  _view.nameLabel.text = @"Laurel and Ivy";
  XCTAssertEqual(_view.closeButton.buttonType, UIButtonTypeClose);
  XCTAssertEqual(_view.closeButton.overrideUserInterfaceStyle, UIUserInterfaceStyleDark);
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(_view.nameLabel.frame), CGRectGetMaxX(_view.closeButton.frame));
  XCTAssertGreaterThan(CGRectGetMinY(_view.lobbyButton.frame), CGRectGetMaxY(_view.nameLabel.frame) - PLACE_ACCURACY);
}

- (void)testShowsTheLobbyThePauseAndTheSnapshotSideBySideInTheTilesOfARunWithNoStory {
  XCTAssertEqualObjects(_view.lobbyButton.tileTitle, @"Lobby");
  XCTAssertEqualObjects(_view.snapshotButton.tileTitle, @"Snapshot");
  XCTAssertTrue(_view.overviewButton.hidden);
  XCTAssertTrue(_view.storyButton.hidden);
  XCTAssertEqual(CGRectGetMinY(_view.snapshotButton.frame), CGRectGetMinY(_view.lobbyButton.frame));
  XCTAssertGreaterThan(CGRectGetMinX(_view.pauseButton.frame), CGRectGetMaxX(_view.lobbyButton.frame));
  XCTAssertGreaterThan(CGRectGetMinX(_view.snapshotButton.frame), CGRectGetMaxX(_view.pauseButton.frame));
}

- (void)testOffersToPauseARoomThatRunsAndToResumeOneThatIsPaused {
  XCTAssertEqualObjects(_view.pauseButton.tileTitle, @"Pause");
  UIImage* pause = _view.pauseButton.configuration.image;
  [_view showPaused:YES];
  XCTAssertEqualObjects(_view.pauseButton.tileTitle, @"Resume");
  XCTAssertNotEqualObjects(_view.pauseButton.configuration.image, pause);
  [_view showPaused:NO];
  XCTAssertEqualObjects(_view.pauseButton.tileTitle, @"Pause");
  XCTAssertEqualObjects(_view.pauseButton.configuration.image, pause);
}

- (void)testPutsTheSixTilesOfARunWithNoStoryInTwoRows {
  XCTAssertEqualObjects(_view.keyboardButton.tileTitle, @"Keyboard");
  XCTAssertEqualObjects(_view.keysetButton.tileTitle, @"Keyset");
  XCTAssertEqualObjects(_view.setupButton.tileTitle, @"Setup");
  [self checkRow:@[ _view.lobbyButton, _view.pauseButton, _view.snapshotButton ]];
  [self checkRow:@[ _view.setupButton, _view.keyboardButton, _view.keysetButton ]];
}

- (void)testPutsTheEightTilesOfARoomWithAStoryInTwoRows {
  [_view offerOverview];
  [_view offerStory];
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(_view.overviewButton.tileTitle, @"Overview");
  XCTAssertEqualObjects(_view.storyButton.tileTitle, @"Its story");
  [self checkRow:@[ _view.lobbyButton, _view.overviewButton, _view.pauseButton, _view.snapshotButton ]];
  [self checkRow:@[ _view.setupButton, _view.storyButton, _view.keyboardButton, _view.keysetButton ]];
  XCTAssertGreaterThan(CGRectGetMinY(_view.setupButton.frame), CGRectGetMaxY(_view.lobbyButton.frame));
}

- (void)checkRow:(NSArray<TileButton*>*)tiles {
  for (NSUInteger tile = 0; tile < tiles.count; tile++) {
    XCTAssertFalse(tiles[tile].hidden);
    XCTAssertGreaterThanOrEqual(CGRectGetWidth(tiles[tile].frame), LEAST_TOUCH_SIDE);
    XCTAssertEqual(CGRectGetMinY(tiles[tile].frame), CGRectGetMinY(tiles[0].frame));
    XCTAssertTrue(tile == 0 || CGRectGetMinX(tiles[tile].frame) > CGRectGetMaxX(tiles[tile - 1].frame));
  }
}

- (void)testShowsTheDescriptionAndTheHelpUnfoldedAndUsingInterimFoldedAtTheBottom {
  [self showTheHelp];
  XCTAssertEqual(_view.descriptionPart.body, _description);
  XCTAssertEqual(_view.helpPart.body, _help);
  XCTAssertFalse(_view.descriptionPart.folded);
  XCTAssertEqualObjects(_view.descriptionPart.titleButton.accessibilityLabel, @"Description");
  XCTAssertFalse(_view.helpPart.folded);
  XCTAssertTrue(_view.usingInterimPart.folded);
  XCTAssertGreaterThan(CGRectGetMinY(_view.helpPart.frame), CGRectGetMaxY(_view.descriptionPart.frame));
  XCTAssertGreaterThan(CGRectGetMinY(_view.usingInterimPart.frame), CGRectGetMaxY(_view.helpPart.frame));
  XCTAssertLessThanOrEqual(CGRectGetMaxY(_view.usingInterimPart.frame), CGRectGetMaxY(RIGHT_PANEL));
}

- (void)testUnfoldsTheGeneralHelpInThePlaceOfTheHelpAndBack {
  [self showTheHelp];
  [self tapTheTitleOf:_view.usingInterimPart];
  XCTAssertFalse(_view.usingInterimPart.folded);
  XCTAssertTrue(_view.helpPart.folded);
  XCTAssertTrue(_help.hidden);
  [self tapTheTitleOf:_view.helpPart];
  XCTAssertFalse(_view.helpPart.folded);
  XCTAssertTrue(_view.usingInterimPart.folded);
}

- (void)testFoldsTheDescriptionAndGivesItsRoomToTheHelp {
  [self showTheHelp];
  const CGFloat before = CGRectGetHeight(_view.helpPart.frame);
  [self tapTheTitleOf:_view.descriptionPart];
  XCTAssertTrue(_description.hidden);
  XCTAssertGreaterThan(CGRectGetHeight(_view.helpPart.frame), before);
}

- (void)testScrollsTheHelpInItsPartWhereThePanelIsTallAndWithThePanelWhereItIsShort {
  [self showTheHelp];
  XCTAssertTrue(_description.scrolls);
  XCTAssertTrue(_help.scrolls);
  _view.frame = SHORT_PANEL;
  [_view setNeedsLayout];
  [_view layoutIfNeeded];
  XCTAssertFalse(_description.scrolls);
  XCTAssertFalse(_help.scrolls);
  XCTAssertGreaterThan(((UIScrollView*) _view.subviews.firstObject).contentSize.height, CGRectGetHeight(SHORT_PANEL));
}

- (void)testKeepsItsHeaderInSightWhileAShortPanelScrolls {
  [self showTheHelp];
  _view.frame = SHORT_PANEL;
  [_view layoutIfNeeded];
  UIScrollView* const scroll = (UIScrollView*) _view.subviews.firstObject;
  for (UIView* piece in @[ _view.closeButton, _view.nameLabel, _view.lobbyButton, _view.pauseButton ]) {
    XCTAssertFalse([piece isDescendantOfView:scroll]);
    XCTAssertLessThanOrEqual(CGRectGetMaxY(piece.frame), CGRectGetMinY(scroll.frame));
  }
  XCTAssertTrue([_view.helpPart isDescendantOfView:scroll]);
  XCTAssertTrue(scroll.clipsToBounds);
}

- (void)testGivesAHelpItsWholeHeightOnceItsPageTellsItWhereThePanelIsShort {
  [self showTheHelp];
  _view.frame = SHORT_PANEL;
  [_view layoutIfNeeded];
  const CGFloat before = CGRectGetHeight(_view.helpPart.frame);
  [_help takeHeight:@900];
  [_view layoutIfNeeded];
  XCTAssertGreaterThan(CGRectGetHeight(_view.helpPart.frame), before);
}

- (void)testShowsSetupInThePlaceOfAllTheRestUntilItIsDone {
  XCTAssertFalse(_view.showsSetup);
  XCTAssertEqual(_view.setupView.alpha, 0);
  _view.showsSetup = YES;
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.setupView.alpha, 1);
  XCTAssertTrue(CGRectEqualToRect(_view.setupView.frame, _view.bounds));
  for (UIView* piece in @[ _view.subviews.firstObject, _view.closeButton, _view.nameLabel, _view.lobbyButton, _view.setupButton, _view.roundButton ]) {
    XCTAssertEqual(piece.alpha, 0);
  }
  _view.showsSetup = NO;
  XCTAssertEqual(_view.setupView.alpha, 0);
  XCTAssertEqual(_view.lobbyButton.alpha, 1);
}

@end
