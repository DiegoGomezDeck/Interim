#import "AltoDrawingView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

static const CGFloat BLUR_OF_A_DEVIATION = 2;
static const CGFloat UNDER_THE_EDGE      = 1;

@implementation AltoDrawingView {
  std::vector<DrawnBox> _boxes;
}

+ (void)drawBoxes:(const std::vector<DrawnBox>&)boxes {
  for (const DrawnBox& box : boxes) {
    if (box.isAShadow()) {
      [self drawShadow:box];
    }
    else {
      [self drawBox:box];
    }
  }
}

+ (void)drawShadow:(const DrawnBox&)box {
  const BoxShadow& shadow  = box.shadow();
  CGContextRef     context = UIGraphicsGetCurrentContext();
  CGContextSaveGState(context);
  CGContextSetShadowWithColor(context, CGSizeMake(shadow.x(), shadow.y()), BLUR_OF_A_DEVIATION * shadow.blur(), [UIColor.blackColor colorWithAlphaComponent:BoxShadow::OPACITY].CGColor);
  [[RoomPalette colorOf:box.color()] setFill];
  [[UIBezierPath bezierPathWithRoundedRect:CGRectInset(PageGeometry::cgRectOf(box.rect()), UNDER_THE_EDGE, UNDER_THE_EDGE) cornerRadius:MAX(0, box.corner() - UNDER_THE_EDGE)] fill];
  CGContextRestoreGState(context);
}

+ (void)drawBox:(const DrawnBox&)box {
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
  [AltoDrawingView drawBoxes:_boxes];
}

@end
