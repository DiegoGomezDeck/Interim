#import "InfoView.h"

#include "InfoText.hpp"
#include "Run.hpp"
#include "Speed.hpp"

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
  BOOL _halted;
}

- (instancetype)initWithRun:(const Run&)run {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _statusLabel = [[UILabel alloc] initWithFrame:CGRectZero];
    _textView    = [[UITextView alloc] initWithFrame:CGRectZero textContainer:nil];
    [self styleAsTheWebPanels];
    [self styleTheStatus];
    [self styleTheText];
    _textView.attributedText = [self textOf:InfoText::of(run)];
    [self showStatus:InfoText::running() warning:NO];
    [self addSubview:_statusLabel];
    [self addSubview:_textView];
  }
  return self;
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

- (void)styleTheText {
  _textView.editable                          = NO;
  _textView.selectable                        = NO;
  _textView.scrollEnabled                     = YES;
  _textView.backgroundColor                   = UIColor.clearColor;
  _textView.indicatorStyle                    = UIScrollViewIndicatorStyleWhite;
  _textView.textContainerInset                = UIEdgeInsetsZero;
  _textView.textContainer.lineFragmentPadding = 0;
}

- (NSAttributedString*)textOf:(const std::vector<InfoLine>&)lines {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (size_t index = 0; index < lines.size(); index++) {
    if (index > 0) {
      [text appendAttributedString:[[NSAttributedString alloc] initWithString:@"\n"]];
    }
    [text appendAttributedString:[self lineOf:lines[index]]];
  }
  return text;
}

- (NSAttributedString*)lineOf:(const InfoLine&)line {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (const MarkedRun& run : line.runs()) {
    NSString* string = line.style() == InfoStyle::HEADING ? stringOf(run.text()).uppercaseString : stringOf(run.text());
    [text appendAttributedString:[[NSAttributedString alloc] initWithString:string attributes:[self attributesOf:line.style() code:run.isCode()]]];
  }
  return text;
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesOf:(InfoStyle)style code:(BOOL)code {
  UIFont* font = [self fontOf:style];
  if (code) {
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

- (void)showSpeed:(const Speed&)speed {
  if (_halted) {
    return;
  }
  [self showStatus:InfoText::runningAt(speed) warning:speed.isBelowRealTime()];
}

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles {
  _halted = YES;
  [self showStatus:InfoText::halted(reason, cycles) warning:YES];
}

- (void)showStatus:(const std::string&)status warning:(BOOL)warning {
  _statusLabel.text      = stringOf(status);
  _statusLabel.textColor = warning ? InfoView.danger : InfoView.muted;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  CGRect status;
  CGRect text;
  CGRectDivide(CGRectInset(self.bounds, PADDING, PADDING), &status, &text, STATUS_HEIGHT + STATUS_SPACING, CGRectMinYEdge);
  _statusLabel.frame = CGRectMake(status.origin.x, status.origin.y, status.size.width, STATUS_HEIGHT);
  _textView.frame    = text;
}

@end
