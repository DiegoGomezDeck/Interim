#import "InfoView.h"

#import "RoomPalette.h"

#include "Room.hpp"
#include "Run.hpp"
#include "panels/InfoText.hpp"

static const CGFloat PADDING       = 14;
static const CGFloat TEXT_SIZE     = 14;
static const CGFloat HEADING_SIZE  = 12;
static const CGFloat CODE_SCALE    = 0.92;
static const CGFloat LINE_SPACING  = 4;
static const CGFloat HEADING_SPACE = 12;
static const CGFloat VALUES_LEFT   = 68;

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation InfoView

- (instancetype)initWithRun:(const Run&)run {
  return [self initWithLines:InfoText::of(Room(run))];
}

- (instancetype)initWithLines:(const std::vector<InfoLine>&)lines {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _textView = [[UITextView alloc] initWithFrame:CGRectZero textContainer:nil];
    [self styleTheText];
    _textView.attributedText = [self textOf:lines];
    self.backgroundColor     = UIColor.clearColor;
    [self addSubview:_textView];
  }
  return self;
}

- (void)styleTheText {
  _textView.editable                          = NO;
  _textView.selectable                        = NO;
  _textView.scrollEnabled                     = YES;
  _textView.backgroundColor                   = UIColor.clearColor;
  _textView.indicatorStyle                    = UIScrollViewIndicatorStyleWhite;
  _textView.textContainerInset                = UIEdgeInsetsMake(PADDING, PADDING, PADDING, PADDING);
  _textView.textContainer.lineFragmentPadding = 0;
}

- (NSAttributedString*)textOf:(const std::vector<InfoLine>&)lines {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (size_t index = 0; index < lines.size(); index++) {
    if (index > 0) {
      [text appendAttributedString:[[NSAttributedString alloc] initWithString:@"\n"]];
    }
    [text appendAttributedString:lines[index].style() == InfoStyle::FIELD ? [self fieldOf:lines[index]] : [self lineOf:lines[index]]];
  }
  return text;
}

- (NSAttributedString*)fieldOf:(const InfoLine&)field {
  NSString*                  name = [stringOf(field.runs().front().text()) stringByAppendingString:@"\t"];
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:name attributes:[self attributesWith:[UIFont systemFontOfSize:TEXT_SIZE] color:RoomPalette.secondaryText of:InfoStyle::FIELD]]];
  [text appendAttributedString:[self run:field.runs().back() of:InfoStyle::FIELD]];
  return text;
}

- (NSAttributedString*)lineOf:(const InfoLine&)line {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] init];
  for (const MarkedRun& run : line.runs()) {
    [text appendAttributedString:[self run:run of:line.style()]];
  }
  return text;
}

- (NSAttributedString*)run:(const MarkedRun&)run of:(InfoStyle)style {
  NSString* text = style == InfoStyle::HEADING ? stringOf(run.text()).uppercaseString : stringOf(run.text());
  return [[NSAttributedString alloc] initWithString:text attributes:run.isCode() ? [self attributesOfCodeIn:style] : [self attributesWith:[self fontOf:style] color:[self colorOf:style] of:style]];
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesWith:(UIFont*)font color:(UIColor*)color of:(InfoStyle)style {
  return @{
    NSFontAttributeName: font,
    NSForegroundColorAttributeName: color,
    NSParagraphStyleAttributeName: [self paragraphOf:style]
  };
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesOfCodeIn:(InfoStyle)style {
  return @{
    NSFontAttributeName: [UIFont monospacedSystemFontOfSize:[self fontOf:style].pointSize * CODE_SCALE weight:UIFontWeightRegular],
    NSForegroundColorAttributeName: UIColor.whiteColor,
    NSBackgroundColorAttributeName: RoomPalette.highSurface,
    NSParagraphStyleAttributeName: [self paragraphOf:style]
  };
}

- (NSParagraphStyle*)paragraphOf:(InfoStyle)style {
  NSMutableParagraphStyle* paragraph = [[NSMutableParagraphStyle alloc] init];
  paragraph.paragraphSpacing       = LINE_SPACING;
  paragraph.paragraphSpacingBefore = style == InfoStyle::HEADING ? HEADING_SPACE : 0;
  if (style == InfoStyle::FIELD) {
    paragraph.tabStops   = @[ [[NSTextTab alloc] initWithTextAlignment:NSTextAlignmentLeft location:VALUES_LEFT options:@{}] ];
    paragraph.headIndent = VALUES_LEFT;
  }
  return paragraph;
}

- (UIFont*)fontOf:(InfoStyle)style {
  return style == InfoStyle::HEADING ? [UIFont systemFontOfSize:HEADING_SIZE weight:UIFontWeightSemibold] : [UIFont systemFontOfSize:TEXT_SIZE];
}

- (UIColor*)colorOf:(InfoStyle)style {
  switch (style) {
    case InfoStyle::DESCRIPTION:
    case InfoStyle::TEXT:
    case InfoStyle::FIELD:
      return UIColor.whiteColor;
    case InfoStyle::HELP:
    case InfoStyle::HEADING:
      return RoomPalette.secondaryText;
  }
  return UIColor.whiteColor;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _textView.frame = self.bounds;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, ceil([_textView sizeThatFits:CGSizeMake(size.width, CGFLOAT_MAX)].height));
}

@end
