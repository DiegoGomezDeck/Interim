#import "DrawnDevicesView.h"

#import "NamePlate.h"
#import "PageGeometry.hpp"

@implementation DrawnDevicesView {
  std::vector<DrawnDevice> _devices;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _deviceNames                = @[];
    self.backgroundColor        = UIColor.clearColor;
    self.opaque                 = NO;
    self.userInteractionEnabled = NO;
    self.contentMode            = UIViewContentModeRedraw;
  }
  return self;
}

- (void)showDevices:(const std::vector<DrawnDevice>&)devices {
  NSMutableArray<NSString*>* names = [NSMutableArray array];
  for (const DrawnDevice& device : devices) {
    [names addObject:@(device.device().name().c_str())];
  }
  _devices                    = devices;
  _deviceNames                = [names copy];
  self.isAccessibilityElement = names.count > 0;
  self.accessibilityLabel     = [names componentsJoinedByString:@", "];
  [self setNeedsDisplay];
}

- (void)drawRect:(CGRect)rect {
  for (const DrawnDevice& device : _devices) {
    if (device.hasName()) {
      [self drawNameOf:device];
    }
  }
}

- (void)drawNameOf:(const DrawnDevice&)device {
  NSString*    name  = @(device.device().name().c_str());
  const CGRect place = PageGeometry::cgRectOf(device.name());
  if (device.hasNamePlate()) {
    [NamePlate drawName:name size:device.nameSize() centredIn:place];
    return;
  }
  [NamePlate writeName:name size:device.nameSize() centredIn:place];
}

@end
