#import "ProposalMark.h"

#import "RoomPalette.h"

static const CGFloat TINT      = 0.2;
static const CGFloat BAR_WIDTH = 4;
static const CGFloat SIZE      = 12;
static const CGFloat SIDE      = 7;
static const CGFloat RADIUS    = 5;

@implementation ProposalMark {
  UIView* _bar;
}

- (instancetype)initWithProposal:(NSString*)proposal {
  self = [super init];
  if (self) {
    _ground                        = [[UIView alloc] initWithFrame:CGRectZero];
    _ground.backgroundColor        = [RoomPalette.accent colorWithAlphaComponent:TINT];
    _ground.userInteractionEnabled = NO;
    _bar                           = [[UIView alloc] initWithFrame:CGRectZero];
    _bar.backgroundColor           = RoomPalette.accent;
    _label                         = [[UILabel alloc] initWithFrame:CGRectZero];
    _label.text                    = proposal;
    _label.font                    = [UIFont systemFontOfSize:SIZE weight:UIFontWeightSemibold];
    _label.textColor               = RoomPalette.background;
    _label.textAlignment           = NSTextAlignmentCenter;
    _label.backgroundColor         = RoomPalette.accent;
    _label.layer.cornerRadius      = RADIUS;
    _label.layer.masksToBounds     = YES;
    [_ground addSubview:_bar];
  }
  return self;
}

- (void)placeIn:(CGRect)line ground:(CGRect)ground {
  const CGFloat width = MIN([_label sizeThatFits:line.size].width + 2 * SIDE, line.size.width);
  _ground.frame = ground;
  _bar.frame    = CGRectMake(0, 0, BAR_WIDTH, ground.size.height);
  _label.frame  = CGRectMake(line.origin.x, line.origin.y, width, line.size.height);
}

@end
