#import "DeviceLightsView.h"

#import "DeviceLampLayer.h"

@implementation DeviceLightsView {
  std::vector<DeviceLight>   _placed;
  AltoLights                 _work;
  NSArray<DeviceLampLayer*>* _lamps;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _lamps                      = @[];
    self.backgroundColor        = UIColor.clearColor;
    self.opaque                 = NO;
    self.userInteractionEnabled = NO;
  }
  return self;
}

- (NSUInteger)lampCount {
  return _lamps.count;
}

- (NSArray<UIColor*>*)litColors {
  NSMutableArray<UIColor*>* colors = [NSMutableArray array];
  for (DeviceLampLayer* lamp in _lamps) {
    if (lamp.lit) {
      [colors addObject:[UIColor colorWithCGColor:lamp.color]];
    }
  }
  return colors;
}

- (NSUInteger)soundingCount {
  NSUInteger count = 0;
  for (DeviceLampLayer* lamp in _lamps) {
    count += lamp.sounding ? 1 : 0;
  }
  return count;
}

- (void)placeLights:(const std::vector<DeviceLight>&)lights {
  if (lights == _placed) {
    return;
  }
  NSMutableArray<DeviceLampLayer*>* lamps = [NSMutableArray array];
  for (const DeviceLight& light : lights) {
    [lamps addObject:[DeviceLampLayer layerOf:light]];
  }
  _placed              = lights;
  _lamps               = lamps;
  self.layer.sublayers = lamps;
  [self showLamps];
}

- (void)showWork:(const AltoLights&)work {
  _work = work;
  [self showLamps];
  if (_workListener != nil) {
    _workListener(work);
  }
}

- (void)showLamps {
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  for (DeviceLampLayer* lamp in _lamps) {
    [lamp showWork:_work];
  }
  [CATransaction commit];
}

- (void)setPaused:(BOOL)paused {
  if (paused == _paused) {
    return;
  }
  _paused = paused;
  if (paused) {
    self.layer.timeOffset = [self.layer convertTime:CACurrentMediaTime() fromLayer:nil];
    self.layer.speed      = 0;
    return;
  }
  const CFTimeInterval stoppedAt = self.layer.timeOffset;
  self.layer.speed      = 1;
  self.layer.timeOffset = 0;
  self.layer.beginTime  = 0;
  self.layer.beginTime  = [self.layer convertTime:CACurrentMediaTime() fromLayer:nil] - stoppedAt;
}

@end
