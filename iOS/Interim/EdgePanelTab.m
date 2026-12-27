#import "EdgePanelTab.h"

#import "RoomPalette.h"

static const CGFloat RADIUS        = 10;
static const CGFloat HANDLE_RADIUS = 2.5;
static const CGFloat HANDLE_WIDTH  = 5;
static const CGFloat HANDLE_HEIGHT = 44;

@implementation EdgePanelTab

+ (UIButton*)tab {
  UIButton* tab    = [UIButton buttonWithType:UIButtonTypeCustom];
  UIView*   handle = [[UIView alloc] initWithFrame:CGRectMake(-HANDLE_WIDTH / 2, -HANDLE_HEIGHT / 2, HANDLE_WIDTH, HANDLE_HEIGHT)];
  handle.backgroundColor        = RoomPalette.secondaryText;
  handle.layer.cornerRadius     = HANDLE_RADIUS;
  handle.userInteractionEnabled = NO;
  handle.autoresizingMask       = UIViewAutoresizingFlexibleLeftMargin | UIViewAutoresizingFlexibleRightMargin | UIViewAutoresizingFlexibleTopMargin | UIViewAutoresizingFlexibleBottomMargin;
  tab.backgroundColor           = RoomPalette.veil;
  tab.layer.cornerRadius        = RADIUS;
  tab.layer.maskedCorners       = kCALayerMinXMinYCorner | kCALayerMinXMaxYCorner;
  tab.accessibilityLabel        = @"Open the panel";
  [tab addSubview:handle];
  return tab;
}

@end
