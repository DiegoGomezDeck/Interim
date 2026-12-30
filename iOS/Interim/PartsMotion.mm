#import "PartsMotion.h"

#import "PanelPartView.h"

static const NSTimeInterval FOLD_SECONDS = 0.25;

@implementation PartsMotion

+ (void)move:(NSArray<PanelPartView*>*)parts by:(void (^)(void))change {
  if (![self canBeSeenOn:parts]) {
    change();
    return;
  }
  for (PanelPartView* part in parts) {
    [part beginMoving];
  }
  [UIView animateWithDuration:FOLD_SECONDS delay:0 options:UIViewAnimationOptionAllowUserInteraction | UIViewAnimationOptionBeginFromCurrentState animations:change completion:^(BOOL finished) {
    for (PanelPartView* part in parts) {
      [part endMoving];
    }
  }];
}

+ (BOOL)canBeSeenOn:(NSArray<PanelPartView*>*)parts {
  return parts.firstObject.window != nil && !UIAccessibilityIsReduceMotionEnabled();
}

@end
