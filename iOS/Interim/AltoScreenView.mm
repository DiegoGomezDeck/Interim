#import "AltoScreenView.h"

#import "AltoScreenImage.hpp"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/PageSize.hpp"
#include "panels/PowerOnButtonLayout.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"

#include <cmath>
#include <memory>

static const CGFloat BORDER_WIDTH   = 2;
static const CGFloat POWER_RADIUS   = 10;
static const CGFloat POWER_SIZE     = 15;
static const CGFloat POWER_SMALLEST = 0.5;
static const CGFloat FLASH_WIDTH    = 3;

static const CFTimeInterval FLASH_SECONDS = 1;
static NSString* const      FLASH         = @"flash";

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
    _borderLayer                     = [CALayer layer];
    [self.layer addSublayer:_screenLayer];
    [self.layer addSublayer:_borderLayer];
    [self addThePowerOnButton];
  }
  return self;
}

- (void)addThePowerOnButton {
  _powerOnButton                                      = [UIButton buttonWithType:UIButtonTypeSystem];
  _powerOnButton.hidden                               = YES;
  _powerOnButton.pointerInteractionEnabled            = YES;
  _powerOnButton.tintColor                            = RoomPalette.background;
  _powerOnButton.backgroundColor                      = RoomPalette.accent;
  _powerOnButton.layer.cornerRadius                   = POWER_RADIUS;
  _powerOnButton.titleLabel.font                      = [UIFont boldSystemFontOfSize:POWER_SIZE];
  _powerOnButton.titleLabel.adjustsFontSizeToFitWidth = YES;
  _powerOnButton.titleLabel.minimumScaleFactor        = POWER_SMALLEST;
  [_powerOnButton setTitle:@"Power on" forState:UIControlStateNormal];
  [PressedLook follow:_powerOnButton];
  [self addSubview:_powerOnButton];
}

- (void)showPower:(BOOL)on {
  _powerOnButton.hidden = on;
  if (_powerListener != nil) {
    _powerListener();
  }
}

- (BOOL)isOn {
  return _powerOnButton.hidden;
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
  [self showPaintedFrame:[self paintFrame]];
}

- (UIImage*)paintFrame {
  return _image->paint();
}

- (void)showPaintedFrame:(UIImage*)frame {
  [self withoutAnimation:^{
    self.screenLayer.contents = (__bridge id) frame.CGImage;
  }];
}

- (UIImage*)shownFrame {
  const CGImageRef frame = (__bridge CGImageRef) _screenLayer.contents;
  return frame == nil ? nil : [UIImage imageWithCGImage:frame];
}

- (void)showPixelPerfect {
  _scaling = std::make_unique<PixelPerfectScaling>();
  [self placeAgain];
}

- (void)showAntialiased {
  _scaling = std::make_unique<AntialiasedScaling>();
  [self placeAgain];
}

- (void)showBorderOf:(UIColor*)color {
  [self withoutAnimation:^{
    self.borderLayer.borderColor = color.CGColor;
    self.borderLayer.borderWidth = color == nil ? 0 : BORDER_WIDTH;
  }];
  [self setNeedsLayout];
}

- (void)flashBorderOf:(UIColor*)color {
  CABasicAnimation* colored = [CABasicAnimation animationWithKeyPath:@"borderColor"];
  CABasicAnimation* wide    = [CABasicAnimation animationWithKeyPath:@"borderWidth"];
  CAAnimationGroup* flash   = [CAAnimationGroup animation];
  colored.fromValue = (id) color.CGColor;
  colored.toValue   = (id) color.CGColor;
  wide.fromValue    = @(FLASH_WIDTH);
  wide.toValue      = @(FLASH_WIDTH);
  flash.animations  = @[colored, wide];
  flash.duration    = FLASH_SECONDS;
  [_borderLayer addAnimation:flash forKey:FLASH];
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

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat pixelsPerPoint = self.traitCollection.displayScale;
  const CGFloat fitting        = MIN(self.bounds.size.width / _size.width, self.bounds.size.height / _size.height);
  _pointsPerAltoPoint = _scaling->pointsPerAltoPoint(fitting, pixelsPerPoint);
  const BOOL smooth   = _scaling->isSmooth(fitting, pixelsPerPoint);
  [self alongTheViewAnimation:^{
    [self placeScreenLayerOnWholePixels:pixelsPerPoint];
    [self rasterizeScreenLayer:smooth at:std::ceil(self->_pointsPerAltoPoint * pixelsPerPoint)];
  }];
}

- (void)placeScreenLayerOnWholePixels:(CGFloat)pixelsPerPoint {
  const PageSize alto(_size.width, _size.height);
  const PageRect screen = _scaling->screenInView(PageGeometry::rectOf(self.bounds), alto, pixelsPerPoint);
  _screenLayer.affineTransform = CGAffineTransformMakeScale(_pointsPerAltoPoint, _pointsPerAltoPoint);
  _screenLayer.position        = CGPointMake(screen.midX(), screen.midY());
  _powerOnButton.frame         = PageGeometry::cgRectOf(PowerOnButtonLayout::frameIn(screen));
  _borderLayer.frame           = CGRectInset(PageGeometry::cgRectOf(screen), -_borderLayer.borderWidth, -_borderLayer.borderWidth);
}

- (void)rasterizeScreenLayer:(BOOL)smooth at:(CGFloat)pixelsPerAltoPoint {
  _screenLayer.shouldRasterize    = smooth;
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
