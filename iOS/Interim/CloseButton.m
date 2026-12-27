#import "CloseButton.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static NSString* const DISC      = @"xmark.circle.fill";
static NSString* const CLOSE     = @"Close";
static const CGFloat   DISC_SIZE = 26;

@implementation CloseButton

+ (UIButton*)onDark {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeClose];
  button.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
  [PressedLook followRound:button];
  return button;
}

+ (UIButton*)onBeige {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeCustom];
  button.accessibilityLabel = CLOSE;
  [button setImage:[self blackDisc] forState:UIControlStateNormal];
  [PressedLook followRound:button];
  return button;
}

+ (UIImage*)blackDisc {
  UIImageSymbolConfiguration* size    = [UIImageSymbolConfiguration configurationWithPointSize:DISC_SIZE];
  UIImageSymbolConfiguration* colours = [UIImageSymbolConfiguration configurationWithPaletteColors:@[ UIColor.whiteColor, RoomPalette.background ]];
  return [UIImage systemImageNamed:DISC withConfiguration:[size configurationByApplyingConfiguration:colours]];
}

@end
