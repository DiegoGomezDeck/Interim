#import "DeviceLampLayer.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "room/DrawingColors.hpp"

#import <UIKit/UIKit.h>

static NSString* const      TRAVEL     = @"travel";
static const int            WAVES      = 3;
static const NSTimeInterval WAVE_LASTS = 1.25;
static const CGFloat        HALO       = 2;
static const float          HALO_GLOW  = 0.38f;
static const CGFloat        EDGE       = 0.25;

static UIBezierPath* circleAt(const PagePoint& centre, CGFloat radius) {
  return [UIBezierPath bezierPathWithArcCenter:CGPointMake(centre.x(), centre.y()) radius:radius startAngle:0 endAngle:2 * M_PI clockwise:YES];
}

@implementation DeviceLampLayer {
  int                     _light;
  CAShapeLayer*           _halo;
  CAShapeLayer*           _glow;
  CALayer*                _waves;
  NSArray<CAShapeLayer*>* _rings;
  NSArray<CAAnimation*>*  _travels;
}

+ (instancetype)layerOf:(const DeviceLight&)light {
  DeviceLampLayer* layer = [self layer];
  [layer build:light];
  return layer;
}

- (BOOL)lit {
  return !_glow.hidden;
}

- (BOOL)sounding {
  return _waves != nil && !_waves.hidden;
}

- (CGColorRef)color {
  return _glow.fillColor;
}

- (void)build:(const DeviceLight&)light {
  const PageRect& place  = light.lamp();
  const PagePoint centre = PagePoint(place.midX(), place.midY());
  const CGFloat   radius = place.width() / 2;
  const CGFloat   edge   = radius * EDGE;
  _light                 = light.light();
  if (light.hasWaves()) {
    [self addWaves:light.waves()];
  }
  _halo              = [self addCircle:circleAt(centre, radius * HALO)];
  CAShapeLayer* body = [self addCircle:circleAt(centre, radius - edge / 2)];
  body.fillColor     = [RoomPalette colorOf:DrawingColors::LIGHT].CGColor;
  body.strokeColor   = RoomPalette.schematicInk.CGColor;
  body.lineWidth     = edge;
  _glow              = [self addCircle:circleAt(centre, radius - edge)];
}

- (CAShapeLayer*)addCircle:(UIBezierPath*)circle {
  CAShapeLayer* layer = [CAShapeLayer layer];
  layer.path = circle.CGPath;
  [self addSublayer:layer];
  return layer;
}

- (void)addWaves:(const SoundWaves&)waves {
  NSMutableArray<CAShapeLayer*>* rings   = [NSMutableArray array];
  NSMutableArray<CAAnimation*>*  travels = [NSMutableArray array];
  _waves                                 = [CALayer layer];
  _waves.mask                            = [self uncoveredPartOf:waves];
  for (int index = 0; index < WAVES; index++) {
    const CGFloat travelled = (CGFloat) index / WAVES;
    CAShapeLayer* ring      = [CAShapeLayer layer];
    ring.path      = circleAt(waves.centre(), waves.nearest() + (waves.farthest() - waves.nearest()) * travelled).CGPath;
    ring.opacity   = (float) (1 - travelled);
    ring.fillColor = nil;
    ring.lineWidth = SoundWaves::LINE;
    [_waves addSublayer:ring];
    [rings addObject:ring];
    [travels addObject:[self travelOf:waves from:travelled]];
  }
  _rings   = rings;
  _travels = travels;
  [self addSublayer:_waves];
}

- (CAShapeLayer*)uncoveredPartOf:(const SoundWaves&)waves {
  const CGFloat reach     = waves.farthest() + SoundWaves::LINE;
  CGPathRef     uncovered = CGPathCreateWithRect(CGRectMake(waves.centre().x() - reach, waves.centre().y() - reach, 2 * reach, 2 * reach), NULL);
  for (const PageRect& cover : waves.covers()) {
    CGPathRef covered   = CGPathCreateWithRect(PageGeometry::cgRectOf(cover), NULL);
    CGPathRef remaining = CGPathCreateCopyBySubtractingPath(uncovered, covered, false);
    CGPathRelease(covered);
    CGPathRelease(uncovered);
    uncovered = remaining;
  }
  CAShapeLayer* mask = [CAShapeLayer layer];
  mask.path          = uncovered;
  CGPathRelease(uncovered);
  return mask;
}

- (CAAnimation*)travelOf:(const SoundWaves&)waves from:(CGFloat)travelled {
  CABasicAnimation* growing = [CABasicAnimation animationWithKeyPath:@"path"];
  growing.fromValue         = (__bridge id) circleAt(waves.centre(), waves.nearest()).CGPath;
  growing.toValue           = (__bridge id) circleAt(waves.centre(), waves.farthest()).CGPath;
  CABasicAnimation* fading  = [CABasicAnimation animationWithKeyPath:@"opacity"];
  fading.fromValue          = @1;
  fading.toValue            = @0;
  CAAnimationGroup* travel  = [CAAnimationGroup animation];
  travel.animations          = @[growing, fading];
  travel.duration            = WAVE_LASTS;
  travel.timeOffset          = travelled * WAVE_LASTS;
  travel.repeatCount         = HUGE_VALF;
  travel.removedOnCompletion = NO;
  return travel;
}

- (void)showWork:(const AltoLights&)work {
  const BOOL       isOn       = work.work(_light) != DeviceWork::IDLE;
  const float      brightness = (float) work.brightness(_light);
  UIColor* const   color      = [RoomPalette colorOf:work.color(_light)];
  _halo.hidden    = !isOn;
  _halo.fillColor = color.CGColor;
  _halo.opacity   = HALO_GLOW * brightness;
  _glow.hidden    = !isOn;
  _glow.fillColor = color.CGColor;
  _glow.opacity   = brightness;
  _waves.hidden   = !isOn;
  for (CAShapeLayer* ring in _rings) {
    ring.strokeColor = color.CGColor;
    [self keep:ring travelling:isOn && !UIAccessibilityIsReduceMotionEnabled()];
  }
}

- (void)keep:(CAShapeLayer*)ring travelling:(BOOL)travelling {
  if (!travelling) {
    [ring removeAnimationForKey:TRAVEL];
  }
  else if ([ring animationForKey:TRAVEL] == nil) {
    [ring addAnimation:_travels[[_rings indexOfObject:ring]] forKey:TRAVEL];
  }
}

@end
