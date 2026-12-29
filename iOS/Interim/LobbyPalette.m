#import "LobbyPalette.h"

static const CGFloat PANEL_ALPHA = 0.70;

@implementation LobbyPalette

+ (UIColor*)panel {
  return [self.background colorWithAlphaComponent:PANEL_ALPHA];
}

@end
