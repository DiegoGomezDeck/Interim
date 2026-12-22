#import "MouseButtonsView.h"

#import "PageGeometry.hpp"

#include "panels/MouseButtonTouches.hpp"
#include "panels/MouseButtonsLayout.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS = 10;
static const CGFloat TINT_ALPHA    = 0.3;
static const CGFloat TITLE_SIZE    = 14;

@implementation MouseButtonsView {
  std::shared_ptr<MouseButtonListener> _listener;
  std::unique_ptr<MouseButtonTouches>  _touches;
  UILabel*                             _red;
  UILabel*                             _yellow;
  UILabel*                             _blue;
}

- (instancetype)initWithListener:(std::shared_ptr<MouseButtonListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<MouseButtonTouches>(_listener.get());
    _red                      = [self addButtonTitled:@"RED" color:UIColor.systemRedColor];
    _yellow                   = [self addButtonTitled:@"YELLOW" color:UIColor.systemYellowColor];
    _blue                     = [self addButtonTitled:@"BLUE" color:UIColor.systemBlueColor];
    self.multipleTouchEnabled = YES;
  }
  return self;
}

- (UILabel*)addButtonTitled:(NSString*)title color:(UIColor*)color {
  UILabel* button = [[UILabel alloc] initWithFrame:CGRectZero];
  button.text                      = title;
  button.textColor                 = color;
  button.textAlignment             = NSTextAlignmentCenter;
  button.font                      = [UIFont boldSystemFontOfSize:TITLE_SIZE];
  button.adjustsFontSizeToFitWidth = YES;
  button.backgroundColor           = [color colorWithAlphaComponent:TINT_ALPHA];
  button.layer.cornerRadius        = CORNER_RADIUS;
  button.layer.masksToBounds       = YES;
  [self addSubview:button];
  return button;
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
}

- (void)touchEnded:(id)touch {
  _touches->ended([self keyOf:touch]);
}

- (uintptr_t)keyOf:(id)touch {
  return (uintptr_t) (__bridge void*) touch;
}

@end
