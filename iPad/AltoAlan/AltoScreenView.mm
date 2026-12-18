#import "AltoScreenView.h"

#import "AltoScreenImage.hpp"

#include "AntialiasedScaling.hpp"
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

- (void)showFrame {
  [self withoutAnimation:^{
    self.screenLayer.contents = (__bridge id) self->_image->paint().CGImage;
  }];
}

- (void)showPixelPerfect {
  _scaling = std::make_unique<PixelPerfectScaling>();
  [self setNeedsLayout];
}

- (void)showAntialiased {
  _scaling = std::make_unique<AntialiasedScaling>();
  [self setNeedsLayout];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat pixelsPerPoint = self.traitCollection.displayScale;
  const CGFloat fitting        = MIN(self.bounds.size.width / _size.width, self.bounds.size.height / _size.height);
  _pointsPerAltoPoint = _scaling->pointsPerAltoPoint(fitting, pixelsPerPoint);
  [self withoutAnimation:^{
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

- (void)withoutAnimation:(void (^)(void))changes {
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  changes();
  [CATransaction commit];
}

@end
