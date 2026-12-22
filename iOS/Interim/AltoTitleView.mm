#import "AltoTitleView.h"

static const CGFloat   PADDING    = 6;
static const CGFloat   ICON_WIDTH = 24;
static const CGFloat   TEXT_SIZE  = 12;
static const CGFloat   ICON_SIZE  = 9;
static NSString* const ALONE_ICON = @"arrow.up.left.and.arrow.down.right";
static NSString* const ROOM_ICON  = @"arrow.down.right.and.arrow.up.left";

@implementation AltoTitleView

- (instancetype)initWithLabel:(NSString*)label {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _nameButton                          = [UIButton buttonWithType:UIButtonTypeCustom];
    _aloneButton                         = [UIButton buttonWithType:UIButtonTypeCustom];
    _nameButton.titleLabel.font          = [UIFont systemFontOfSize:TEXT_SIZE weight:UIFontWeightSemibold];
    _nameButton.titleLabel.lineBreakMode = NSLineBreakByTruncatingTail;
    _nameButton.accessibilityLabel       = label;
    _aloneButton.tintColor               = UIColor.whiteColor;
    [_nameButton setTitle:[@"▾ " stringByAppendingString:label] forState:UIControlStateNormal];
    [_nameButton setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    [self addSubview:_nameButton];
    [self addSubview:_aloneButton];
    [self showFocused:NO];
    [self showAlone:NO];
  }
  return self;
}

- (CGFloat)lengthOfTheTitle {
  return ceil([_nameButton sizeThatFits:CGSizeZero].width) + 2 * PADDING + ICON_WIDTH;
}

- (void)placeIn:(CGRect)title turned:(BOOL)turned {
  const CGFloat thickness = turned ? title.size.width : title.size.height;
  const CGFloat length    = MIN([self lengthOfTheTitle], turned ? title.size.height : title.size.width);
  const CGFloat across    = (turned ? thickness : length) / 2;
  const CGFloat down      = (turned ? length : thickness) / 2;
  self.transform = turned ? CGAffineTransformMakeRotation(-M_PI_2) : CGAffineTransformIdentity;
  self.bounds    = CGRectMake(0, 0, length, thickness);
  self.center    = CGPointMake(title.origin.x + across, title.origin.y + down);
}

- (void)showFocused:(BOOL)focused {
  self.backgroundColor = focused ? [UIColor colorWithRed:0.14 green:0.32 blue:0.66 alpha:1] : [UIColor colorWithRed:0.23 green:0.25 blue:0.29 alpha:1];
}

- (void)showAlone:(BOOL)alone {
  UIImageSymbolConfiguration* size = [UIImageSymbolConfiguration configurationWithPointSize:ICON_SIZE weight:UIImageSymbolWeightBold];
  [_aloneButton setImage:[UIImage systemImageNamed:alone ? ROOM_ICON : ALONE_ICON withConfiguration:size] forState:UIControlStateNormal];
  _aloneButton.accessibilityLabel = alone ? @"Show the room again" : @"Show only this Alto";
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat length    = self.bounds.size.width;
  const CGFloat thickness = self.bounds.size.height;
  _nameButton.frame  = CGRectMake(PADDING, 0, MAX(0, length - 2 * PADDING - ICON_WIDTH), thickness);
  _aloneButton.frame = CGRectMake(length - ICON_WIDTH, 0, ICON_WIDTH, thickness);
}

@end
