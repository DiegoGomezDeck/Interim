#import "AltoViewController.h"

#import "AltoScreenView.h"
#import "AppearanceView.h"
#import "EdgePanelsController.h"
#import "HelpPlacesView.h"
#import "HelpView.h"
#import "InfoView.h"
#import "KeyboardPanelView.h"
#import "KeysetView.h"
#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "PassingNotice.h"
#import "PasteboardTextSource.h"
#import "PausedView.h"
#import "QuestionViewController.h"
#import "RightPanelView.h"
#import "RoomScreensView.h"
#import "RunBackground.h"
#import "RunCommandsMenu.h"
#import "SetupView.h"
#import "TileButton.h"
#import "TouchMouse.h"
#import "VeiledRoomView.h"

#include "Run.hpp"
#include "RunCommand.hpp"
#include "lobby/LobbyPage.hpp"
#include "panels/BackToLobby.hpp"
#include "panels/Edge.hpp"
#include "panels/PageOverHomeIndicator.hpp"
#include "panels/PanelThicknesses.hpp"
#include "panels/PausedSignLayout.hpp"
#include "panels/PowerOffQuestion.hpp"
#include "panels/RoomButton.hpp"
#include "panels/RunCommandsCaption.hpp"
#include "room/RoomInput.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"

#include <vector>

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

static NSString* const RETURN = @"\r";

@interface AltoViewController () <UIGestureRecognizerDelegate, SetupViewDelegate>
@end

@implementation AltoViewController {
  UIView<PlacedInPage>*      _screen;
  std::shared_ptr<RoomInput> _input;
  HardwareMouse*             _mouse;
  TouchMouse*                _touchMouse;
  RightPanelView*            _rightPanel;
  HelpView*                  _helpView;
  RoomScreensView*           _roomScreens;
  KeyboardPanelView*         _keyboard;
  KeysetView*                _keyset;
  std::vector<RunCommand>    _commands;
  UIView*                    _ground;
  UIColor*                   _roomColor;
  int                        _altos;
  PassingNotice*             _hint;
  VeiledRoomView*            _veil;
  BOOL                       _pointerIsOnAScreen;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView panelInfoView:(InfoView*)panelInfoView input:(std::shared_ptr<RoomInput>)input {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _screen       = screenView;
    _altos        = 1;
    _input        = input;
    _mouse        = [[HardwareMouse alloc] initWithListener:self];
    _touchMouse   = [[TouchMouse alloc] initWithScreenView:screenView input:input];
    _rightPanel   = [[RightPanelView alloc] initWithInfoView:panelInfoView];
    _keyboard     = [[KeyboardPanelView alloc] initWithKeyListener:input mouseButtonListener:input];
    _keyset       = [[KeysetView alloc] initWithListener:input];
    _clipboard    = [[PasteboardTextSource alloc] init];
    _pausedView   = [[PausedView alloc] initWithFrame:CGRectZero];
    _ground       = [[UIView alloc] initWithFrame:CGRectZero];
    _veil         = [[VeiledRoomView alloc] initWithNotice:stringOf(SetupText::nothingRuns())];
    _ground.userInteractionEnabled = NO;
    _ground.autoresizingMask       = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [self prepareToBringTheRoomButtonBack];
    [_rightPanel.lobbyButton addTarget:self action:@selector(askToGoBackToLobby) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.snapshotButton addTarget:self action:@selector(askToSave) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.pauseButton addTarget:self action:@selector(askToPauseOrResume) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_pausedView.resumeButton addTarget:self action:@selector(askToPauseOrResume) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.storyButton addTarget:self action:@selector(askForTheStory) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.setupButton addTarget:self action:@selector(openSetup) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.keyboardButton addTarget:self action:@selector(openOrCloseTheKeyboard) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.keysetButton addTarget:self action:@selector(openOrCloseTheKeyset) forControlEvents:UIControlEventPrimaryActionTriggered];
    [self.appearanceView.altos addTarget:self action:@selector(portraitChosen) forControlEvents:UIControlEventValueChanged];
    [_keyboard.pasteButton addTarget:self action:@selector(pasteFromClipboard) forControlEvents:UIControlEventPrimaryActionTriggered];
    self.setupView.delegate = self;
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(releaseTheInput) name:UIApplicationWillResignActiveNotification object:nil];
  }
  return self;
}

- (SetupView*)setupView {
  return _rightPanel.setupView;
}

- (AppearanceView*)appearanceView {
  return self.setupView.appearanceView;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_screen];
  _panels = [[EdgePanelsController alloc] initWithPage:self.view];
  const PanelThicknesses thicknesses = [self panelThicknesses];
  [_panels addOverlayPanel:_rightPanel atEdge:Edge::RIGHT thickness:[self panelThicknessesInTheWholeView].rightPanel()];
  [_panels addPanel:_keyboard atEdge:Edge::BOTTOM thickness:thicknesses.keyboardPanel()];
  [_panels addPanel:_keyset atEdge:Edge::LEFT thickness:thicknesses.keysetPanel()];
  [_panels closeAtEdge:Edge::RIGHT onTapOf:_rightPanel.closeButton];
  [_panels closeAtEdge:Edge::RIGHT onTapOf:_rightPanel.roundButton];
  [_panels closeAtEdge:Edge::BOTTOM onTapOf:_keyboard.closeButton];
  [_panels closeAtEdge:Edge::LEFT onTapOf:_keyset.closeButton];
  [self.view addSubview:_hint];
  [self.view addGestureRecognizer:_hold];
  [self.view addGestureRecognizer:[[UIHoverGestureRecognizer alloc] initWithTarget:self action:@selector(pointerHovered:)]];
}

- (PanelThicknesses)panelThicknesses {
  return PanelThicknesses(PageGeometry::sizeOf(_panels.pageRect.size));
}

- (PanelThicknesses)panelThicknessesInTheWholeView {
  return PanelThicknesses(PageGeometry::sizeOf(self.view.bounds.size));
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  [self fitThePanelsToThePage];
  _screen.frame = [_screen frameInPage:[self overTheHomeIndicator:_panels.pageRect] free:[self overTheHomeIndicator:_panels.freeRect]];
  [_veil placeIn:self.view.bounds free:_panels.uncoveredRect];
  [self placeTheRoundButtonOverThePanel];
  [self placeThePausedView];
  [self tellHowToBringTheRoomButtonBackOnceItIsMissed];
  [_hint placeAtTheFootOf:_panels.pageRect];
  [self setNeedsUpdateOfScreenEdgesDeferringSystemGestures];
}

- (void)placeTheRoundButtonOverThePanel {
  UIButton* button = _roomScreens.panelButton;
  if (button == nil || self.hidesTheRoomButton) {
    [_rightPanel placeNoRoundButton];
    return;
  }
  [_screen layoutIfNeeded];
  [[_panels panelAtEdge:Edge::RIGHT] layoutIfNeeded];
  [_rightPanel placeTheRoundButtonAt:[_rightPanel convertRect:button.bounds fromView:button] shown:[_panels isOpenAtEdge:Edge::RIGHT]];
}

- (void)placeThePausedView {
  const CGRect           uncovered = [self overTheHomeIndicator:_panels.uncoveredRect];
  const PausedSignLayout layout(PageGeometry::rectOf(uncovered), PageGeometry::sizeOf([_pausedView sizeThatFits:uncovered.size]));
  _pausedView.frame  = PageGeometry::cgRectOf(layout.frame());
  _pausedView.hidden = self.hidesTheRoomButton || !layout.fits();
}

- (CGRect)overTheHomeIndicator:(CGRect)free {
  return PageGeometry::cgRectOf(PageOverHomeIndicator::of(PageGeometry::rectOf(self.view.bounds), PageGeometry::rectOf(_panels.pageRect), PageGeometry::rectOf(free)));
}

- (void)fitThePanelsToThePage {
  const PanelThicknesses thicknesses = [self panelThicknesses];
  if (_rightPanel.showsSetup) {
    [self holdSetup];
  }
  [_panels resizePanelAtEdge:Edge::RIGHT thickness:[self rightPanelThickness]];
  [_panels resizePanelAtEdge:Edge::BOTTOM thickness:thicknesses.keyboardPanel()];
  [_panels layPanelAtEdge:Edge::LEFT along:thicknesses.keysetSide()];
  [_panels resizePanelAtEdge:Edge::LEFT thickness:thicknesses.keysetPanel()];
}

- (CGFloat)rightPanelThickness {
  const PanelThicknesses thicknesses = [self panelThicknessesInTheWholeView];
  return _rightPanel.showsSetup ? thicknesses.setupPanel(_isWaiting) : thicknesses.rightPanel();
}

- (void)holdSetup {
  [_panels holdPanelAtEdge:Edge::RIGHT besideTheRoom:![self panelThicknessesInTheWholeView].rightPanelCoversTheRoom()];
}

- (void)showSetup:(const SetupValues&)values skips:(BOOL)skips choosesAStart:(BOOL)choosesAStart {
  [self.setupView showValues:values skips:skips choosesAStart:choosesAStart];
  [self showTheChosenLook];
}

- (void)waitForStartWith:(const RoomSetup&)setup text:(const SetupText&)text start:(NSString*)start back:(NSString*)back {
  _isWaiting = YES;
  [self.setupView proposeStartWith:setup text:text start:start back:back];
  [self.view insertSubview:_veil aboveSubview:_screen];
  [self slideSetupIn];
}

- (void)start {
  _isWaiting = NO;
  [_veil removeFromSuperview];
  [self closeSetup];
}

- (void)openSetup {
  [self.setupView showRunning];
  [self slideSetupIn];
}

- (void)slideSetupIn {
  [self.view layoutIfNeeded];
  _rightPanel.showsSetup = YES;
  [self holdSetup];
  [self.view setNeedsLayout];
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)closeSetup {
  _rightPanel.showsSetup = NO;
  [_panels releasePanelAtEdge:Edge::RIGHT];
  [self.view setNeedsLayout];
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)setupViewDidChange:(SetupView*)setupView {
  [self showTheChosenLook];
  [self tellTheChange];
}

- (void)tellTheChange {
  if (!_isWaiting) {
    [self.delegate altoViewControllerDidChangeSetup:self];
  }
}

- (void)setupViewDidAskToGo:(SetupView*)setupView {
  if (_isWaiting) {
    [self askToStart];
  }
  else {
    [self closeSetup];
  }
}

- (void)askToStart {
  [self.delegate altoViewControllerDidAskToStart:self];
}

- (void)setupViewDidAskToGoBack:(SetupView*)setupView {
  [self.delegate altoViewControllerDidAskToGoBack:self];
}

- (void)showTheChosenLook {
  _roomScreens.showsTitles = self.appearanceView.titleBarsSwitch.on;
  _roomScreens.showsWiring = self.appearanceView.wiringSwitch.on;
  [self showTheChosenBackground];
  [self showTheChosenBorder];
  [self showOrHideTheRoomButton];
}

- (void)viewDidAppear:(BOOL)animated {
  [super viewDidAppear:animated];
  [self becomeFirstResponder];
}

- (BOOL)canBecomeFirstResponder {
  return YES;
}

- (UIEditingInteractionConfiguration)editingInteractionConfiguration {
  return UIEditingInteractionConfigurationNone;
}

- (void)pressesBegan:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  if (self.presentedViewController != nil || _isWaiting) {
    [super pressesBegan:presses withEvent:event];
    return;
  }
  NSSet<UIPress*>* unhandled = [presses objectsPassingTest:^BOOL(UIPress* press, BOOL* stop) {
    return press.key == nil || !self->_input->keyDown((int) press.key.keyCode);
  }];
  if (unhandled.count > 0) {
    [super pressesBegan:unhandled withEvent:event];
  }
}

- (void)pressesEnded:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  NSSet<UIPress*>* unhandled = [self pressesNotReleased:presses];
  if (unhandled.count > 0) {
    [super pressesEnded:unhandled withEvent:event];
  }
}

- (void)pressesCancelled:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
  NSSet<UIPress*>* unhandled = [self pressesNotReleased:presses];
  if (unhandled.count > 0) {
    [super pressesCancelled:unhandled withEvent:event];
  }
}

- (NSSet<UIPress*>*)pressesNotReleased:(NSSet<UIPress*>*)presses {
  return [presses objectsPassingTest:^BOOL(UIPress* press, BOOL* stop) {
    return press.key == nil || !self->_input->keyUp((int) press.key.keyCode);
  }];
}

- (void)presentViewController:(UIViewController*)controller animated:(BOOL)animated completion:(void (^)(void))completion {
  [self releaseTheInput];
  [super presentViewController:controller animated:animated completion:completion];
}

- (void)releaseTheInput {
  _input->releaseAll();
}

- (NSArray<UIKeyCommand*>*)keyCommands {
  if (_isWaiting) {
    UIKeyCommand* start = [UIKeyCommand keyCommandWithInput:RETURN modifierFlags:0 action:@selector(askToStart)];
    start.wantsPriorityOverSystemBehavior = YES;
    return @[ start ];
  }
  return @[[UIKeyCommand keyCommandWithInput:@"v" modifierFlags:UIKeyModifierCommand action:@selector(paste:)],
           [UIKeyCommand keyCommandWithInput:RETURN modifierFlags:UIKeyModifierCommand action:@selector(hideTheRoomButtonOrBringItBack)]];
}

- (BOOL)canPerformAction:(SEL)action withSender:(id)sender {
  return action == @selector(askToStart) || action == @selector(paste:) || action == @selector(hideTheRoomButtonOrBringItBack) || [super canPerformAction:action withSender:sender];
}

- (void)paste:(id)sender {
  [self pasteFromClipboard];
}

- (void)pasteFromClipboard {
  NSString* text = self.clipboard.text;
  if (text.length > 0) {
    _input->paste(text.UTF8String);
  }
}

- (void)nameTheRoom:(NSString*)name {
  _rightPanel.nameLabel.text    = name;
  self.setupView.roomLabel.text = name;
}

- (void)showRoomScreens:(RoomScreensView*)roomScreens {
  if (self.isViewLoaded) {
    [self showInPlaceOfTheScreen:roomScreens];
  }
  _screen                  = roomScreens;
  _roomScreens             = roomScreens;
  [self offerTheWiringOf:roomScreens];
  [roomScreens.panelButton addTarget:self action:@selector(openThePanel) forControlEvents:UIControlEventPrimaryActionTriggered];
  [self openTheHelpOfTheDeskOf:roomScreens];
  [self showTheChosenBorder];
  [self showTheChosenPortrait];
  _altos                   = (int) roomScreens.titleViews.count;
  [_touchMouse followScreenView:nil];
  if (roomScreens.hasOverview) {
    [_rightPanel offerOverview];
    [_rightPanel.overviewButton addTarget:roomScreens action:@selector(showOverview) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)openTheHelpOfTheDeskOf:(RoomScreensView*)roomScreens {
  __weak AltoViewController* weakSelf    = self;
  roomScreens.helpPlacesView.helpListener = ^(NSString* section) {
    [weakSelf openTheHelpOn:section];
  };
}

- (void)prepareToBringTheRoomButtonBack {
  _hint             = [[PassingNotice alloc] initWithFrame:CGRectZero];
  _pointerIsOnAScreen        = YES;
  _hold                      = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(heldStill:)];
  _hold.minimumPressDuration = RoomButton::HOLD_SECONDS;
  _hold.allowableMovement    = RoomButton::STILL;
  _hold.delegate             = self;
  _hold.enabled              = NO;
}

- (void)openThePanel {
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)openOrCloseTheKeyboard {
  [self openOrCloseThePanelAtEdge:Edge::BOTTOM];
}

- (void)openOrCloseTheKeyset {
  [self openOrCloseThePanelAtEdge:Edge::LEFT];
}

- (void)openOrCloseThePanelAtEdge:(Edge)edge {
  if ([_panels isOpenAtEdge:edge]) {
    [_panels closeAtEdge:edge];
  }
  else {
    [_panels openAtEdge:edge];
  }
  [self closeTheRightPanelWhereItCoversTheRoom];
}

- (void)closeTheRightPanelWhereItCoversTheRoom {
  if ([self panelThicknessesInTheWholeView].rightPanelCoversTheRoom()) {
    [_panels closeAtEdge:Edge::RIGHT];
  }
}

- (BOOL)hidesTheRoomButton {
  return _roomScreens != nil && !_roomScreens.showsRoomButton;
}

- (BOOL)missesTheRoomButton {
  return self.hidesTheRoomButton && ![_panels isOpenAtEdge:Edge::RIGHT];
}

- (void)showOrHideTheRoomButton {
  _roomScreens.showsRoomButton = self.appearanceView.roomButtonSwitch.on;
  [self.view setNeedsLayout];
  [self setNeedsUpdateOfHomeIndicatorAutoHidden];
}

- (void)chooseTheRoomButton:(BOOL)shown {
  self.appearanceView.roomButtonSwitch.on = shown;
  [self showOrHideTheRoomButton];
  [self tellTheChange];
}

- (void)hideTheRoomButtonOrBringItBack {
  [self chooseTheRoomButton:self.hidesTheRoomButton];
}

- (void)tellHowToBringTheRoomButtonBackOnceItIsMissed {
  if (_hold.enabled == self.missesTheRoomButton) {
    return;
  }
  _hold.enabled = self.missesTheRoomButton;
  if (_hold.enabled) {
    [_hint say:stringOf(RoomButton::howToBringBack()) forSeconds:RoomButton::NOTICE_SECONDS];
  }
  else {
    [_hint stop];
  }
}

- (BOOL)prefersHomeIndicatorAutoHidden {
  return self.hidesTheRoomButton;
}

- (void)heldStill:(UILongPressGestureRecognizer*)hold {
  if (hold.state == UIGestureRecognizerStateBegan) {
    [self chooseTheRoomButton:YES];
  }
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer*)recognizer shouldReceiveTouch:(UITouch*)touch {
  if (![touch.view isDescendantOfView:_roomScreens] && touch.view != self.view) {
    return NO;
  }
  return touch.type != UITouchTypeIndirectPointer || ![_roomScreens hasAScreenAt:[touch locationInView:_roomScreens]];
}

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover {
  if (hover.state == UIGestureRecognizerStateBegan || hover.state == UIGestureRecognizerStateChanged) {
    [self pointerIsAt:[hover locationInView:_roomScreens]];
  }
}

- (void)pointerIsAt:(CGPoint)point {
  _pointerIsOnAScreen = [_roomScreens hasAScreenAt:point];
}

- (BOOL)isHeldForTheRoomButton:(BOOL)pressed {
  return pressed && self.missesTheRoomButton && !_pointerIsOnAScreen;
}

- (void)showTheChosenBackground {
  UIColor* color          = self.appearanceView.background.chosen.color;
  _roomScreens.aloneColor = color == nil ? _roomColor : UIColor.clearColor;
  [_ground removeFromSuperview];
  if (color != nil) {
    _ground.backgroundColor = color;
    _ground.frame           = self.view.bounds;
    [self.view insertSubview:_ground belowSubview:_screen];
  }
}

- (AltoPortrait)chosenPortrait {
  return static_cast<AltoPortrait>(self.appearanceView.altos.chosenIndex);
}

- (void)portraitChosen {
  [_roomScreens choosePortrait:self.chosenPortrait];
}

- (void)showTheChosenPortrait {
  _roomScreens.portrait = self.chosenPortrait;
}

- (void)showTheChosenBorder {
  _roomScreens.borderColor = self.appearanceView.border.chosen.color;
}

- (void)offerTheWiringOf:(RoomScreensView*)roomScreens {
  self.appearanceView.offersWiring = roomScreens.offersWiring;
  [self.setupView setNeedsLayout];
}

- (void)showInPlaceOfTheScreen:(UIView*)roomScreens {
  if (_screen.superview == self.view) {
    [_screen removeFromSuperview];
  }
  [self.view insertSubview:roomScreens atIndex:0];
  [self.view setNeedsLayout];
}

- (void)followScreenView:(AltoScreenView*)screenView {
  [_touchMouse followScreenView:screenView];
}

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView {
  _helpView = helpView;
  [_rightPanel showHelpView:helpView usingInterimView:usingInterimView];
}

- (void)showTurn:(NSInteger)turn {
  [_helpView markTurn:turn];
  [self closeTheRightPanelWhereItCoversTheRoom];
}

- (void)offerStory {
  [_rightPanel offerStory];
}

- (void)showPaused:(BOOL)paused {
  [_rightPanel showPaused:paused];
  [_roomScreens showPaused:paused];
  [_pausedView removeFromSuperview];
  if (paused) {
    [self.view insertSubview:_pausedView aboveSubview:_screen];
    [self.view setNeedsLayout];
  }
}

- (void)openTheHelp {
  if (LobbyPage(PageGeometry::sizeOf(self.view.bounds.size)).isCompact()) {
    [_rightPanel foldInfo];
  }
  [self.view layoutIfNeeded];
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)openTheHelpOn:(NSString*)section {
  if (_rightPanel.showsSetup) {
    [self closeSetup];
  }
  [_rightPanel showUsingInterimOn:section];
  [self.view layoutIfNeeded];
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)typeText:(NSString*)text {
  _input->paste(text.UTF8String);
  [self becomeFirstResponder];
}

- (void)offerCommands:(const std::vector<RunCommand>&)commands {
  [self withdrawTheCommands];
  _commands = commands;
  if (_commands.empty()) {
    return;
  }
  [_keyboard offerTypeTitled:stringOf(RunCommandsCaption::title()) detail:stringOf(RunCommandsCaption::detail(_commands))];
  if (RunCommandsCaption::isMenu(_commands)) {
    _keyboard.typeButton.menu                     = [self commandsMenu];
    _keyboard.typeButton.showsMenuAsPrimaryAction = YES;
  }
  else {
    [_keyboard.typeButton addTarget:self action:@selector(typeTheCommand) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)showBackgroundOf:(const Run&)run inFolder:(const std::string&)folder {
  self.view.backgroundColor = [RunBackground pageColorOf:run inFolder:folder];
  UIImageView* image        = [RunBackground imageViewOf:run inFolder:folder];
  if (image != nil) {
    image.frame = self.view.bounds;
    [self.view insertSubview:image atIndex:0];
  }
  if ([RunBackground showsImageOf:run inFolder:folder]) {
    [_panels makePanelsStandOut];
  }
  _roomColor = [RunBackground colorOf:run];
  [self showTheChosenBackground];
}

- (void)withdrawTheCommands {
  [_keyboard withdrawType];
  [_keyboard.typeButton removeTarget:self action:@selector(typeTheCommand) forControlEvents:UIControlEventPrimaryActionTriggered];
  _keyboard.typeButton.menu                     = nil;
  _keyboard.typeButton.showsMenuAsPrimaryAction = NO;
}

- (UIMenu*)commandsMenu {
  __weak AltoViewController* weakSelf = self;
  return [RunCommandsMenu menuOf:_commands choose:^(NSInteger index) {
    [weakSelf typeCommandAt:index];
  }];
}

- (void)typeTheCommand {
  [self typeCommandAt:0];
}

- (void)typeCommandAt:(NSInteger)index {
  _input->paste(_commands.at((size_t) index).typed());
}

- (void)mouseLeftButtonPressed:(BOOL)pressed {
  if (_isWaiting || [self isHeldForTheRoomButton:pressed]) {
    return;
  }
  if (pressed) {
    _input->leftButtonDown();
  }
  else {
    _input->leftButtonUp();
  }
}

- (void)mouseMiddleButtonPressed:(BOOL)pressed {
  [self mouseButton:MouseButton::YELLOW pressed:pressed];
}

- (void)mouseRightButtonPressed:(BOOL)pressed {
  [self mouseButton:MouseButton::BLUE pressed:pressed];
}

- (void)mouseButton:(MouseButton)button pressed:(BOOL)pressed {
  if (_isWaiting || [self isHeldForTheRoomButton:pressed]) {
    return;
  }
  if (pressed) {
    _input->mouseButtonDown(button);
  }
  else {
    _input->mouseButtonUp(button);
  }
}

- (void)askToGoBackToLobby {
  __weak AltoViewController* weakSelf = self;
  [self askToLeaveAndThen:^{
    [weakSelf.delegate altoViewControllerDidAskForLobby:weakSelf];
  }];
}

- (void)askToLeaveAndThen:(void (^)(void))leave {
  if (_isWaiting) {
    leave();
    return;
  }
  [self ask:BackToLobby::question() warning:BackToLobby::warning(_altos) confirmation:BackToLobby::confirmation() andThen:leave];
}

- (void)askToPowerOff:(const std::string&)alto andThen:(void (^)(void))powerOff {
  [self ask:PowerOffQuestion::question(alto) warning:PowerOffQuestion::warning() confirmation:PowerOffQuestion::confirmation() andThen:powerOff];
}

- (void)ask:(const std::string&)question warning:(const std::string&)warning confirmation:(const std::string&)confirmation andThen:(void (^)(void))confirmed {
  [self presentViewController:[QuestionViewController asking:stringOf(question) warning:stringOf(warning) confirmation:stringOf(confirmation) andThen:confirmed] animated:YES completion:nil];
}

- (void)askToPauseOrResume {
  [self.delegate altoViewControllerDidAskToPauseOrResume:self];
}

- (void)askToSave {
  [self.delegate altoViewControllerDidAskToSave:self];
}

- (void)askForTheStory {
  [self.delegate altoViewControllerDidAskForTheStory:self];
}

- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures {
  return [self fillsTheScreen] ? UIRectEdgeBottom : UIRectEdgeNone;
}

- (BOOL)fillsTheScreen {
  UIWindow* window = self.view.window;
  return CGSizeEqualToSize(window.bounds.size, window.windowScene.screen.bounds.size);
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
