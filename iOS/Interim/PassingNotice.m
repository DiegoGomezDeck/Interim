#import "PassingNotice.h"

static const CGFloat DARKNESS  = 0.8;
static const CGFloat RADIUS    = 12;
static const CGFloat WORD_SIZE = 15;
static const CGFloat SIDE      = 18;
static const CGFloat TOP       = 12;
static const CGFloat MARGIN    = 24;

@implementation PassingNotice

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.hidden                 = YES;
    self.userInteractionEnabled = NO;
    self.numberOfLines          = 0;
    self.font                   = [UIFont systemFontOfSize:WORD_SIZE];
    self.textColor              = UIColor.whiteColor;
    self.textAlignment          = NSTextAlignmentCenter;
    self.backgroundColor        = [UIColor.blackColor colorWithAlphaComponent:DARKNESS];
    self.layer.cornerRadius     = RADIUS;
    self.layer.masksToBounds    = YES;
  }
  return self;
}

- (void)say:(NSString*)words forSeconds:(NSTimeInterval)seconds {
  [self stop];
  self.text   = words;
  self.hidden = NO;
  UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification, words);
  [self performSelector:@selector(stop) withObject:nil afterDelay:seconds];
}

- (void)stop {
  [NSObject cancelPreviousPerformRequestsWithTarget:self selector:@selector(stop) object:nil];
  self.hidden = YES;
}

- (void)placeAtTheFootOf:(CGRect)page {
  const CGFloat widest = page.size.width - 2 * (MARGIN + SIDE);
  const CGSize  words  = [self sizeThatFits:CGSizeMake(widest, CGFLOAT_MAX)];
  const CGFloat width  = MIN(words.width, widest) + 2 * SIDE;
  const CGFloat height = words.height + 2 * TOP;
  self.frame = CGRectMake(CGRectGetMidX(page) - width / 2, CGRectGetMaxY(page) - MARGIN - height, width, height);
}

@end
