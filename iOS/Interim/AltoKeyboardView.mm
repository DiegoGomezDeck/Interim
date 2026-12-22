#import "AltoKeyboardView.h"

#import "KeyCapCaption.h"
#import "PageGeometry.hpp"

#include "panels/AltoKeyTouches.hpp"
#include "panels/AltoKeyboardLayout.hpp"

#include <memory>

static const CGFloat CORNER_RADIUS = 6;
static const CGFloat LABEL_SIZE    = 15;
static const CGFloat SWAT_SIZE     = 12;
static const CGFloat IDLE_WHITE    = 0.28;
static const CGFloat HELD_WHITE    = 0.6;
static const CGFloat IDLE_ALPHA    = 0.22;
static const CGFloat HELD_ALPHA    = 0.5;

@implementation AltoKeyboardView {
  std::shared_ptr<AltoKeyListener> _listener;
  std::unique_ptr<AltoKeyTouches>  _touches;
  NSMutableArray<UILabel*>*        _keyCaps;
  UIColor*                         _idleColor;
  UIColor*                         _heldColor;
  UIColor*                         _warningColor;
  UILabel*                         _abort;
}

- (instancetype)initWithListener:(std::shared_ptr<AltoKeyListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _listener                 = listener;
    _touches                  = std::make_unique<AltoKeyTouches>(_listener.get());
    _keyCaps                  = [NSMutableArray array];
    _idleColor                = [UIColor colorWithWhite:IDLE_WHITE alpha:1];
    _heldColor                = [UIColor colorWithWhite:HELD_WHITE alpha:1];
    _warningColor             = [UIColor colorWithRed:1 green:0.4 blue:0.4 alpha:1];
    self.multipleTouchEnabled = YES;
    for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
      [_keyCaps addObject:[self addKeyCapLabelled:keyCap.label]];
    }
    [self markSwat];
    _abort = [self addAbort];
  }
  return self;
}

- (UILabel*)addKeyCapLabelled:(const std::string&)label {
  UILabel* keyCap = [[UILabel alloc] initWithFrame:CGRectZero];
  keyCap.text                      = [NSString stringWithUTF8String:label.c_str()];
  keyCap.textColor                 = UIColor.whiteColor;
  keyCap.textAlignment             = NSTextAlignmentCenter;
  keyCap.numberOfLines             = 2;
  keyCap.font                      = [UIFont systemFontOfSize:LABEL_SIZE];
  keyCap.adjustsFontSizeToFitWidth = YES;
  keyCap.backgroundColor           = _idleColor;
  keyCap.layer.cornerRadius        = CORNER_RADIUS;
  keyCap.layer.masksToBounds       = YES;
  [self addSubview:keyCap];
  return keyCap;
}

- (UILabel*)addAbort {
  UILabel* abort = [[UILabel alloc] initWithFrame:CGRectZero];
  abort.attributedText            = [KeyCapCaption captionWithTitle:@"Abort" detail:@"left ⇧ + SWAT" color:_warningColor detailColor:[self abortDetailColor]];
  abort.textAlignment             = NSTextAlignmentCenter;
  abort.numberOfLines             = 2;
  abort.adjustsFontSizeToFitWidth = YES;
  abort.backgroundColor           = [_warningColor colorWithAlphaComponent:IDLE_ALPHA];
  abort.layer.cornerRadius        = CORNER_RADIUS;
  abort.layer.masksToBounds       = YES;
  [self addSubview:abort];
  return abort;
}

- (UIColor*)abortDetailColor {
  return [UIColor colorWithRed:1 green:0.55 blue:0.55 alpha:1];
}

- (void)markSwat {
  [self forEachKeyCap:^(const AltoKeyCap& keyCap, UILabel* label) {
    if (keyCap.key == AltoKey::BLANK_BOTTOM) {
      label.textColor = self->_warningColor;
      label.font      = [UIFont boldSystemFontOfSize:SWAT_SIZE];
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
  [self forEachKeyCap:^(const AltoKeyCap& keyCap, UILabel* label) {
    label.backgroundColor = self->_touches->isHeld(keyCap.key) ? self->_heldColor : self->_idleColor;
  }];
  _abort.backgroundColor = [_warningColor colorWithAlphaComponent:_touches->isAbortHeld() ? HELD_ALPHA : IDLE_ALPHA];
}

- (uintptr_t)keyOf:(id)touch {
  return (uintptr_t) (__bridge void*) touch;
}

@end
