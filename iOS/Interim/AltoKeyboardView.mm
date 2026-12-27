#import "AltoKeyboardView.h"

#import "KeyCapCaption.h"
#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "panels/AltoKeyTouches.hpp"
#include "panels/AltoKeyboardLayout.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS = 6;
static const CGFloat LABEL_SIZE    = 15;
static const CGFloat SWAT_SIZE     = 12;

@implementation AltoKeyboardView {
  std::shared_ptr<AltoKeyListener> _listener;
  std::unique_ptr<AltoKeyTouches>  _touches;
  NSMutableArray<UILabel*>*        _keyCaps;
  NSMutableArray<PressedLook*>*    _looks;
  UILabel*                         _abort;
  PressedLook*                     _abortLook;
}

- (instancetype)initWithListener:(std::shared_ptr<AltoKeyListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<AltoKeyTouches>(_listener.get());
    _keyCaps                  = [NSMutableArray array];
    _looks                    = [NSMutableArray array];
    self.multipleTouchEnabled = YES;
    for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
      [_keyCaps addObject:[self addKeyCapLabelled:keyCap.label]];
    }
    [self shrinkSwat];
    [self forEachKeyCap:^(const AltoKeyCap& keyCap, UILabel* label) {
      [self->_looks addObject:[self lookOf:label idleColor:[self idleColorOf:keyCap] idleTextColor:[self idleTextColorOf:keyCap]]];
    }];
    _abort     = [self addAbort];
    _abortLook = [self lookOfAbort:_abort];
  }
  return self;
}

- (UILabel*)addKeyCapLabelled:(const std::string&)label {
  UILabel* keyCap = [[UILabel alloc] initWithFrame:CGRectZero];
  keyCap.text                      = [NSString stringWithUTF8String:label.c_str()];
  keyCap.textAlignment             = NSTextAlignmentCenter;
  keyCap.numberOfLines             = 2;
  keyCap.font                      = [UIFont systemFontOfSize:LABEL_SIZE];
  keyCap.adjustsFontSizeToFitWidth = YES;
  keyCap.layer.cornerRadius        = CORNER_RADIUS;
  keyCap.layer.masksToBounds       = YES;
  [self addSubview:keyCap];
  return keyCap;
}

- (PressedLook*)lookOf:(UILabel*)keyCap idleColor:(UIColor*)idleColor idleTextColor:(UIColor*)idleTextColor {
  PressedLook* look = [[PressedLook alloc] initWithChange:^(BOOL isPressed) {
    keyCap.backgroundColor = isPressed ? LobbyPalette.accent : idleColor;
    keyCap.textColor       = isPressed ? LobbyPalette.background : idleTextColor;
  }];
  [look cancel];
  return look;
}

- (PressedLook*)lookOfAbort:(UILabel*)abort {
  PressedLook* look = [[PressedLook alloc] initWithChange:^(BOOL isPressed) {
    abort.backgroundColor = isPressed ? LobbyPalette.accent : LobbyPalette.danger;
  }];
  [look cancel];
  return look;
}

- (UILabel*)addAbort {
  UILabel* abort = [[UILabel alloc] initWithFrame:CGRectZero];
  abort.attributedText            = [KeyCapCaption captionWithTitle:@"Abort" detail:@"left ⇧ + SWAT" color:LobbyPalette.background];
  abort.textAlignment             = NSTextAlignmentCenter;
  abort.numberOfLines             = 2;
  abort.adjustsFontSizeToFitWidth = YES;
  abort.layer.cornerRadius        = CORNER_RADIUS;
  abort.layer.masksToBounds       = YES;
  [self addSubview:abort];
  return abort;
}

- (void)shrinkSwat {
  [self forEachKeyCap:^(const AltoKeyCap& keyCap, UILabel* label) {
    if (keyCap.key == AltoKey::BLANK_BOTTOM) {
      label.font = [UIFont boldSystemFontOfSize:SWAT_SIZE];
    }
  }];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AltoKeyboardLayout layout = [self layout];
  [self forEachKeyCap:^(const AltoKeyCap& keyCap, UILabel* label) {
    label.frame = PageGeometry::cgRectOf(layout.frameOf(keyCap.key));
  }];
  _abort.frame = PageGeometry::cgRectOf(layout.abortFrame());
}

- (AltoKeyboardLayout)layout {
  return AltoKeyboardLayout(PageGeometry::rectOf(self.bounds));
}

- (void)forEachKeyCap:(void (^)(const AltoKeyCap& keyCap, UILabel* label))action {
  const std::vector<AltoKeyCap>& keyCaps = AltoKeyboardLayout::keyCaps();
  for (NSUInteger index = 0; index < keyCaps.size(); index++) {
    action(keyCaps[index], _keyCaps[index]);
  }
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  for (UITouch* touch in touches) {
    [self touch:touch beganAt:[touch locationInView:self]];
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
  const std::vector<AltoKeyCap>& keyCaps = AltoKeyboardLayout::keyCaps();
  for (NSUInteger index = 0; index < keyCaps.size(); index++) {
    [_looks[index] hold:_touches->isHeld(keyCaps[index].key)];
  }
  [_abortLook hold:_touches->isAbortHeld()];
}

- (UIColor*)idleColorOf:(const AltoKeyCap&)keyCap {
  return keyCap.isSpecial() ? LobbyPalette.background : UIColor.whiteColor;
}

- (UIColor*)idleTextColorOf:(const AltoKeyCap&)keyCap {
  if (keyCap.key == AltoKey::BLANK_BOTTOM) {
    return LobbyPalette.danger;
  }
  return keyCap.isSpecial() ? UIColor.whiteColor : LobbyPalette.background;
}

- (uintptr_t)keyOf:(id)touch {
  return (uintptr_t) (__bridge void*) touch;
}

@end
