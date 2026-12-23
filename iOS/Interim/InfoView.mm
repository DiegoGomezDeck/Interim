#import "InfoView.h"

#include "Room.hpp"
#include "Run.hpp"
#include "panels/AltoStatus.hpp"
#include "panels/InfoText.hpp"
#include "session/Speed.hpp"

#include <vector>

static const CGFloat PADDING        = 14;
static const CGFloat STATUS_HEIGHT  = 20;
static const CGFloat STATUS_SPACING = 8;
static const CGFloat RADIUS         = 10;
static const CGFloat BORDER         = 1;
static const CGFloat NAME_SIZE      = 17;
static const CGFloat SMALL_SIZE     = 13;
static const CGFloat TEXT_SIZE      = 14;
static const CGFloat HEADING_SIZE   = 12;
static const CGFloat CODE_SCALE     = 0.92;
static const CGFloat LINE_SPACING   = 4;
static const CGFloat HEADING_SPACE  = 12;
static const CGFloat CHANNEL        = 255;

static UIColor* colorOf(unsigned int rgb) {
  return [UIColor colorWithRed:((rgb >> 16) & 0xFF) / CHANNEL green:((rgb >> 8) & 0xFF) / CHANNEL blue:(rgb & 0xFF) / CHANNEL alpha:1];
}

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation InfoView {
  AltoStatus            _status;
  std::vector<InfoLine> _activity;
}

- (instancetype)initWithRun:(const Run&)run {
  return [self initWithLines:InfoText::of(Room(run))];
}

- (instancetype)initWithLines:(const std::vector<InfoLine>&)lines {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _statusLabel   = [[UILabel alloc] initWithFrame:CGRectZero];
    _activityLabel = [[UILabel alloc] initWithFrame:CGRectZero];
    _textView      = [[UITextView alloc] initWithFrame:CGRectZero textContainer:nil];
    [self styleAsTheWebPanels];
    [self styleTheStatus];
    [self styleTheActivity];
    [self styleTheText];
    _textView.attributedText = [self textOf:lines activity:NO];
    [self showStatus];
    [self addSubview:_statusLabel];
    [self addSubview:_activityLabel];
    [self addSubview:_textView];
  }
  return self;
}

+ (UIColor*)background {
  return colorOf(0x121417);
}

+ (UIColor*)surface {
  return colorOf(0x1B1E23);
}

+ (UIColor*)surfaceHigh {
  return colorOf(0x23272E);
}

+ (UIColor*)border {
  return colorOf(0x2E333B);
}

+ (UIColor*)text {
  return colorOf(0xE6E8EB);
}

+ (UIColor*)muted {
  return colorOf(0x9AA1AB);
}

+ (UIColor*)faint {
  return colorOf(0x6B727C);
}

+ (UIColor*)danger {
  return colorOf(0xFF6666);
}

- (void)styleAsTheWebPanels {
  self.backgroundColor    = InfoView.surface;
  self.layer.cornerRadius = RADIUS;
  self.layer.borderWidth  = BORDER;
  self.layer.borderColor  = InfoView.border.CGColor;
  self.clipsToBounds      = YES;
}

- (void)styleTheStatus {
  _statusLabel.font                      = [UIFont monospacedDigitSystemFontOfSize:SMALL_SIZE weight:UIFontWeightRegular];
  _statusLabel.adjustsFontSizeToFitWidth = YES;
}

- (void)styleTheActivity {
  _activityLabel.numberOfLines = 0;
}

- (void)styleTheText {
  _textView.editable                          = NO;
  _textView.selectable                        = NO;
  _textView.scrollEnabled                     = YES;
  _textView.backgroundColor                   = UIColor.clearColor;
  _textView.indicatorStyle                    = UIScrollViewIndicatorStyleWhite;
  _textView.textContainerInset                = UIEdgeInsetsZero;
  _textView.textContainer.lineFragmentPadding = 0;
}

- (NSAttributedString*)textOf:(const std::vector<InfoLine>&)lines activity:(BOOL)activity {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (size_t index = 0; index < lines.size(); index++) {
    if (index > 0) {
      [text appendAttributedString:[[NSAttributedString alloc] initWithString:@"\n"]];
    }
    [text appendAttributedString:[self lineOf:lines[index] activity:activity]];
  }
  return text;
}

- (NSAttributedString*)lineOf:(const InfoLine&)line activity:(BOOL)activity {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (const MarkedRun& run : line.runs()) {
    NSString* string = line.style() == InfoStyle::HEADING ? stringOf(run.text()).uppercaseString : stringOf(run.text());
    [text appendAttributedString:[[NSAttributedString alloc] initWithString:string attributes:[self attributesOf:line.style() run:run activity:activity]]];
  }
  return text;
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesOf:(InfoStyle)style run:(const MarkedRun&)run activity:(BOOL)activity {
  UIFont* font = activity ? [self activityFontOf:style] : [self fontOf:style];
  if (run.isLamp()) {
    return @{
      NSFontAttributeName: font,
      NSForegroundColorAttributeName: run.isLit() ? InfoView.background : InfoView.faint,
      NSBackgroundColorAttributeName: run.isLit() ? InfoView.text : InfoView.surfaceHigh,
      NSParagraphStyleAttributeName: [self paragraphOf:style]
    };
  }
  if (run.isCode()) {
    return @{
      NSFontAttributeName: [UIFont monospacedSystemFontOfSize:font.pointSize * CODE_SCALE weight:UIFontWeightRegular],
      NSForegroundColorAttributeName: InfoView.text,
      NSBackgroundColorAttributeName: InfoView.surfaceHigh,
      NSParagraphStyleAttributeName: [self paragraphOf:style]
    };
  }
  return @{
    NSFontAttributeName: font,
    NSForegroundColorAttributeName: [self colorOf:style],
    NSParagraphStyleAttributeName: [self paragraphOf:style]
  };
}

- (NSParagraphStyle*)paragraphOf:(InfoStyle)style {
  NSMutableParagraphStyle* paragraph = [[NSMutableParagraphStyle alloc] init];
  paragraph.paragraphSpacing       = LINE_SPACING;
  paragraph.paragraphSpacingBefore = style == InfoStyle::HEADING ? HEADING_SPACE : 0;
  return paragraph;
}

- (UIFont*)fontOf:(InfoStyle)style {
  switch (style) {
    case InfoStyle::NAME:
      return [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
    case InfoStyle::DETAILS:
      return [UIFont systemFontOfSize:SMALL_SIZE];
    case InfoStyle::HEADING:
      return [UIFont systemFontOfSize:HEADING_SIZE weight:UIFontWeightSemibold];
    case InfoStyle::DESCRIPTION:
    case InfoStyle::HELP:
    case InfoStyle::TEXT:
      return [UIFont systemFontOfSize:TEXT_SIZE];
  }
  return [UIFont systemFontOfSize:TEXT_SIZE];
}

- (UIFont*)activityFontOf:(InfoStyle)style {
  return style == InfoStyle::TEXT ? [UIFont monospacedDigitSystemFontOfSize:TEXT_SIZE weight:UIFontWeightRegular] : [self fontOf:style];
}

- (UIColor*)colorOf:(InfoStyle)style {
  switch (style) {
    case InfoStyle::NAME:
    case InfoStyle::DESCRIPTION:
    case InfoStyle::TEXT:
      return InfoView.text;
    case InfoStyle::DETAILS:
    case InfoStyle::HELP:
    case InfoStyle::HEADING:
      return InfoView.muted;
  }
  return InfoView.text;
}

- (void)leaveOutTheStatus {
  _statusLabel.hidden = YES;
  [self setNeedsLayout];
}

- (void)showPower:(BOOL)on {
  _status.showPower(on);
  [self showStatus];
  [self showActivity:std::vector<InfoLine>()];
}

- (void)showSpeed:(const Speed&)speed {
  _status.showSpeed(speed);
  [self showStatus];
}

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles {
  _status.showHalt(reason, cycles);
  [self showStatus];
  [self.delegate infoViewDidShowHalt:self];
}

- (void)showActivity:(const std::vector<InfoLine>&)lines {
  if (lines == _activity) {
    return;
  }
  if (lines.size() != _activity.size()) {
    [self setNeedsLayout];
  }
  _activity                     = lines;
  _activityLabel.attributedText = [self textOf:lines activity:YES];
}

- (void)showStatus {
  _statusLabel.text      = stringOf(_status.text());
  _statusLabel.textColor = _status.isWarning() ? InfoView.danger : InfoView.muted;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  CGRect status;
  CGRect belowStatus;
  CGRect activity;
  CGRect text;
  CGRectDivide(CGRectInset(self.bounds, PADDING, PADDING), &status, &belowStatus, [self statusHeight], CGRectMinYEdge);
  CGRectDivide(belowStatus, &activity, &text, [self activityHeightIn:belowStatus.size.width], CGRectMinYEdge);
  _statusLabel.frame   = CGRectMake(status.origin.x, status.origin.y, status.size.width, STATUS_HEIGHT);
  _activityLabel.frame = CGRectMake(activity.origin.x, activity.origin.y, activity.size.width, MAX(0, activity.size.height - STATUS_SPACING));
  _textView.frame      = text;
}

- (CGSize)sizeThatFits:(CGSize)size {
  const CGFloat width = size.width - 2 * PADDING;
  const CGFloat text  = ceil([_textView sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height);
  return CGSizeMake(size.width, 2 * PADDING + [self statusHeight] + [self activityHeightIn:width] + text);
}

- (CGFloat)statusHeight {
  return _statusLabel.hidden ? 0 : STATUS_HEIGHT + STATUS_SPACING;
}

- (CGFloat)activityHeightIn:(CGFloat)width {
  if (_activity.empty()) {
    return 0;
  }
  return ceil([_activityLabel sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height) + STATUS_SPACING;
}

@end
