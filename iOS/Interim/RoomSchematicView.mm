#import "RoomSchematicView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "room/DeviceIcon.hpp"
#include "room/RoomSchematic.hpp"

#include <memory>
#include <vector>

static NSString* const ETHERNET          = @"Ethernet";
static const CGFloat   HALO              = 1;
static const CGFloat   EDGE              = 2;
static const CGFloat   DEVICE_CORNER     = 8;
static const CGFloat   TRANSCEIVER_ROUND = 3;
static const CGFloat   NAME_CORNER       = 4;
static const CGFloat   NAME_SIZE         = 12;
static const CGFloat   NAME_PADDING      = 5;
static const CGFloat   ICON_SIDE         = 26;
static const CGFloat   ICON_LINE         = 1.7;

@implementation RoomSchematicView {
  std::unique_ptr<RoomSchematic> _schematic;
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

- (void)showSchematic:(const RoomSchematic&)schematic {
  NSMutableArray<NSString*>* names = [NSMutableArray array];
  for (const PlacedDevice& placed : schematic.devices()) {
    [names addObject:@(placed.device().name().c_str())];
  }
  NSArray<NSString*>* told    = schematic.cable().empty() ? names : [@[ETHERNET] arrayByAddingObjectsFromArray:names];
  _schematic                  = std::make_unique<RoomSchematic>(schematic);
  _deviceNames                = [names copy];
  self.isAccessibilityElement = told.count > 0;
  self.accessibilityLabel     = [told componentsJoinedByString:@", "];
  [self setNeedsDisplay];
}

- (void)drawRect:(CGRect)rect {
  if (_schematic == nullptr) {
    return;
  }
  [self drawLines:_schematic->drops()];
  [self drawLines:[self cableWithItsTerminators]];
  for (const PageRect& transceiver : _schematic->transceivers()) {
    [self drawBox:PageGeometry::cgRectOf(transceiver) corner:TRANSCEIVER_ROUND];
  }
  for (const PageRect& name : _schematic->cableName()) {
    [self drawName:ETHERNET in:PageGeometry::cgRectOf(name) centred:NO];
  }
  for (const PlacedDevice& placed : _schematic->devices()) {
    [self drawDevice:placed];
  }
}

- (std::vector<PageRect>)cableWithItsTerminators {
  std::vector<PageRect>       pieces      = _schematic->cable();
  const std::vector<PageRect> terminators = _schematic->terminators();
  pieces.insert(pieces.end(), terminators.begin(), terminators.end());
  return pieces;
}

- (void)drawLines:(const std::vector<PageRect>&)lines {
  [UIColor.whiteColor setFill];
  for (const PageRect& line : lines) {
    UIRectFill(CGRectInset(PageGeometry::cgRectOf(line), -HALO, -HALO));
  }
  [RoomPalette.schematicInk setFill];
  for (const PageRect& line : lines) {
    UIRectFill(PageGeometry::cgRectOf(line));
  }
}

- (void)drawBox:(CGRect)box corner:(CGFloat)corner {
  [UIColor.whiteColor setFill];
  [[UIBezierPath bezierPathWithRoundedRect:CGRectInset(box, -HALO, -HALO) cornerRadius:corner + HALO] fill];
  UIBezierPath* edge = [UIBezierPath bezierPathWithRoundedRect:CGRectInset(box, EDGE / 2, EDGE / 2) cornerRadius:corner - EDGE / 2];
  edge.lineWidth = EDGE;
  [RoomPalette.schematicInk setStroke];
  [edge stroke];
}

- (void)drawDevice:(const PlacedDevice&)placed {
  const CGRect icon = PageGeometry::cgRectOf(placed.icon());
  [self drawLines:{ placed.wire() }];
  [self drawBox:icon corner:DEVICE_CORNER];
  [self drawIcon:DeviceIcon::of(placed.device().kind()) in:CGRectInset(icon, (icon.size.width - ICON_SIDE) / 2, (icon.size.height - ICON_SIDE) / 2)];
  if (placed.hasName()) {
    [self drawName:@(placed.device().name().c_str()) in:PageGeometry::cgRectOf(placed.name()) centred:YES];
  }
}

- (void)drawIcon:(const std::vector<std::vector<PagePoint>>&)lines in:(CGRect)square {
  const CGFloat scale = square.size.width / DeviceIcon::SIDE;
  UIBezierPath* path  = [UIBezierPath bezierPath];
  for (const std::vector<PagePoint>& line : lines) {
    [path moveToPoint:[self pointOf:line.front() in:square scale:scale]];
    for (const PagePoint& point : line) {
      [path addLineToPoint:[self pointOf:point in:square scale:scale]];
    }
  }
  path.lineWidth     = ICON_LINE * scale;
  path.lineCapStyle  = kCGLineCapRound;
  path.lineJoinStyle = kCGLineJoinRound;
  [RoomPalette.schematicInk setStroke];
  [path stroke];
}

- (CGPoint)pointOf:(const PagePoint&)point in:(CGRect)square scale:(CGFloat)scale {
  return CGPointMake(CGRectGetMinX(square) + point.x() * scale, CGRectGetMinY(square) + point.y() * scale);
}

- (void)drawName:(NSString*)name in:(CGRect)place centred:(BOOL)centred {
  NSDictionary* attributes = @{ NSFontAttributeName : [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold], NSForegroundColorAttributeName : UIColor.whiteColor };
  const CGSize  size       = [name sizeWithAttributes:attributes];
  const CGFloat width      = size.width + 2 * NAME_PADDING;
  const CGFloat left       = centred ? CGRectGetMidX(place) - width / 2 : CGRectGetMinX(place);
  [RoomPalette.unfocusedTitle setFill];
  [[UIBezierPath bezierPathWithRoundedRect:CGRectMake(left, CGRectGetMinY(place), width, place.size.height) cornerRadius:NAME_CORNER] fill];
  [name drawAtPoint:CGPointMake(left + NAME_PADDING, CGRectGetMidY(place) - size.height / 2) withAttributes:attributes];
}

@end
