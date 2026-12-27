#import "KeyboardPanelView.h"

#import "AltoKeyboardView.h"
#import "CloseButton.h"
#import "KeyCapCaption.h"
#import "LobbyPalette.h"
#import "MouseButtonsView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "panels/KeyboardPanelLayout.hpp"

static const CGFloat CORNER_RADIUS  = 6;
static const CGFloat EDGE_THICKNESS = 1;

@implementation KeyboardPanelView {
  UIView*           _edge;
  MouseButtonsView* _mouseButtons;
  AltoKeyboardView* _keyboard;
}

- (instancetype)initWithKeyListener:(std::shared_ptr<AltoKeyListener>)keyListener mouseButtonListener:(std::shared_ptr<MouseButtonListener>)mouseButtonListener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _edge                 = [[UIView alloc] initWithFrame:CGRectZero];
    _edge.backgroundColor = LobbyPalette.background;
    _closeButton          = [CloseButton onBeige];
    _pasteButton          = [self buttonTitled:@"Paste" detail:@"text → Alto"];
    _typeButton           = [self buttonTitled:@"" detail:@""];
    _typeButton.hidden    = YES;
    _mouseButtons         = [[MouseButtonsView alloc] initWithListener:mouseButtonListener];
    _keyboard             = [[AltoKeyboardView alloc] initWithListener:keyListener];
    self.backgroundColor  = LobbyPalette.beige;
    [self addSubview:_edge];
    [self addSubview:_closeButton];
    [self addSubview:_pasteButton];
    [self addSubview:_typeButton];
    [self addSubview:_mouseButtons];
    [self addSubview:_keyboard];
  }
  return self;
}

- (UIButton*)buttonTitled:(NSString*)title detail:(NSString*)detail {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeSystem];
  [self caption:button title:title detail:detail];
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
  [self caption:_typeButton title:title detail:detail];
  _typeButton.hidden = NO;
}

- (void)withdrawType {
  _typeButton.hidden = YES;
}

- (void)caption:(UIButton*)button title:(NSString*)title detail:(NSString*)detail {
  [button setAttributedTitle:[KeyCapCaption captionWithTitle:title detail:detail color:LobbyPalette.accent] forState:UIControlStateNormal];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeyboardPanelLayout layout = KeyboardPanelLayout(PageGeometry::rectOf(self.bounds));
  _edge.frame         = CGRectMake(0, 0, CGRectGetWidth(self.bounds), EDGE_THICKNESS);
  _closeButton.frame  = PageGeometry::cgRectOf(layout.closeFrame());
  _pasteButton.frame  = PageGeometry::cgRectOf(layout.pasteFrame());
  _typeButton.frame   = PageGeometry::cgRectOf(layout.commandFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
  _keyboard.frame     = PageGeometry::cgRectOf(layout.keysArea());
}

@end
