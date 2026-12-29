#import "PanelButtonView.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static NSString* const SYMBOL      = @"sidebar.right";
static NSString* const OPEN        = @"Open the panel";
static NSString* const CLOSE       = @"Close the panel";
static const CGFloat   SYMBOL_SIZE = 18;
static const CGFloat   BORDER      = 1;

@implementation PanelButtonView

+ (UIButton*)button {
  return [self buttonNamed:OPEN color:UIColor.whiteColor ground:RoomPalette.veil edge:RoomPalette.buttonBorder];
}

+ (UIButton*)litButton {
  return [self buttonNamed:CLOSE color:RoomPalette.background ground:RoomPalette.accent edge:RoomPalette.accent];
}

+ (UIButton*)buttonNamed:(NSString*)name color:(UIColor*)color ground:(UIColor*)ground edge:(UIColor*)edge {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.image                                = [UIImage systemImageNamed:SYMBOL];
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:SYMBOL_SIZE];
  configuration.baseForegroundColor                  = color;
  configuration.contentInsets                        = NSDirectionalEdgeInsetsZero;
  configuration.cornerStyle                          = UIButtonConfigurationCornerStyleCapsule;
  configuration.background.backgroundColor           = ground;
  configuration.background.strokeColor               = edge;
  configuration.background.strokeWidth               = BORDER;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  button.accessibilityLabel = name;
  [PressedLook followRound:button];
  return button;
}

@end
