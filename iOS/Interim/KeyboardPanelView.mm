#import "KeyboardPanelView.h"

#import "AltoKeyboardView.h"
#import "CloseButton.h"
#import "KeyCapCaption.h"
#import "MouseButtonsView.h"
#import "PageGeometry.hpp"

#include "panels/KeyboardPanelLayout.hpp"

static const CGFloat CORNER_RADIUS = 6;
static const CGFloat TINT_ALPHA    = 0.18;

@implementation KeyboardPanelView {
  MouseButtonsView* _mouseButtons;
  AltoKeyboardView* _keyboard;
}

- (instancetype)initWithKeyListener:(std::shared_ptr<AltoKeyListener>)keyListener mouseButtonListener:(std::shared_ptr<MouseButtonListener>)mouseButtonListener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _closeButton       = [CloseButton onDark];
    _pasteButton       = [self buttonTitled:@"Paste" detail:@"text → Alto" tinted:[UIColor colorWithRed:0.54 green:0.71 blue:1 alpha:1]];
    _typeButton        = [self buttonTitled:@"" detail:@"" tinted:[self typeColor]];
    _typeButton.hidden = YES;
    _mouseButtons      = [[MouseButtonsView alloc] initWithListener:mouseButtonListener];
    _keyboard          = [[AltoKeyboardView alloc] initWithListener:keyListener];
    [self addSubview:_closeButton];
    [self addSubview:_pasteButton];
    [self addSubview:_typeButton];
    [self addSubview:_mouseButtons];
    [self addSubview:_keyboard];
  }
  return self;
}

- (UIButton*)buttonTitled:(NSString*)title detail:(NSString*)detail tinted:(UIColor*)color {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeSystem];
  [self caption:button title:title detail:detail tinted:color];
  button.titleLabel.numberOfLines             = 2;
  button.titleLabel.textAlignment             = NSTextAlignmentCenter;
  button.titleLabel.adjustsFontSizeToFitWidth = YES;
  button.backgroundColor                      = [color colorWithAlphaComponent:TINT_ALPHA];
  button.layer.cornerRadius                   = CORNER_RADIUS;
  button.layer.masksToBounds                  = YES;
  return button;
}

- (UIColor*)typeColor {
  return [UIColor colorWithRed:0.55 green:0.85 blue:0.6 alpha:1];
}

- (void)offerTypeTitled:(NSString*)title detail:(NSString*)detail {
  [self caption:_typeButton title:title detail:detail tinted:[self typeColor]];
  _typeButton.hidden = NO;
}

- (void)withdrawType {
  _typeButton.hidden = YES;
}

- (void)caption:(UIButton*)button title:(NSString*)title detail:(NSString*)detail tinted:(UIColor*)color {
  UIColor* muted = [UIColor colorWithRed:0.6 green:0.63 blue:0.67 alpha:1];
  [button setAttributedTitle:[KeyCapCaption captionWithTitle:title detail:detail color:color detailColor:muted] forState:UIControlStateNormal];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeyboardPanelLayout layout = KeyboardPanelLayout(PageGeometry::rectOf(self.bounds));
  _closeButton.frame  = PageGeometry::cgRectOf(layout.closeFrame());
  _pasteButton.frame  = PageGeometry::cgRectOf(layout.pasteFrame());
  _typeButton.frame   = PageGeometry::cgRectOf(layout.commandFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
  _keyboard.frame     = PageGeometry::cgRectOf(layout.keysArea());
}

@end
