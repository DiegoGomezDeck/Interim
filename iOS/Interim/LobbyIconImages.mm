#import "LobbyIconImages.h"

static const CGFloat POINT_SIZE = 13;

@implementation LobbyIconImages

+ (NSDictionary<NSString*, NSString*>*)symbols {
  return @{
    @"highlights" : @"star",
    @"all" : @"square.grid.2x2",
    @"ready" : @"play.circle",
    @"encyclopedia" : @"book",
    @"smalltalk" : @"balloon",
    @"games" : @"gamecontroller",
    @"demos" : @"sparkles",
    @"office" : @"doc.text",
    @"network" : @"network",
    @"programming" : @"chevron.left.forwardslash.chevron.right",
    @"chips" : @"cpu",
    @"tests" : @"checklist",
    @"system" : @"gearshape",
    @"modern" : @"calendar",
    @"sound" : @"speaker.wave.2",
    @"printer" : @"printer",
  };
}

+ (UIImage*)imageOf:(const LobbyIcon&)icon {
  return [UIImage systemImageNamed:[self symbols][[NSString stringWithUTF8String:icon.name().c_str()]]
                 withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:POINT_SIZE]];
}

@end
