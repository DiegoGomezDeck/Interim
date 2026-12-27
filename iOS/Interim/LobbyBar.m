#import "LobbyBar.h"

#import "LobbyPalette.h"

@implementation LobbyBar

+ (void)dress:(UINavigationItem*)item {
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  bar.backgroundColor       = LobbyPalette.surface;
  bar.titleTextAttributes   = @{ NSForegroundColorAttributeName : LobbyPalette.text };
  item.standardAppearance   = bar;
  item.compactAppearance    = bar;
  item.scrollEdgeAppearance = bar;
}

@end
