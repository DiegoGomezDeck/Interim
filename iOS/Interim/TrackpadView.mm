#import "TrackpadView.h"

#import "RoomPalette.h"

#include "panels/TrackpadPageLayout.hpp"

static NSString* const TRACKPAD  = @"Trackpad";
static const CGFloat   RADIUS    = 14;
static const CGFloat   BORDER    = 1;
static const CGFloat   WORD_SIZE = 15;

@implementation TrackpadView

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    UILabel* word             = [[UILabel alloc] initWithFrame:self.bounds];
    word.text                 = TRACKPAD;
    word.font                 = [UIFont systemFontOfSize:WORD_SIZE];
    word.textColor            = RoomPalette.secondaryText;
    word.textAlignment        = NSTextAlignmentCenter;
    word.autoresizingMask     = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.backgroundColor      = RoomPalette.veil;
    self.layer.cornerRadius   = RADIUS;
    self.layer.borderWidth    = BORDER;
    self.layer.borderColor    = RoomPalette.buttonBorder.CGColor;
    self.multipleTouchEnabled = YES;
    [self addSubview:word];
  }
  return self;
}

- (CGFloat)altoPointsPerPoint {
  return TrackpadPageLayout::ALTO_POINTS_PER_POINT;
}

@end
