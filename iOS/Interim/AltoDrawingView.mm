#import "AltoDrawingView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

@implementation AltoDrawingView {
  std::vector<DrawnBox> _boxes;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.backgroundColor        = UIColor.clearColor;
    self.opaque                 = NO;
    self.userInteractionEnabled = NO;
    self.contentMode            = UIViewContentModeRedraw;
  }
  return self;
}

- (NSUInteger)boxCount {
  return _boxes.size();
}

- (void)showBoxes:(const std::vector<DrawnBox>&)boxes {
  _boxes = boxes;
  [self setNeedsDisplay];
}

- (void)drawRect:(CGRect)rect {
  for (const DrawnBox& box : _boxes) {
    [self drawBox:box];
  }
}

- (void)drawBox:(const DrawnBox&)box {
  const CGFloat inset = box.edge() / 2;
  UIBezierPath* path  = [UIBezierPath bezierPathWithRoundedRect:CGRectInset(PageGeometry::cgRectOf(box.rect()), inset, inset) cornerRadius:MAX(0, box.corner() - inset)];
  [[RoomPalette colorOf:box.color()] setFill];
  [path fill];
  if (box.edge() > 0) {
    path.lineWidth = box.edge();
    [RoomPalette.schematicInk setStroke];
    [path stroke];
  }
}

@end
