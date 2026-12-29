#import "KeyboardPanelView.h"

#import "AltoKeyboardView.h"
#import "CloseButton.h"
#import "KeyCapCaption.h"
#import "LobbyPalette.h"
#import "MouseButtonsView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "panels/KeyboardPanelLayout.hpp"

static NSString* const PASTE         = @"Paste";
static NSString* const PASTE_DETAIL  = @"text → Alto";
static const CGFloat   CORNER_RADIUS = 6;

@implementation KeyboardPanelView {
  MouseButtonsView* _mouseButtons;
  AltoKeyboardView* _keyboard;
  NSString*         _typeTitle;
  NSString*         _typeDetail;
  BOOL              _hidesDetails;
}

- (instancetype)initWithKeyListener:(std::shared_ptr<AltoKeyListener>)keyListener mouseButtonListener:(std::shared_ptr<MouseButtonListener>)mouseButtonListener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _closeButton       = [CloseButton onBeige];
    _pasteButton       = [self newButton];
    _typeButton        = [self newButton];
    _typeButton.hidden = YES;
    _typeTitle         = @"";
    _typeDetail        = @"";
    _mouseButtons      = [[MouseButtonsView alloc] initWithListener:mouseButtonListener];
    _keyboard          = [[AltoKeyboardView alloc] initWithListener:keyListener];
    [self addSubview:_closeButton];
    [self addSubview:_pasteButton];
    [self addSubview:_typeButton];
    [self addSubview:_mouseButtons];
    [self addSubview:_keyboard];
    [self captionTheButtons];
  }
  return self;
}

- (UIButton*)newButton {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeSystem];
  button.titleLabel.numberOfLines             = 2;
  button.titleLabel.textAlignment             = NSTextAlignmentCenter;
  button.titleLabel.adjustsFontSizeToFitWidth = YES;
  button.backgroundColor                      = LobbyPalette.background;
  button.layer.cornerRadius                   = CORNER_RADIUS;
  button.layer.masksToBounds                  = YES;
  [PressedLook follow:button];
  return button;
}

- (void)offerTypeTitled:(NSString*)title detail:(NSString*)detail {
  _typeTitle         = title;
  _typeDetail        = detail;
  _typeButton.hidden = NO;
  [self captionTheButtons];
}

- (void)withdrawType {
  _typeButton.hidden = YES;
}

- (void)captionTheButtons {
  [self caption:_pasteButton title:PASTE detail:_hidesDetails ? @"" : PASTE_DETAIL];
  [self caption:_typeButton title:_typeTitle detail:_hidesDetails ? @"" : _typeDetail];
}

- (void)hideDetails:(BOOL)hides {
  if (_hidesDetails != hides) {
    _hidesDetails = hides;
    [self captionTheButtons];
  }
}

- (void)caption:(UIButton*)button title:(NSString*)title detail:(NSString*)detail {
  [button setAttributedTitle:[KeyCapCaption captionWithTitle:title detail:detail color:LobbyPalette.accent] forState:UIControlStateNormal];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeyboardPanelLayout layout = KeyboardPanelLayout(PageGeometry::rectOf(self.bounds));
  [self hideDetails:!layout.hasRoomForDetails()];
  _closeButton.frame  = PageGeometry::cgRectOf(layout.closeFrame());
  _pasteButton.frame  = PageGeometry::cgRectOf(layout.pasteFrame());
  _typeButton.frame   = PageGeometry::cgRectOf(layout.commandFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
  _keyboard.frame     = PageGeometry::cgRectOf(layout.keysArea());
}

@end
