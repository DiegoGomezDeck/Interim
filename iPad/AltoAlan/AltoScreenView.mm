#import "AltoScreenView.h"

#import "AltoScreenImage.hpp"
#import "PageGeometry.hpp"

#include "AntialiasedScaling.hpp"
#include "PageSize.hpp"
#include "PixelPerfectScaling.hpp"

#include <cmath>
#include <memory>

@implementation AltoScreenView {
  CGSize                           _size;
  std::unique_ptr<AltoScreenImage> _image;
  std::unique_ptr<ScreenScaling>   _scaling;
  CGFloat                          _pointsPerAltoPoint;
}

- (instancetype)initWithScreen:(const AltoScreen*)screen {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _size                            = CGSizeMake(screen->width(), screen->height());
    _image                           = std::make_unique<AltoScreenImage>(screen);
    _scaling                         = std::make_unique<AntialiasedScaling>();
    _pointsPerAltoPoint              = 1;
    _screenLayer                     = [CALayer layer];
    _screenLayer.bounds              = CGRectMake(0, 0, _size.width, _size.height);
    _screenLayer.magnificationFilter = kCAFilterNearest;
    _screenLayer.minificationFilter  = kCAFilterLinear;
    [self.layer addSublayer:_screenLayer];
  }
  return self;
}

- (CGFloat)altoPointsPerPoint {
  return 1 / _pointsPerAltoPoint;
}

- (CGPoint)altoPointAt:(CGPoint)point {
  const CGPoint origin = _screenLayer.frame.origin;
  const CGFloat x      = (point.x - origin.x) * self.altoPointsPerPoint;
  const CGFloat y      = (point.y - origin.y) * self.altoPointsPerPoint;
  return CGPointMake(MAX(0, MIN(_size.width - 1, x)), MAX(0, MIN(_size.height - 1, y)));
}

- (void)showFrame {
  [self withoutAnimation:^{
    self.screenLayer.contents = (__bridge id) self->_image->paint().CGImage;
  }];
}

- (void)showPixelPerfect {
  _scaling = std::make_unique<PixelPerfectScaling>();
  [self placeAgain];
}

- (void)showAntialiased {
  _scaling = std::make_unique<AntialiasedScaling>();
  [self placeAgain];
}

- (void)placeAgain {
  [self setNeedsLayout];
  [self.superview setNeedsLayout];
}

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free {
  const PageSize alto(_size.width, _size.height);
  const PageRect frame = _scaling->screenViewFrame(PageGeometry::rectOf(page), PageGeometry::rectOf(free), alto, self.traitCollection.displayScale);
  return PageGeometry::cgRectOf(frame);
}

- (CGRect)screenInPage:(CGRect)page free:(CGRect)free {
  const PageSize alto(_size.width, _size.height);
  const PageRect screen = _scaling->screenIn(PageGeometry::rectOf(page), PageGeometry::rectOf(free), alto, self.traitCollection.displayScale);
  return PageGeometry::cgRectOf(screen);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat pixelsPerPoint = self.traitCollection.displayScale;
  const CGFloat fitting        = MIN(self.bounds.size.width / _size.width, self.bounds.size.height / _size.height);
  _pointsPerAltoPoint = _scaling->pointsPerAltoPoint(fitting, pixelsPerPoint);
  [self alongTheViewAnimation:^{
    [self placeScreenLayerOnWholePixels:pixelsPerPoint];
    [self rasterizeScreenLayerAt:std::ceil(self->_pointsPerAltoPoint * pixelsPerPoint)];
  }];
}

- (void)placeScreenLayerOnWholePixels:(CGFloat)pixelsPerPoint {
  const CGFloat width  = _size.width * _pointsPerAltoPoint;
  const CGFloat height = _size.height * _pointsPerAltoPoint;
  const CGFloat left   = std::floor((self.bounds.size.width - width) / 2 * pixelsPerPoint) / pixelsPerPoint;
  const CGFloat top    = std::floor((self.bounds.size.height - height) / 2 * pixelsPerPoint) / pixelsPerPoint;
  _screenLayer.affineTransform = CGAffineTransformMakeScale(_pointsPerAltoPoint, _pointsPerAltoPoint);
  _screenLayer.position        = CGPointMake(left + width / 2, top + height / 2);
}

- (void)rasterizeScreenLayerAt:(CGFloat)pixelsPerAltoPoint {
  _screenLayer.shouldRasterize    = _scaling->isSmooth();
  _screenLayer.rasterizationScale = pixelsPerAltoPoint;
}

- (void)alongTheViewAnimation:(void (^)(void))changes {
  const NSTimeInterval duration = UIView.inheritedAnimationDuration;
  [CATransaction begin];
  [CATransaction setDisableActions:duration == 0];
  [CATransaction setAnimationDuration:duration];
  [CATransaction setAnimationTimingFunction:[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseInEaseOut]];
  changes();
  [CATransaction commit];
}

- (void)withoutAnimation:(void (^)(void))changes {
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  changes();
  [CATransaction commit];
}

@end
