#import "AltoViewController.h"

#import "AltoScreenView.h"
#import "EdgePanelsController.h"
#import "InfoView.h"
#import "InputDevices_iPad.hpp"
#import "KeyboardPanelView.h"
#import "KeysetView.h"
#import "PageGeometry.hpp"
#import "PasteboardTextSource.h"
#import "RightPanelView.h"
#import "TouchMouse.h"

#include "Edge.hpp"
#include "InfoArea.hpp"

#include <optional>

static const CGFloat   RIGHT_PANEL    = 360;
static const CGFloat   KEYBOARD_PANEL = 280;
static const CGFloat   KEYSET_PANEL   = 300;
static const CGFloat   SHOWN          = 1;
static const CGFloat   HIDDEN         = 0;
static NSString* const SWITCHING_OFF  = @"The Alto is switched off, and whatever it had in memory is lost.";

@interface AltoViewController () <InfoViewDelegate>
@end

@implementation AltoViewController {
  AltoScreenView*    _screenView;
  InfoView*          _infoView;
  InputDevices_iPad* _input;
  HardwareMouse*     _mouse;
  TouchMouse*        _touchMouse;
  RightPanelView*    _rightPanel;
  KeyboardPanelView* _keyboard;
  KeysetView*        _keyset;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView infoView:(InfoView*)infoView panelInfoView:(InfoView*)panelInfoView input:(InputDevices_iPad*)input {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _screenView   = screenView;
    _infoView     = infoView;
    _input        = input;
    _mouse        = [[HardwareMouse alloc] initWithListener:self];
    _touchMouse   = [[TouchMouse alloc] initWithScreenView:screenView input:input];
    _rightPanel   = [[RightPanelView alloc] initWithInfoView:panelInfoView];
    _keyboard     = [[KeyboardPanelView alloc] initWithKeyListener:input mouseButtonListener:input];
    _keyset       = [[KeysetView alloc] initWithListener:input];
    _clipboard    = [[PasteboardTextSource alloc] init];
    [_rightPanel.runsButton addTarget:self action:@selector(askToGoBackToRuns) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_keyboard.pasteButton addTarget:self action:@selector(pasteFromClipboard) forControlEvents:UIControlEventPrimaryActionTriggered];
    panelInfoView.delegate = self;
    [self lockPointerAgainOn:UIPointerLockStateDidChangeNotification];
    [self lockPointerAgainOn:UISceneDidActivateNotification];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_screenView];
  [self.view addSubview:_infoView];
  _panels = [[EdgePanelsController alloc] initWithPage:self.view];
  [_panels addOverlayPanel:_rightPanel atEdge:Edge::RIGHT thickness:RIGHT_PANEL];
  [_panels addPanel:_keyboard atEdge:Edge::BOTTOM thickness:KEYBOARD_PANEL];
  [_panels addPanel:_keyset atEdge:Edge::LEFT thickness:KEYSET_PANEL];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  [_panels layOutPanels];
  _screenView.frame = [_screenView frameInPage:_panels.pageRect free:_panels.freeRect];
  [self placeInfo];
}

- (void)placeInfo {
  const CGRect                  screen = [_screenView screenInPage:_panels.pageRect free:_panels.freeRect];
  const std::optional<PageRect> area   = InfoArea::in(PageGeometry::rectOf(_panels.freeRect), PageGeometry::rectOf(screen));
  const BOOL                    shown  = area && ![_panels isOpenAtEdge:Edge::RIGHT];
  _infoView.alpha = shown ? SHOWN : HIDDEN;
  if (shown) {
    _infoView.frame = PageGeometry::cgRectOf(*area);
  }
}

- (void)viewDidAppear:(BOOL)animated {
  [super viewDidAppear:animated];
  [self becomeFirstResponder];
}

- (BOOL)canBecomeFirstResponder {
  return YES;
}

- (void)pressesBegan:(NSSet<UIPress*>*)presses withEvent:(UIPressesEvent*)event {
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

- (void)mouseMovedByX:(double)dx y:(double)dy {
  if (self.isPointerLocked) {
    _input->mouseMoved(dx, dy);
  }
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

- (void)infoViewDidShowHalt:(InfoView*)infoView {
  [_panels openAtEdge:Edge::RIGHT];
}

- (void)askToGoBackToRuns {
  UIAlertController*         alert    = [UIAlertController alertControllerWithTitle:@"Back to the runs?" message:SWITCHING_OFF preferredStyle:UIAlertControllerStyleAlert];
  __weak AltoViewController* weakSelf = self;
  [alert addAction:[UIAlertAction actionWithTitle:@"Back to runs" style:UIAlertActionStyleDestructive handler:^(UIAlertAction* action) {
    [weakSelf.delegate altoViewControllerDidAskForRuns:weakSelf];
  }]];
  [alert addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
  [self presentViewController:alert animated:YES completion:nil];
}

- (void)lockPointerAgainOn:(NSNotificationName)notificationName {
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(lockPointerAgain) name:notificationName object:nil];
}

- (BOOL)isPointerLocked {
  return self.viewIfLoaded.window.windowScene.pointerLockState.isLocked;
}

- (void)lockPointerAgain {
  if (!self.isPointerLocked) {
    [self setNeedsUpdateOfPrefersPointerLocked];
  }
}

- (BOOL)prefersPointerLocked {
  return YES;
}

- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures {
  return UIRectEdgeBottom | UIRectEdgeLeft | UIRectEdgeRight;
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
