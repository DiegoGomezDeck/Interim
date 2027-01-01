#import "VeiledRoomView.h"

#import "RoomPalette.h"

static const CGFloat VEIL_ALPHA = 0.38;
static const CGFloat SIZE       = 15;
static const CGFloat SIDE       = 14;
static const CGFloat HEIGHT     = 36;
static const CGFloat TOP        = 16;

@implementation VeiledRoomView

- (instancetype)initWithNotice:(NSString*)notice {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _noticeLabel                     = [[UILabel alloc] initWithFrame:CGRectZero];
    _noticeLabel.text                = notice;
    _noticeLabel.font                = [UIFont systemFontOfSize:SIZE weight:UIFontWeightSemibold];
    _noticeLabel.textColor           = UIColor.whiteColor;
    _noticeLabel.textAlignment       = NSTextAlignmentCenter;
    _noticeLabel.backgroundColor     = RoomPalette.veil;
    _noticeLabel.layer.cornerRadius  = HEIGHT / 2;
    _noticeLabel.layer.masksToBounds = YES;
    self.backgroundColor             = [UIColor colorWithWhite:0 alpha:VEIL_ALPHA];
    [self addSubview:_noticeLabel];
  }
  return self;
}

- (void)placeIn:(CGRect)page free:(CGRect)free {
  const CGFloat width = ceil([_noticeLabel sizeThatFits:CGSizeZero].width) + 2 * SIDE;
  self.frame          = page;
  _noticeLabel.frame  = CGRectMake(round(CGRectGetMidX(free) - width / 2), CGRectGetMinY(free) + TOP, width, HEIGHT);
  _noticeLabel.hidden = width > free.size.width;
}

@end
