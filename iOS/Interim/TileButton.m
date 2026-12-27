#import "TileButton.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static const CGFloat RADIUS       = 10;
static const CGFloat BORDER       = 1;
static const CGFloat SYMBOL_SIZE  = 18;
static const CGFloat TITLE_SIZE   = 12;
static const CGFloat TITLE_GAP    = 2;
static const CGFloat SIDE_PADDING = 2;

@implementation TileButton

+ (instancetype)tileTitled:(NSString*)title image:(UIImage*)image {
  TileButton* tile = [self buttonWithConfiguration:[self configurationWith:image] primaryAction:nil];
  tile.tileTitle = title;
  [PressedLook follow:tile];
  return tile;
}

+ (instancetype)tileTitled:(NSString*)title symbol:(NSString*)symbol {
  return [self tileTitled:title image:[UIImage systemImageNamed:symbol]];
}

+ (UIButtonConfiguration*)configurationWith:(UIImage*)image {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.image                                = image;
  configuration.imagePlacement                       = NSDirectionalRectEdgeTop;
  configuration.imagePadding                         = TITLE_GAP;
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:SYMBOL_SIZE];
  configuration.imageColorTransformer                = ^UIColor*(UIColor* color) {
    return RoomPalette.accent;
  };
  configuration.baseForegroundColor        = UIColor.whiteColor;
  configuration.titleLineBreakMode         = NSLineBreakByTruncatingTail;
  configuration.contentInsets              = NSDirectionalEdgeInsetsMake(0, SIDE_PADDING, 0, SIDE_PADDING);
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.background.cornerRadius    = RADIUS;
  configuration.background.backgroundColor = RoomPalette.button;
  configuration.background.strokeColor     = RoomPalette.buttonBorder;
  configuration.background.strokeWidth     = BORDER;
  return configuration;
}

- (void)showTitle:(NSString*)title symbol:(NSString*)symbol {
  UIButtonConfiguration* configuration = self.configuration;
  configuration.image = [UIImage systemImageNamed:symbol];
  self.configuration  = configuration;
  self.tileTitle      = title;
}

- (void)setTileTitle:(NSString*)title {
  UIButtonConfiguration* configuration = self.configuration;
  NSDictionary*          attributes    = @{ NSFontAttributeName : [UIFont systemFontOfSize:TITLE_SIZE weight:UIFontWeightMedium], NSForegroundColorAttributeName : UIColor.whiteColor };
  _tileTitle                    = [title copy];
  configuration.attributedTitle = [[NSAttributedString alloc] initWithString:title attributes:attributes];
  self.configuration            = configuration;
  self.accessibilityLabel       = title;
}

@end
