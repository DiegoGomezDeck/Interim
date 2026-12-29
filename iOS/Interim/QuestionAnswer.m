#import "QuestionAnswer.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static const CGFloat TEXT_SIZE = 15;
static const CGFloat RADIUS    = 10;
static const CGFloat BORDER    = 1;
static const CGFloat SIDE      = 4;

@implementation QuestionAnswer

- (instancetype)initWithTitle:(NSString*)title first:(BOOL)first andThen:(void (^)(void))chosen {
  self = [super init];
  if (self) {
    _title  = title;
    _chosen = [chosen copy];
    _button = [UIButton buttonWithConfiguration:[QuestionAnswer lookOf:title] primaryAction:nil];
    [PressedLook follow:_button];
    _button.configurationUpdateHandler = ^(UIButton* button) {
      button.configuration = first ? [QuestionAnswer firstLookOf:title enabled:button.enabled] : [QuestionAnswer lookOf:title];
    };
    [_button setNeedsUpdateConfiguration];
    [_button updateConfiguration];
  }
  return self;
}

+ (UIButtonConfiguration*)lookOf:(NSString*)title {
  return [self lookOf:title words:UIColor.whiteColor ground:UIColor.clearColor border:RoomPalette.muted];
}

+ (UIButtonConfiguration*)firstLookOf:(NSString*)title enabled:(BOOL)enabled {
  if (enabled) {
    return [self lookOf:title words:RoomPalette.background ground:RoomPalette.accent border:RoomPalette.accent];
  }
  return [self lookOf:title words:RoomPalette.faint ground:RoomPalette.highSurface border:RoomPalette.border];
}

+ (UIButtonConfiguration*)lookOf:(NSString*)title words:(UIColor*)words ground:(UIColor*)ground border:(UIColor*)border {
  UIButtonConfiguration* look = [UIButtonConfiguration plainButtonConfiguration];
  look.attributedTitle            = [[NSAttributedString alloc] initWithString:title attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:TEXT_SIZE weight:UIFontWeightSemibold], NSForegroundColorAttributeName : words }];
  look.titleAlignment             = UIButtonConfigurationTitleAlignmentCenter;
  look.contentInsets              = NSDirectionalEdgeInsetsMake(SIDE, SIDE, SIDE, SIDE);
  look.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  look.background.cornerRadius    = RADIUS;
  look.background.backgroundColor = ground;
  look.background.strokeColor     = border;
  look.background.strokeWidth     = BORDER;
  return look;
}

@end
