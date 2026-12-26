#import "CloseButton.h"

@implementation CloseButton

+ (UIButton*)onDark {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeClose];
  button.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
  return button;
}

@end
