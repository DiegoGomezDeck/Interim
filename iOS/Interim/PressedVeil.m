#import "PressedVeil.h"

#import "RoomPalette.h"

static const CGFloat VEIL_ALPHA = 0.55;

@implementation PressedVeil

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.userInteractionEnabled = NO;
    self.isAccessibilityElement = NO;
    self.autoresizingMask       = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
  }
  return self;
}

+ (UIColor*)onAnyGround {
  return [RoomPalette.accent colorWithAlphaComponent:VEIL_ALPHA];
}

+ (UIColor*)onLightBlue {
  return [UIColor.whiteColor colorWithAlphaComponent:VEIL_ALPHA];
}

- (void)cover:(UIView*)view {
  self.frame              = view.bounds;
  self.layer.cornerRadius = [self radiusOf:view];
  self.backgroundColor    = [[PressedVeil groundOf:view] isEqual:RoomPalette.accent] ? PressedVeil.onLightBlue : PressedVeil.onAnyGround;
  [view addSubview:self];
}

+ (UIButtonConfiguration*)configurationOf:(UIView*)view {
  return [view isKindOfClass:UIButton.class] ? ((UIButton*) view).configuration : nil;
}

+ (UIColor*)groundOf:(UIView*)view {
  return [self configurationOf:view].background.backgroundColor ?: view.backgroundColor ?: view.superview.backgroundColor;
}

- (CGFloat)radiusOf:(UIView*)view {
  UIButtonConfiguration* const configuration = [PressedVeil configurationOf:view];
  const CGFloat                roundest      = MIN(view.bounds.size.width, view.bounds.size.height) / 2;
  if (configuration.cornerStyle == UIButtonConfigurationCornerStyleCapsule || _isRound) {
    return roundest;
  }
  return MIN(roundest, configuration == nil ? view.layer.cornerRadius : configuration.background.cornerRadius);
}

@end
