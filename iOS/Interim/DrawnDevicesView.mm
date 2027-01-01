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
    _packNames                  = @[];
    self.backgroundColor        = UIColor.clearColor;
    self.opaque                 = NO;
    self.userInteractionEnabled = NO;
    self.contentMode            = UIViewContentModeRedraw;
  }
  return self;
}

- (void)showDevices:(const std::vector<DrawnDevice>&)devices {
  NSMutableArray<NSString*>* names = [NSMutableArray array];
  NSMutableArray<NSString*>* packs = [NSMutableArray array];
  for (const DrawnDevice& device : devices) {
    [names addObject:@(device.device().name().c_str())];
    if (device.pack().isShown()) {
      [packs addObject:@(device.pack().text().c_str())];
    }
  }
  _devices                    = devices;
  _deviceNames                = [names copy];
  _packNames                  = [packs copy];
  self.isAccessibilityElement = names.count > 0;
  self.accessibilityLabel     = [names componentsJoinedByString:@", "];
  [self setNeedsDisplay];
}

- (void)drawRect:(CGRect)rect {
  for (const DrawnDevice& device : _devices) {
    [self drawNameOf:device];
    [self drawPackOf:device];
  }
}

- (void)drawNameOf:(const DrawnDevice&)device {
  [NamePlate drawName:@(device.device().name().c_str()) size:device.nameSize() centredIn:PageGeometry::cgRectOf(device.name())];
}

- (void)drawPackOf:(const DrawnDevice&)device {
  if (device.pack().isShown()) {
    [NamePlate drawPack:@(device.pack().text().c_str()) size:device.pack().letterSize() centredIn:PageGeometry::cgRectOf(device.pack().place())];
  }
}

@end
