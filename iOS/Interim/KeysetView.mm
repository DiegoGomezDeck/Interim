#import "KeysetView.h"

#import "CloseButton.h"
#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "panels/KeysetLayout.hpp"
#include "panels/KeysetTouches.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS  = 10;
static const CGFloat LABEL_SIZE     = 17;
static const CGFloat EDGE_THICKNESS = 1;

@implementation KeysetView {
  std::shared_ptr<KeysetListener> _listener;
  std::unique_ptr<KeysetTouches>  _touches;
  NSMutableArray<UILabel*>*       _keys;
  NSMutableArray<PressedLook*>*   _looks;
  UIView*                         _edge;
}

- (instancetype)initWithListener:(std::shared_ptr<KeysetListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<KeysetTouches>(_listener.get());
    _keys                     = [NSMutableArray array];
    _looks                    = [NSMutableArray array];
    _edge                     = [[UIView alloc] initWithFrame:CGRectZero];
    _edge.backgroundColor     = LobbyPalette.background;
    _closeButton              = [CloseButton onBeige];
    self.backgroundColor      = LobbyPalette.beige;
    self.multipleTouchEnabled = YES;
    [self addSubview:_edge];
    [self addSubview:_closeButton];
    for (int key = 0; key < KeysetLayout::KEYS; key++) {
      UILabel* label = [self addKeyLabelled:key];
      [_keys addObject:label];
      [_looks addObject:[self lookOf:label]];
    }
  }
  return self;
}

- (UILabel*)addKeyLabelled:(int)number {
  UILabel* key = [[UILabel alloc] initWithFrame:CGRectZero];
  key.text                = [NSString stringWithFormat:@"%d", number];
  key.textColor           = LobbyPalette.background;
  key.textAlignment       = NSTextAlignmentCenter;
  key.font                = [UIFont systemFontOfSize:LABEL_SIZE];
  key.backgroundColor     = UIColor.whiteColor;
  key.layer.cornerRadius  = CORNER_RADIUS;
  key.layer.masksToBounds = YES;
  [self addSubview:key];
  return key;
}

- (PressedLook*)lookOf:(UILabel*)key {
  return [[PressedLook alloc] initWithChange:^(BOOL isPressed) {
    key.backgroundColor = isPressed ? LobbyPalette.accent : UIColor.whiteColor;
  }];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const KeysetLayout layout = [self layout];
  _edge.frame        = CGRectMake(CGRectGetMaxX(self.bounds) - EDGE_THICKNESS, 0, EDGE_THICKNESS, CGRectGetHeight(self.bounds));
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
  [_looks enumerateObjectsUsingBlock:^(PressedLook* look, NSUInteger key, BOOL* stop) {
    [look hold:self->_touches->isHeld((KeysetKey) key)];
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
