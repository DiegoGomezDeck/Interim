#import "MouseButtonsView.h"

#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "panels/MouseButtonTouches.hpp"
#include "panels/MouseButtonsLayout.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS  = 10;
static const CGFloat TITLE_SIZE     = 14;
static const CGFloat FULL_COMPONENT = 255;

static UIColor* colorOf(int red, int green, int blue) {
  return [UIColor colorWithRed:red / FULL_COMPONENT green:green / FULL_COMPONENT blue:blue / FULL_COMPONENT alpha:1];
}

@implementation MouseButtonsView {
  std::shared_ptr<MouseButtonListener> _listener;
  std::unique_ptr<MouseButtonTouches>  _touches;
  UILabel*                             _red;
  UILabel*                             _yellow;
  UILabel*                             _blue;
  PressedLook*                         _redLook;
  PressedLook*                         _yellowLook;
  PressedLook*                         _blueLook;
}

- (instancetype)initWithListener:(std::shared_ptr<MouseButtonListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<MouseButtonTouches>(_listener.get());
    _red                      = [self addButtonTitled:@"RED" color:colorOf(0xff, 0x45, 0x3a)];
    _yellow                   = [self addButtonTitled:@"YELLOW" color:colorOf(0xff, 0xd6, 0x0a)];
    _blue                     = [self addButtonTitled:@"BLUE" color:colorOf(0x40, 0x9c, 0xff)];
    _redLook                  = [self lookOf:_red];
    _yellowLook               = [self lookOf:_yellow];
    _blueLook                 = [self lookOf:_blue];
    self.multipleTouchEnabled = YES;
  }
  return self;
}

- (UILabel*)addButtonTitled:(NSString*)title color:(UIColor*)color {
  UILabel* button = [[UILabel alloc] initWithFrame:CGRectZero];
  button.text                      = title;
  button.textColor                 = LobbyPalette.background;
  button.textAlignment             = NSTextAlignmentCenter;
  button.font                      = [UIFont boldSystemFontOfSize:TITLE_SIZE];
  button.adjustsFontSizeToFitWidth = YES;
  button.backgroundColor           = color;
  button.layer.cornerRadius        = CORNER_RADIUS;
  button.layer.masksToBounds       = YES;
  [self addSubview:button];
  return button;
}

- (PressedLook*)lookOf:(UILabel*)button {
  UIColor* const color = button.backgroundColor;
  return [[PressedLook alloc] initWithChange:^(BOOL isPressed) {
    button.backgroundColor = isPressed ? LobbyPalette.background : color;
    button.textColor       = isPressed ? color : LobbyPalette.background;
  }];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const MouseButtonsLayout layout = [self layout];
  _red.frame    = PageGeometry::cgRectOf(layout.frameOf(MouseButton::RED));
  _yellow.frame = PageGeometry::cgRectOf(layout.frameOf(MouseButton::YELLOW));
  _blue.frame   = PageGeometry::cgRectOf(layout.frameOf(MouseButton::BLUE));
}

- (MouseButtonsLayout)layout {
  return MouseButtonsLayout(PageGeometry::rectOf(self.bounds));
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  for (UITouch* touch in touches) {
    if (touch.type != UITouchTypeIndirectPointer) {
      [self touch:touch beganAt:[touch locationInView:self]];
    }
  }
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  for (UITouch* touch in touches) {
    [self touchEnded:touch];
  }
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  for (UITouch* touch in touches) {
    [self touchEnded:touch];
  }
}

- (void)touch:(id)touch beganAt:(CGPoint)point {
  _touches->began([self keyOf:touch], PageGeometry::pointOf(point), [self layout]);
  [self showHeldButtons];
}

- (void)touchEnded:(id)touch {
  _touches->ended([self keyOf:touch]);
  [self showHeldButtons];
}

- (void)showHeldButtons {
  [_redLook hold:_touches->isHeld(MouseButton::RED)];
  [_yellowLook hold:_touches->isHeld(MouseButton::YELLOW)];
  [_blueLook hold:_touches->isHeld(MouseButton::BLUE)];
}

- (uintptr_t)keyOf:(id)touch {
  return (uintptr_t) (__bridge void*) touch;
}

@end
