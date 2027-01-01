#import "ThisAltoView.h"

#import "DrivesView.h"
#import "InfoView.h"

@implementation ThisAltoView

- (instancetype)initWithInfo:(InfoView*)infoView drives:(DrivesView*)drivesView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _infoView   = infoView;
    _drivesView = drivesView;
    [self addSubview:infoView];
    [self addSubview:drivesView];
  }
  return self;
}

- (void)setInfoView:(InfoView*)infoView {
  [_infoView removeFromSuperview];
  _infoView = infoView;
  [self addSubview:infoView];
  [self setNeedsLayout];
}

- (CGFloat)heightOf:(UIView*)piece in:(CGFloat)width {
  return [piece sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, [self heightOf:_infoView in:size.width] + [self heightOf:_drivesView in:size.width]);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat width = self.bounds.size.width;
  const CGFloat info  = [self heightOf:_infoView in:width];
  _infoView.frame   = CGRectMake(0, 0, width, info);
  _drivesView.frame = CGRectMake(0, info, width, [self heightOf:_drivesView in:width]);
}

@end
