#import "AltoTitleView.h"

#import "AltoSpeedView.h"
#import "PageGeometry.hpp"

#include "panels/AltoTitleLayout.hpp"

static const CGFloat   NAME_SIZE  = 13;
static const CGFloat   ICON_SIZE  = 9;
static NSString* const ALONE_ICON = @"arrow.up.left.and.arrow.down.right";
static NSString* const ROOM_ICON  = @"arrow.down.right.and.arrow.up.left";

@implementation AltoTitleView

- (instancetype)initWithLabel:(NSString*)label {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _nameButton                            = [UIButton buttonWithType:UIButtonTypeCustom];
    _speedView                             = [[AltoSpeedView alloc] init];
    _aloneButton                           = [UIButton buttonWithType:UIButtonTypeCustom];
    _nameButton.titleLabel.font            = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightBold];
    _nameButton.titleLabel.lineBreakMode   = NSLineBreakByTruncatingTail;
    _nameButton.accessibilityLabel         = label;
    _nameButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    _aloneButton.tintColor                 = UIColor.whiteColor;
    [_nameButton setTitle:[@"▾ " stringByAppendingString:label] forState:UIControlStateNormal];
    [_nameButton setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    [self addSubview:_nameButton];
    [self addSubview:_speedView];
    [self addSubview:_aloneButton];
    [self showFocused:NO];
    [self showAlone:NO];
  }
  return self;
}

- (CGFloat)lengthOfTheName {
  return ceil([_nameButton sizeThatFits:CGSizeZero].width);
}

- (void)placeIn:(CGRect)title turned:(BOOL)turned {
  const CGFloat thickness = turned ? title.size.width : title.size.height;
  const CGFloat length    = turned ? title.size.height : title.size.width;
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

- (void)showSpeed:(const Speed&)speed {
  [_speedView showSpeed:speed];
}

- (void)clearSpeed {
  [_speedView clear];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AltoTitleLayout layout(PageGeometry::sizeOf(self.bounds.size), [self lengthOfTheName]);
  _nameButton.frame  = PageGeometry::cgRectOf(layout.nameFrame());
  _speedView.frame   = PageGeometry::cgRectOf(layout.speedFrame());
  _aloneButton.frame = PageGeometry::cgRectOf(layout.aloneFrame());
  [_speedView placeBarsIn:PageGeometry::cgRectOf(layout.barsFrame()) figureIn:PageGeometry::cgRectOf(layout.figureFrame())];
}

@end
