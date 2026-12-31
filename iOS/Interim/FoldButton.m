#import "FoldButton.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static const CGFloat CHEVRON_SIZE = 11;
static const CGFloat CHEVRON_GAP  = 6;

@implementation FoldButton

+ (instancetype)foldButtonTitled:(NSString*)title size:(CGFloat)size {
  FoldButton* button = [self buttonWithConfiguration:[self configurationTitled:title size:size] primaryAction:nil];
  button.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
  button.open                       = NO;
  [PressedLook follow:button];
  return button;
}

+ (UIButtonConfiguration*)configurationTitled:(NSString*)title size:(CGFloat)size {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.attributedTitle                      = [[NSAttributedString alloc] initWithString:title attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:size], NSForegroundColorAttributeName : RoomPalette.secondaryText }];
  configuration.imagePadding                         = CHEVRON_GAP;
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE];
  configuration.baseForegroundColor                  = RoomPalette.secondaryText;
  configuration.contentInsets                        = NSDirectionalEdgeInsetsZero;
  return configuration;
}

- (void)setOpen:(BOOL)open {
  UIButtonConfiguration* configuration = self.configuration;
  _open                   = open;
  configuration.image     = [UIImage systemImageNamed:open ? @"chevron.down" : @"chevron.right"];
  self.configuration      = configuration;
  self.accessibilityValue = open ? @"Unfolded" : @"Folded";
}

@end
