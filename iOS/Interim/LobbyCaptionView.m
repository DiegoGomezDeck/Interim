#import "LobbyCaptionView.h"

#import "LobbyPalette.h"

static const CGFloat      PILL_RADIUS   = 6;
static const UIEdgeInsets PILL_PADDING  = {2, 8, 2, 8};
static const CGFloat      STRIP_PADDING = 10;

@implementation LobbyCaptionView

+ (LobbyCaptionView*)pill {
  LobbyCaptionView* pill  = [[LobbyCaptionView alloc] initWithPadding:PILL_PADDING];
  pill.layer.cornerRadius = PILL_RADIUS;
  return pill;
}

+ (LobbyCaptionView*)stripOfWidth:(CGFloat)width left:(CGFloat)left right:(CGFloat)right {
  LobbyCaptionView* strip = [[LobbyCaptionView alloc] initWithPadding:UIEdgeInsetsMake(STRIP_PADDING, left, STRIP_PADDING, right)];
  [strip.widthAnchor constraintEqualToConstant:width].active = YES;
  return strip;
}

- (instancetype)initWithPadding:(UIEdgeInsets)padding {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _label                                           = [[UILabel alloc] init];
    _label.numberOfLines                             = 0;
    _label.translatesAutoresizingMaskIntoConstraints = NO;
    self.backgroundColor                             = LobbyPalette.background;
    [self addSubview:_label];
    [NSLayoutConstraint activateConstraints:@[
      [_label.leadingAnchor constraintEqualToAnchor:self.leadingAnchor constant:padding.left],
      [_label.trailingAnchor constraintEqualToAnchor:self.trailingAnchor constant:-padding.right],
      [_label.topAnchor constraintEqualToAnchor:self.topAnchor constant:padding.top],
      [_label.bottomAnchor constraintEqualToAnchor:self.bottomAnchor constant:-padding.bottom]
    ]];
  }
  return self;
}

@end
