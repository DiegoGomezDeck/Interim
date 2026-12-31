#import "CableSignalView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "room/CableLight.hpp"

@implementation CableSignalView {
  CAShapeLayer* _line;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _line                       = [CAShapeLayer layer];
    _line.opacity               = 0;
    self.backgroundColor        = UIColor.clearColor;
    self.opaque                 = NO;
    self.userInteractionEnabled = NO;
    [self.layer addSublayer:_line];
  }
  return self;
}

- (BOOL)lit {
  return _line.opacity > 0;
}

- (UIColor*)color {
  return [UIColor colorWithCGColor:_line.fillColor];
}

- (void)placeLine:(const std::vector<PageRect>&)line {
  UIBezierPath* path = [UIBezierPath bezierPath];
  for (const PageRect& part : line) {
    [path appendPath:[UIBezierPath bezierPathWithRect:PageGeometry::cgRectOf(part)]];
  }
  _line.path = path.CGPath;
}

- (void)showLight:(const CableLight&)light {
  if (light.isOn()) {
    _line.fillColor = [RoomPalette colorOf:light.color()].CGColor;
  }
  _line.opacity = light.isOn() ? 1 : 0;
}

@end
