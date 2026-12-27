#import "FloppyIcon.h"

static const CGSize  SIZE          = { 24, 24 };
static const CGFloat LINE_WIDTH    = 1.8;
static const CGFloat LEFT          = 3;
static const CGFloat TOP           = 3;
static const CGFloat RIGHT         = 21;
static const CGFloat BOTTOM        = 21;
static const CGFloat CORNER        = 1.2;
static const CGFloat NOTCH_DEPTH   = 1.5;
static const CGFloat NOTCH_TOP     = 6.5;
static const CGFloat NOTCH_BOTTOM  = 9.5;
static const CGPoint HUB           = { 12, 10.5 };
static const CGFloat HUB_RADIUS    = 2.7;
static const CGFloat WINDOW_TOP    = 16;
static const CGFloat WINDOW_BOTTOM = 18.2;
static const CGFloat WINDOW_WIDTH  = 2.8;

@implementation FloppyIcon

+ (UIImage*)image {
  UIImage* drawn = [[[UIGraphicsImageRenderer alloc] initWithSize:SIZE] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [[self envelope] stroke];
    [[self hub] stroke];
    [[self window] stroke];
  }];
  return [drawn imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
}

+ (UIBezierPath*)envelope {
  UIBezierPath* path = [UIBezierPath bezierPath];
  [path moveToPoint:CGPointMake(LEFT + CORNER, TOP)];
  [self roundTheCornerOf:path at:CGPointMake(RIGHT - CORNER, TOP + CORNER) from:-M_PI_2];
  [path addLineToPoint:CGPointMake(RIGHT, NOTCH_TOP)];
  [path addLineToPoint:CGPointMake(RIGHT - NOTCH_DEPTH, NOTCH_TOP)];
  [path addLineToPoint:CGPointMake(RIGHT - NOTCH_DEPTH, NOTCH_BOTTOM)];
  [path addLineToPoint:CGPointMake(RIGHT, NOTCH_BOTTOM)];
  [self roundTheCornerOf:path at:CGPointMake(RIGHT - CORNER, BOTTOM - CORNER) from:0];
  [self roundTheCornerOf:path at:CGPointMake(LEFT + CORNER, BOTTOM - CORNER) from:M_PI_2];
  [self roundTheCornerOf:path at:CGPointMake(LEFT + CORNER, TOP + CORNER) from:M_PI];
  [path closePath];
  return [self rounded:path width:LINE_WIDTH];
}

+ (void)roundTheCornerOf:(UIBezierPath*)path at:(CGPoint)center from:(CGFloat)angle {
  [path addArcWithCenter:center radius:CORNER startAngle:angle endAngle:angle + M_PI_2 clockwise:YES];
}

+ (UIBezierPath*)hub {
  UIBezierPath* path = [UIBezierPath bezierPathWithArcCenter:HUB radius:HUB_RADIUS startAngle:0 endAngle:2 * M_PI clockwise:YES];
  return [self rounded:path width:LINE_WIDTH];
}

+ (UIBezierPath*)window {
  UIBezierPath* path = [UIBezierPath bezierPath];
  [path moveToPoint:CGPointMake(HUB.x, WINDOW_TOP)];
  [path addLineToPoint:CGPointMake(HUB.x, WINDOW_BOTTOM)];
  return [self rounded:path width:WINDOW_WIDTH];
}

+ (UIBezierPath*)rounded:(UIBezierPath*)path width:(CGFloat)width {
  path.lineWidth     = width;
  path.lineCapStyle  = kCGLineCapRound;
  path.lineJoinStyle = kCGLineJoinRound;
  return path;
}

@end
