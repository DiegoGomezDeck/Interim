#import "KeysetView.h"

#import "CloseButton.h"
#import "PageGeometry.hpp"

#include "panels/KeysetLayout.hpp"
#include "panels/KeysetTouches.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS = 10;
static const CGFloat LABEL_SIZE    = 17;
static const CGFloat IDLE_WHITE    = 0.28;
static const CGFloat HELD_WHITE    = 0.6;

@implementation KeysetView {
  std::shared_ptr<KeysetListener> _listener;
  std::unique_ptr<KeysetTouches>  _touches;
  NSMutableArray<UILabel*>*       _keys;
  UIColor*                        _idleColor;
  UIColor*                        _heldColor;
}

- (instancetype)initWithListener:(std::shared_ptr<KeysetListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<KeysetTouches>(_listener.get());
    _keys                     = [NSMutableArray array];
    _idleColor                = [UIColor colorWithWhite:IDLE_WHITE alpha:1];
    _heldColor                = [UIColor colorWithWhite:HELD_WHITE alpha:1];
    _closeButton              = [CloseButton onDark];
    self.multipleTouchEnabled = YES;
    [self addSubview:_closeButton];
    for (int key = 0; key < KeysetLayout::KEYS; key++) {
      [_keys addObject:[self addKeyLabelled:key]];
    }
  }
  return self;
}

- (UILabel*)addKeyLabelled:(int)number {
  UILabel* key = [[UILabel alloc] initWithFrame:CGRectZero];
  key.text                = [NSString stringWithFormat:@"%d", number];
  key.textColor           = UIColor.whiteColor;
  key.textAlignment       = NSTextAlignmentCenter;
  key.font                = [UIFont systemFontOfSize:LABEL_SIZE];
  key.backgroundColor     = _idleColor;
  key.layer.cornerRadius  = CORNER_RADIUS;
  key.layer.masksToBounds = YES;
  [self addSubview:key];
  return key;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeysetLayout layout = [self layout];
  _closeButton.frame = PageGeometry::cgRectOf(layout.closeFrame());
  [self forEachKey:^(KeysetKey key, UILabel* label) {
    label.frame = PageGeometry::cgRectOf(layout.frameOf(key));
  }];
}

- (KeysetLayout)layout {
  return KeysetLayout(PageGeometry::rectOf(self.bounds));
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
  [self showHeldKeys];
}

- (void)touchEnded:(id)touch {
  _touches->ended([self keyOf:touch]);
  [self showHeldKeys];
}

- (void)showHeldKeys {
  [self forEachKey:^(KeysetKey key, UILabel* label) {
    label.backgroundColor = self->_touches->isHeld(key) ? self->_heldColor : self->_idleColor;
  }];
}

- (void)forEachKey:(void (^)(KeysetKey key, UILabel* label))action {
  [_keys enumerateObjectsUsingBlock:^(UILabel* label, NSUInteger index, BOOL* stop) {
    action((KeysetKey) index, label);
  }];
}

- (uintptr_t)keyOf:(id)touch {
  return (uintptr_t) (__bridge void*) touch;
}

@end
