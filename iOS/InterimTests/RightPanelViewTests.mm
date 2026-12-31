#import "AppearanceView.h"
#import "FoldButton.h"
#import "HelpView.h"
#import "InfoView.h"
#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PanelPartView.h"
#import "RightPanelView.h"
#import "TestRuns.hpp"
#import "TileButton.h"

#import <XCTest/XCTest.h>

static const CGRect  RIGHT_PANEL      = { { 0, 0 }, { 399, 1100 } };
static const CGRect  SHORT_PANEL      = { { 0, 0 }, { 333, 372 } };
static const CGFloat PLACE_ACCURACY   = 0.01;
static const CGFloat LEAST_TOUCH_SIDE = 44;

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  InfoView*       _infoView;
  RightPanelView* _view;
  HelpView*       _help;
  HelpView*       _usingInterim;
}

- (void)setUp {
  _infoView   = [[InfoView alloc] initWithRun:TestRuns::blank()];
  _view       = [[RightPanelView alloc] initWithInfoView:_infoView];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)showTheHelp {
  _help         = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  _usingInterim = [[HelpView alloc] initWithPage:"<p>Using Interim</p>" folder:"/"];
  [_view showHelpView:_help usingInterimView:_usingInterim];
  [_view layoutIfNeeded];
}

- (void)tapTheTitleOf:(PanelPartView*)part {
  [part.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)testUnfoldsUsingInterimInPlaceOfTheOthersForTheHelpOfAThing {
  [self showTheHelp];
  [_view showUsingInterimOn:@"mouse"];
  XCTAssertTrue(_view.appearancePart.folded);
  XCTAssertTrue(_view.infoPart.folded);
  XCTAssertTrue(_view.helpPart.folded);
  XCTAssertFalse(_view.usingInterimPart.folded);
}

- (void)testOffersTheCableAndTheDevicesOnlyInAWiredRoom {
  const CGFloat height = [_view.appearanceView sizeThatFits:RIGHT_PANEL.size].height;
  XCTAssertTrue(_view.appearanceView.wiringSwitch.hidden);
  XCTAssertFalse(_view.appearanceView.wiringSwitch.on);
  _view.appearanceView.offersWiring = YES;
  XCTAssertFalse(_view.appearanceView.wiringSwitch.hidden);
  XCTAssertGreaterThan([_view.appearanceView sizeThatFits:RIGHT_PANEL.size].height, height);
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

- (void)testSharesTheRowAmongTheFiveTilesOfARunWithNoStory {
  XCTAssertEqualObjects(_view.keyboardButton.tileTitle, @"Keyboard");
  XCTAssertEqualObjects(_view.keysetButton.tileTitle, @"Keyset");
  [self checkRow:@[ _view.lobbyButton, _view.pauseButton, _view.snapshotButton, _view.keyboardButton, _view.keysetButton ]];
}

- (void)testPutsTheSevenTilesOfARoomWithAStoryInTwoRows {
  [_view offerOverview];
  [_view offerStory];
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(_view.overviewButton.tileTitle, @"Overview");
  XCTAssertEqualObjects(_view.storyButton.tileTitle, @"Its story");
  [self checkRow:@[ _view.lobbyButton, _view.overviewButton, _view.pauseButton, _view.snapshotButton ]];
  [self checkRow:@[ _view.storyButton, _view.keyboardButton, _view.keysetButton ]];
  XCTAssertGreaterThan(CGRectGetMinY(_view.storyButton.frame), CGRectGetMaxY(_view.lobbyButton.frame));
}

- (void)checkRow:(NSArray<TileButton*>*)tiles {
  for (NSUInteger tile = 0; tile < tiles.count; tile++) {
    XCTAssertFalse(tiles[tile].hidden);
    XCTAssertGreaterThanOrEqual(CGRectGetWidth(tiles[tile].frame), LEAST_TOUCH_SIDE);
    XCTAssertEqual(CGRectGetMinY(tiles[tile].frame), CGRectGetMinY(tiles[0].frame));
    XCTAssertTrue(tile == 0 || CGRectGetMinX(tiles[tile].frame) > CGRectGetMaxX(tiles[tile - 1].frame));
  }
}

- (void)testShowsTheAppearanceTheInfoAndTheHelpUnfoldedAndUsingInterimFoldedAtTheBottom {
  [self showTheHelp];
  XCTAssertEqual(_view.infoPart.body, _infoView);
  XCTAssertEqual(_view.helpPart.body, _help);
  XCTAssertFalse(_view.infoPart.folded);
  XCTAssertFalse(_view.helpPart.folded);
  XCTAssertTrue(_view.usingInterimPart.folded);
  XCTAssertFalse(_view.appearancePart.folded);
  XCTAssertGreaterThan(CGRectGetMinY(_view.infoPart.frame), CGRectGetMaxY(_view.appearancePart.frame));
  XCTAssertGreaterThan(CGRectGetMinY(_view.helpPart.frame), CGRectGetMaxY(_view.infoPart.frame));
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

- (void)testFoldsTheInfoAndGivesItsRoomToTheHelp {
  [self showTheHelp];
  const CGFloat before = CGRectGetHeight(_view.helpPart.frame);
  [self tapTheTitleOf:_view.infoPart];
  XCTAssertTrue(_infoView.hidden);
  XCTAssertGreaterThan(CGRectGetHeight(_view.helpPart.frame), before);
}

- (void)testScrollsTheHelpInItsPartWhereThePanelIsTallAndWithThePanelWhereItIsShort {
  [self showTheHelp];
  XCTAssertTrue(_help.scrolls);
  _view.frame = SHORT_PANEL;
  [_view setNeedsLayout];
  [_view layoutIfNeeded];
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

- (void)testOffersTheLooksOfTheRoomInTheAppearance {
  AppearanceView* appearance = _view.appearanceView;
  XCTAssertEqual(_view.appearancePart.body, appearance);
  XCTAssertTrue(appearance.titleBarsSwitch.on);
  XCTAssertEqualObjects(appearance.titleBarsSwitch.accessibilityLabel, @"Title bars");
  XCTAssertTrue(appearance.hardwareSoundSwitch.on);
  XCTAssertEqualObjects(appearance.hardwareSoundSwitch.accessibilityLabel, @"Sound of the hardware");
  XCTAssertTrue(appearance.fansAndMotorsSwitch.on);
  XCTAssertEqualObjects(appearance.fansAndMotorsSwitch.accessibilityLabel, @"Fans and motors");
  XCTAssertTrue(appearance.roomButtonSwitch.on);
  XCTAssertEqualObjects(appearance.roomButtonSwitch.accessibilityLabel, @"Room button");
  XCTAssertEqualObjects(appearance.altos.chosen.name, @"Screen");
  XCTAssertEqualObjects(appearance.background.chosen.name, @"Original");
  XCTAssertEqualObjects(appearance.border.chosen.name, @"Black");
}

- (void)testKeepsTheBackgroundAndTheBorderFoldedAtTheEndOfTheAppearanceUntilTheirTitleIsTapped {
  AppearanceView* appearance = _view.appearanceView;
  [self showTheHelp];
  XCTAssertFalse(appearance.altos.hidden);
  XCTAssertTrue(appearance.background.hidden);
  XCTAssertTrue(appearance.border.hidden);
  [self checkThatTheWholeAppearanceShows];
  [self tapTheTitleOfTheBackgroundAndTheBorder];
  XCTAssertFalse(appearance.background.hidden);
  XCTAssertFalse(appearance.border.hidden);
  XCTAssertGreaterThan(CGRectGetMinY(appearance.background.frame), CGRectGetMinY(appearance.backgroundAndBorderButton.frame));
  [self checkThatTheWholeAppearanceShows];
  [self tapTheTitleOfTheBackgroundAndTheBorder];
  XCTAssertTrue(appearance.background.hidden);
  [self checkThatTheWholeAppearanceShows];
}

- (void)tapTheTitleOfTheBackgroundAndTheBorder {
  [_view.appearanceView.backgroundAndBorderButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)checkThatTheWholeAppearanceShows {
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_view.appearanceView.frame), [_view.appearanceView sizeThatFits:_view.appearanceView.bounds.size].height, PLACE_ACCURACY);
}

@end
