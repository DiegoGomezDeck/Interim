#import "AltoViewController.h"

#import "AltoScreenView.h"
#import "AppearanceView.h"
#import "EdgePanelsController.h"
#import "HelpView.h"
#import "InfoView.h"
#import "KeyboardPanelView.h"
#import "KeysetView.h"
#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "PasteboardTextSource.h"
#import "PausedView.h"
#import "RightPanelView.h"
#import "RoomScreensView.h"
#import "RunBackground.h"
#import "RunCommandsMenu.h"
#import "TileButton.h"
#import "TouchMouse.h"

#include "Run.hpp"
#include "RunCommand.hpp"
#include "lobby/LobbyPage.hpp"
#include "panels/BackToLobby.hpp"
#include "panels/Edge.hpp"
#include "panels/PageOverHomeIndicator.hpp"
#include "panels/PanelThicknesses.hpp"
#include "panels/PausedSignLayout.hpp"
#include "panels/PowerOffQuestion.hpp"
#include "panels/RunCommandsCaption.hpp"
#include "room/RoomInput.hpp"

#include <vector>

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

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
    _ground.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [_rightPanel.lobbyButton addTarget:self action:@selector(askToGoBackToLobby) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.snapshotButton addTarget:self action:@selector(askToSave) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.pauseButton addTarget:self action:@selector(askToPauseOrResume) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_pausedView.resumeButton addTarget:self action:@selector(askToPauseOrResume) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.storyButton addTarget:self action:@selector(askForTheStory) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_rightPanel.appearanceView.titleBarsSwitch addTarget:self action:@selector(showOrHideTheTitles) forControlEvents:UIControlEventValueChanged];
    [_rightPanel.appearanceView.background addTarget:self action:@selector(showTheChosenBackground) forControlEvents:UIControlEventValueChanged];
    [_rightPanel.appearanceView.border addTarget:self action:@selector(showTheChosenBorder) forControlEvents:UIControlEventValueChanged];
    [_keyboard.pasteButton addTarget:self action:@selector(pasteFromClipboard) forControlEvents:UIControlEventPrimaryActionTriggered];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(releaseTheInput) name:UIApplicationWillResignActiveNotification object:nil];
  }
  return self;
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
  [_panels closeAtEdge:Edge::BOTTOM onTapOf:_keyboard.closeButton];
  [_panels closeAtEdge:Edge::LEFT onTapOf:_keyset.closeButton];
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
  [self placeThePausedView];
  [self setNeedsUpdateOfScreenEdgesDeferringSystemGestures];
}

- (void)placeThePausedView {
  const CGRect           uncovered = [self overTheHomeIndicator:_panels.uncoveredRect];
  const PausedSignLayout layout(PageGeometry::rectOf(uncovered), PageGeometry::sizeOf([_pausedView sizeThatFits:uncovered.size]));
  _pausedView.frame  = PageGeometry::cgRectOf(layout.frame());
  _pausedView.hidden = !layout.fits();
}

- (CGRect)overTheHomeIndicator:(CGRect)free {
  return PageGeometry::cgRectOf(PageOverHomeIndicator::of(PageGeometry::rectOf(self.view.bounds), PageGeometry::rectOf(_panels.pageRect), PageGeometry::rectOf(free)));
}

- (void)fitThePanelsToThePage {
  const PanelThicknesses thicknesses = [self panelThicknesses];
  [_panels resizePanelAtEdge:Edge::RIGHT thickness:[self panelThicknessesInTheWholeView].rightPanel()];
  [_panels resizePanelAtEdge:Edge::BOTTOM thickness:thicknesses.keyboardPanel()];
  [_panels layPanelAtEdge:Edge::LEFT along:thicknesses.keysetSide()];
  [_panels resizePanelAtEdge:Edge::LEFT thickness:thicknesses.keysetPanel()];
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
  if (self.presentedViewController != nil) {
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

- (void)releaseTheInput {
  _input->releaseAll();
}

- (NSArray<UIKeyCommand*>*)keyCommands {
  return @[[UIKeyCommand keyCommandWithInput:@"v" modifierFlags:UIKeyModifierCommand action:@selector(paste:)]];
}

- (BOOL)canPerformAction:(SEL)action withSender:(id)sender {
  return action == @selector(paste:) || [super canPerformAction:action withSender:sender];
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
  _rightPanel.nameLabel.text = name;
}

- (void)showRoomScreens:(RoomScreensView*)roomScreens {
  if (self.isViewLoaded) {
    [self showInPlaceOfTheScreen:roomScreens];
  }
  _screen                  = roomScreens;
  _roomScreens             = roomScreens;
  _roomScreens.showsTitles = _rightPanel.appearanceView.titleBarsSwitch.on;
  [self showTheChosenBorder];
  _altos                   = (int) roomScreens.titleViews.count;
  [_touchMouse followScreenView:nil];
  if (roomScreens.hasOverview) {
    [_rightPanel offerOverview];
    [_rightPanel.overviewButton addTarget:roomScreens action:@selector(showOverview) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)showOrHideTheTitles {
  _roomScreens.showsTitles = _rightPanel.appearanceView.titleBarsSwitch.on;
}

- (void)showTheChosenBackground {
  UIColor* color          = _rightPanel.appearanceView.background.chosen.color;
  _roomScreens.aloneColor = color == nil ? _roomColor : UIColor.clearColor;
  [_ground removeFromSuperview];
  if (color != nil) {
    _ground.backgroundColor = color;
    _ground.frame           = self.view.bounds;
    [self.view insertSubview:_ground belowSubview:_screen];
  }
}

- (void)showTheChosenBorder {
  _roomScreens.borderColor = _rightPanel.appearanceView.border.chosen.color;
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
  if ([self panelThicknessesInTheWholeView].rightPanelCoversTheRoom()) {
    [_panels closeAtEdge:Edge::RIGHT];
  }
}

- (void)offerStory {
  [_rightPanel offerStory];
}

- (void)showPaused:(BOOL)paused {
  [_rightPanel showPaused:paused];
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
  [self ask:BackToLobby::question() warning:BackToLobby::warning(_altos) confirmation:BackToLobby::confirmation() andThen:leave];
}

- (void)askToPowerOff:(const std::string&)alto andThen:(void (^)(void))powerOff {
  [self ask:PowerOffQuestion::question(alto) warning:PowerOffQuestion::warning() confirmation:PowerOffQuestion::confirmation() andThen:powerOff];
}

- (void)ask:(const std::string&)question warning:(const std::string&)warning confirmation:(const std::string&)confirmation andThen:(void (^)(void))confirmed {
  UIAlertController* alert = [UIAlertController alertControllerWithTitle:stringOf(question) message:stringOf(warning) preferredStyle:UIAlertControllerStyleAlert];
  [alert addAction:[UIAlertAction actionWithTitle:stringOf(confirmation) style:UIAlertActionStyleDestructive handler:^(UIAlertAction* action) {
    confirmed();
  }]];
  [alert addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
  [self presentViewController:alert animated:YES completion:nil];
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
  return [self fillsTheScreen] ? UIRectEdgeBottom | UIRectEdgeLeft | UIRectEdgeRight : UIRectEdgeNone;
}

- (BOOL)fillsTheScreen {
  UIWindow* window = self.view.window;
  return CGSizeEqualToSize(window.bounds.size, window.windowScene.screen.bounds.size);
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
