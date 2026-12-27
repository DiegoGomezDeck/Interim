#import "AltoSpeedView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "panels/SpeedBars.hpp"
#include "panels/SpeedBarsLayout.hpp"
#include "session/Speed.hpp"
#include "session/SpeedText.hpp"

static const CGFloat FIGURE_SIZE     = 12;
static const CGFloat RADIUS          = 6;
static const CGFloat DOTS_WIDTH      = 1;
static const CGFloat DOTS_PATTERN[]  = { 1, 2 };
static const size_t  DOTS_IN_PATTERN = 2;

@implementation AltoSpeedView {
  SpeedBars _bars;
  CGRect    _barsFrame;
}

- (instancetype)init {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _figureLabel               = [[UILabel alloc] initWithFrame:CGRectZero];
    _figureLabel.font          = [UIFont monospacedDigitSystemFontOfSize:FIGURE_SIZE weight:UIFontWeightRegular];
    _figureLabel.textAlignment = NSTextAlignmentRight;
    self.backgroundColor       = RoomPalette.background;
    self.layer.cornerRadius    = RADIUS;
    self.clipsToBounds         = YES;
    self.contentMode           = UIViewContentModeRedraw;
    [self addSubview:_figureLabel];
  }
  return self;
}

- (void)placeBarsIn:(CGRect)bars figureIn:(CGRect)figure {
  _barsFrame         = bars;
  _figureLabel.frame = figure;
  [self setNeedsDisplay];
}

- (void)showSpeed:(const Speed&)speed {
  _bars.add(speed);
  _figureLabel.text      = [NSString stringWithUTF8String:SpeedText::ratio(speed).c_str()];
  _figureLabel.textColor = [AltoSpeedView colorBelowRealTime:speed.isBelowRealTime()];
  [self setNeedsDisplay];
}

- (void)clear {
  _bars.clear();
  _figureLabel.text = nil;
  [self setNeedsDisplay];
}

+ (UIColor*)colorBelowRealTime:(BOOL)belowRealTime {
  return belowRealTime ? RoomPalette.danger : RoomPalette.accent;
}

- (void)drawRect:(CGRect)rect {
  [super drawRect:rect];
  if (CGRectIsEmpty(_barsFrame) || _bars.size() == 0) {
    return;
  }
  const SpeedBarsLayout layout(PageGeometry::sizeOf(_barsFrame.size), _bars);
  for (int bar = layout.firstBar(); bar < _bars.size(); bar++) {
    [[AltoSpeedView colorBelowRealTime:_bars.isBelowRealTime(bar)] setFill];
    UIRectFill(CGRectOffset(PageGeometry::cgRectOf(layout.barFrame(bar)), _barsFrame.origin.x, _barsFrame.origin.y));
  }
  [self drawDotsAt:_barsFrame.origin.y + layout.averageY()];
}

- (void)drawDotsAt:(CGFloat)y {
  UIBezierPath* dots = [UIBezierPath bezierPath];
  dots.lineWidth = DOTS_WIDTH;
  [dots setLineDash:DOTS_PATTERN count:DOTS_IN_PATTERN phase:0];
  [dots moveToPoint:CGPointMake(CGRectGetMinX(_barsFrame), y)];
  [dots addLineToPoint:CGPointMake(CGRectGetMaxX(_barsFrame), y)];
  [UIColor.whiteColor setStroke];
  [dots stroke];
}

@end
