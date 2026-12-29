#import "PanelButtonView.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static NSString* const SYMBOL      = @"sidebar.right";
static NSString* const OPEN        = @"Open the panel";
static const CGFloat   SYMBOL_SIZE = 18;
static const CGFloat   BORDER      = 1;

@implementation PanelButtonView

+ (UIButton*)button {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.image                                = [UIImage systemImageNamed:SYMBOL];
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:SYMBOL_SIZE];
  configuration.baseForegroundColor                  = UIColor.whiteColor;
  configuration.contentInsets                        = NSDirectionalEdgeInsetsZero;
  configuration.cornerStyle                          = UIButtonConfigurationCornerStyleCapsule;
  configuration.background.backgroundColor           = RoomPalette.veil;
  configuration.background.strokeColor               = RoomPalette.buttonBorder;
  configuration.background.strokeWidth               = BORDER;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  button.accessibilityLabel = OPEN;
  [PressedLook followRound:button];
  return button;
}

@end
