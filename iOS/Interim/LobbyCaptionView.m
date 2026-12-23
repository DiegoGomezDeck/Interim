#import "LobbyCaptionView.h"

#import "LobbyPalette.h"

static const CGFloat RADIUS       = 6;
static const CGFloat SIDE_PADDING = 8;
static const CGFloat PADDING      = 2;

@implementation LobbyCaptionView

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _label                                           = [[UILabel alloc] init];
    _label.numberOfLines                             = 0;
    _label.translatesAutoresizingMaskIntoConstraints = NO;
    self.backgroundColor    = LobbyPalette.background;
    self.layer.cornerRadius = RADIUS;
    [self addSubview:_label];
    [NSLayoutConstraint activateConstraints:@[
      [_label.leadingAnchor constraintEqualToAnchor:self.leadingAnchor constant:SIDE_PADDING],
      [_label.trailingAnchor constraintEqualToAnchor:self.trailingAnchor constant:-SIDE_PADDING],
      [_label.topAnchor constraintEqualToAnchor:self.topAnchor constant:PADDING],
      [_label.bottomAnchor constraintEqualToAnchor:self.bottomAnchor constant:-PADDING]
    ]];
  }
  return self;
}

@end
