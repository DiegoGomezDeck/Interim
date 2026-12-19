#import "KeyboardPanelView.h"

#import "AltoKeyboardView.h"
#import "KeyCapCaption.h"
#import "MouseButtonsView.h"
#import "PageGeometry.hpp"

#include "KeyboardPanelLayout.hpp"

static const CGFloat CORNER_RADIUS = 6;
static const CGFloat TINT_ALPHA    = 0.18;

@implementation KeyboardPanelView {
  MouseButtonsView* _mouseButtons;
  AltoKeyboardView* _keyboard;
}

- (instancetype)initWithKeyListener:(AltoKeyListener*)keyListener mouseButtonListener:(MouseButtonListener*)mouseButtonListener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _pasteButton  = [self pasteButtonTinted:[UIColor colorWithRed:0.54 green:0.71 blue:1 alpha:1]];
    _mouseButtons = [[MouseButtonsView alloc] initWithListener:mouseButtonListener];
    _keyboard     = [[AltoKeyboardView alloc] initWithListener:keyListener];
    [self addSubview:_pasteButton];
    [self addSubview:_mouseButtons];
    [self addSubview:_keyboard];
  }
  return self;
}

- (UIButton*)pasteButtonTinted:(UIColor*)color {
  UIButton* paste = [UIButton buttonWithType:UIButtonTypeSystem];
  UIColor*  muted = [UIColor colorWithRed:0.6 green:0.63 blue:0.67 alpha:1];
  [paste setAttributedTitle:[KeyCapCaption captionWithTitle:@"Paste" detail:@"text → Alto" color:color detailColor:muted] forState:UIControlStateNormal];
  paste.titleLabel.numberOfLines             = 2;
  paste.titleLabel.textAlignment             = NSTextAlignmentCenter;
  paste.titleLabel.adjustsFontSizeToFitWidth = YES;
  paste.backgroundColor                      = [color colorWithAlphaComponent:TINT_ALPHA];
  paste.layer.cornerRadius                   = CORNER_RADIUS;
  paste.layer.masksToBounds                  = YES;
  return paste;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeyboardPanelLayout layout = KeyboardPanelLayout(PageGeometry::rectOf(self.bounds));
  _pasteButton.frame  = PageGeometry::cgRectOf(layout.pasteFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
  _keyboard.frame     = PageGeometry::cgRectOf(layout.keysArea());
}

@end
