#import "ActivityView.h"

#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "activity/ActivityReport.hpp"
#include "panels/ActivityLayout.hpp"

#include <optional>
#include <string>

static const CGFloat   TEXT_SIZE    = 13;
static const CGFloat   LAMP_SIZE    = 12;
static const CGFloat   NOTE_SIZE    = 12;
static const CGFloat   BAR_RADIUS   = 3;
static const CGFloat   LAMP_RADIUS  = 5;
static const CGFloat   CHEVRON_SIZE = 11;
static const CGFloat   CHEVRON_GAP  = 6;
static NSString* const OFF          = @"The Alto is off.";
static NSString* const ETHERNET     = @"Ether";
static NSString* const DETAILS      = @"Details";
static NSString* const NOTE         = @"In each frame. An emulator aid: a real Alto has no such lamps.";

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface ActivityChart : UIView

@property(nonatomic) BOOL detailsOpen;

- (BOOL)showReport:(const std::optional<ActivityReport>&)report;

- (std::optional<ActivityLayout>)layoutIn:(CGFloat)width;

@end

@implementation ActivityChart {
  std::optional<ActivityReport> _report;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.backgroundColor        = UIColor.clearColor;
    self.contentMode            = UIViewContentModeRedraw;
    self.isAccessibilityElement = YES;
  }
  return self;
}

- (BOOL)showReport:(const std::optional<ActivityReport>&)report {
  if (report == _report) {
    return NO;
  }
  _report = report;
  [self setNeedsDisplay];
  return YES;
}

- (std::optional<ActivityLayout>)layoutIn:(CGFloat)width {
  if (!_report.has_value()) {
    return std::nullopt;
  }
  return std::optional<ActivityLayout>(std::in_place, width, (int) _report->groups().size(), (int) _report->drives().size(), (int) _report->details().size(), _detailsOpen);
}

- (NSString*)accessibilityLabel {
  if (!_report.has_value()) {
    return OFF;
  }
  NSMutableArray<NSString*>* shares = [NSMutableArray array];
  for (const ActivityGroup& group : _report->groups()) {
    [shares addObject:[NSString stringWithFormat:@"%@ %d %%", stringOf(group.name()), group.percent()]];
  }
  return [shares componentsJoinedByString:@", "];
}

- (void)drawRect:(CGRect)rect {
  [super drawRect:rect];
  const std::optional<ActivityLayout> layout = [self layoutIn:self.bounds.size.width];
  if (!layout.has_value()) {
    return;
  }
  [self drawGroupsIn:*layout];
  [self drawDrivesIn:*layout];
  [self draw:ETHERNET in:layout->etherNameFrame() color:UIColor.whiteColor];
  [self draw:stringOf(_report->ether()) in:layout->etherFrame() color:RoomPalette.secondaryText];
  if (_detailsOpen) {
    [self drawDetailsIn:*layout];
  }
}

- (void)drawGroupsIn:(const ActivityLayout&)layout {
  for (int index = 0; index < (int) _report->groups().size(); index++) {
    const ActivityGroup& group = _report->groups()[(size_t) index];
    [self draw:stringOf(group.name()) in:layout.groupNameFrame(index) color:UIColor.whiteColor];
    [self fill:layout.barFrame(index) radius:BAR_RADIUS with:RoomPalette.barGround];
    [self fill:layout.filledBarFrame(index, group.percent()) radius:BAR_RADIUS with:RoomPalette.accent];
    [self draw:[NSString stringWithFormat:@"%d%%", group.percent()] in:layout.percentFrame(index) color:RoomPalette.secondaryText alignment:NSTextAlignmentRight];
  }
}

- (void)drawDrivesIn:(const ActivityLayout&)layout {
  for (int index = 0; index < (int) _report->drives().size(); index++) {
    const ActivityDrive& drive = _report->drives()[(size_t) index];
    [self draw:stringOf(drive.name()) in:layout.driveNameFrame(index) color:UIColor.whiteColor];
    for (int lamp = 0; lamp < (int) drive.lamps().size(); lamp++) {
      [self drawLamp:drive.lamps()[(size_t) lamp] in:layout.lampFrame(index, lamp)];
    }
    [self draw:stringOf(drive.place()) in:layout.placeFrame(index, (int) drive.lamps().size()) color:RoomPalette.secondaryText];
  }
}

- (void)drawLamp:(const MarkedRun&)lamp in:(const PageRect&)frame {
  [self fill:frame radius:LAMP_RADIUS with:lamp.isLit() ? RoomPalette.text : RoomPalette.unlitLamp];
  [self draw:stringOf(lamp.text()) in:frame font:[UIFont systemFontOfSize:LAMP_SIZE] color:lamp.isLit() ? RoomPalette.background : RoomPalette.muted alignment:NSTextAlignmentCenter];
}

- (void)drawDetailsIn:(const ActivityLayout&)layout {
  for (int index = 0; index < (int) _report->details().size(); index++) {
    const ActivityDetail& detail = _report->details()[(size_t) index];
    [self draw:stringOf(detail.name()) in:layout.detailFrame(index) color:RoomPalette.secondaryText];
    [self draw:stringOf(detail.value()) in:layout.detailFrame(index) color:UIColor.whiteColor alignment:NSTextAlignmentRight];
  }
  [NOTE drawInRect:PageGeometry::cgRectOf(layout.noteFrame()) withAttributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:NOTE_SIZE], NSForegroundColorAttributeName : RoomPalette.secondaryText }];
}

- (void)fill:(const PageRect&)frame radius:(CGFloat)radius with:(UIColor*)color {
  [color setFill];
  [[UIBezierPath bezierPathWithRoundedRect:PageGeometry::cgRectOf(frame) cornerRadius:radius] fill];
}

- (void)draw:(NSString*)text in:(const PageRect&)frame color:(UIColor*)color {
  [self draw:text in:frame color:color alignment:NSTextAlignmentLeft];
}

- (void)draw:(NSString*)text in:(const PageRect&)frame color:(UIColor*)color alignment:(NSTextAlignment)alignment {
  [self draw:text in:frame font:[UIFont monospacedDigitSystemFontOfSize:TEXT_SIZE weight:UIFontWeightRegular] color:color alignment:alignment];
}

- (void)draw:(NSString*)text in:(const PageRect&)frame font:(UIFont*)font color:(UIColor*)color alignment:(NSTextAlignment)alignment {
  NSMutableParagraphStyle* paragraph = [[NSMutableParagraphStyle alloc] init];
  paragraph.alignment     = alignment;
  paragraph.lineBreakMode = NSLineBreakByTruncatingTail;
  const CGFloat top = frame.midY() - font.lineHeight / 2;
  [text drawInRect:CGRectMake(frame.minX(), top, frame.width(), ceil(font.lineHeight)) withAttributes:@{ NSFontAttributeName : font, NSForegroundColorAttributeName : color, NSParagraphStyleAttributeName : paragraph }];
}

@end

@implementation ActivityView {
  ActivityChart* _activity;
  UILabel*       _offLabel;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _activity               = [[ActivityChart alloc] initWithFrame:CGRectZero];
    _offLabel               = [[UILabel alloc] initWithFrame:CGRectZero];
    _detailsButton          = [UIButton buttonWithType:UIButtonTypeCustom];
    _offLabel.text          = OFF;
    _offLabel.font          = [UIFont systemFontOfSize:TEXT_SIZE];
    _offLabel.textColor     = RoomPalette.secondaryText;
    _offLabel.textAlignment = NSTextAlignmentCenter;
    _offLabel.hidden        = YES;
    _detailsButton.hidden   = YES;
    [_detailsButton addTarget:self action:@selector(foldOrUnfoldDetails) forControlEvents:UIControlEventPrimaryActionTriggered];
    [PressedLook follow:_detailsButton];
    [self showTheChevron];
    for (UIView* piece in @[_activity, _offLabel, _detailsButton]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (UIView*)chart {
  return _activity;
}

- (void)showReport:(const ActivityReport&)report {
  const CGFloat before = [self height];
  _offLabel.hidden = YES;
  if ([_activity showReport:report]) {
    [self tellTheChangeOfHeightFrom:before];
  }
}

- (void)showPowerOff {
  const CGFloat before = [self height];
  [_activity showReport:std::nullopt];
  _offLabel.hidden = NO;
  [self tellTheChangeOfHeightFrom:before];
}

- (void)foldOrUnfoldDetails {
  const CGFloat before = [self height];
  _activity.detailsOpen = !_activity.detailsOpen;
  [_activity setNeedsDisplay];
  [self showTheChevron];
  [self tellTheChangeOfHeightFrom:before];
}

- (void)tellTheChangeOfHeightFrom:(CGFloat)before {
  _detailsButton.hidden = ![_activity layoutIn:self.bounds.size.width].has_value();
  if ([self height] != before) {
    [self setNeedsLayout];
    [self.delegate activityViewDidChangeHeight:self];
  }
}

- (CGFloat)height {
  return [self sizeThatFits:self.bounds.size].height;
}

- (void)showTheChevron {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.attributedTitle                      = [[NSAttributedString alloc] initWithString:DETAILS attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:TEXT_SIZE], NSForegroundColorAttributeName : RoomPalette.secondaryText }];
  configuration.image                                = [UIImage systemImageNamed:_activity.detailsOpen ? @"chevron.down" : @"chevron.right"];
  configuration.imagePadding                         = CHEVRON_GAP;
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE];
  configuration.baseForegroundColor                  = RoomPalette.secondaryText;
  configuration.contentInsets                        = NSDirectionalEdgeInsetsZero;
  _detailsButton.configuration                       = configuration;
  _detailsButton.contentHorizontalAlignment          = UIControlContentHorizontalAlignmentLeading;
  _detailsButton.accessibilityValue                  = _activity.detailsOpen ? @"Unfolded" : @"Folded";
}

- (CGSize)sizeThatFits:(CGSize)size {
  const std::optional<ActivityLayout> layout = [_activity layoutIn:size.width];
  return CGSizeMake(size.width, layout.has_value() ? layout->height() : ActivityLayout::heightWithNothing());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _activity.frame = self.bounds;
  _offLabel.frame = self.bounds;
  const std::optional<ActivityLayout> layout = [_activity layoutIn:self.bounds.size.width];
  if (layout.has_value()) {
    _detailsButton.frame = PageGeometry::cgRectOf(layout->detailsButtonFrame());
  }
}

@end
