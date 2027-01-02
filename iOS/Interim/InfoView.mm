#import "InfoView.h"

#import "RoomPalette.h"

static const CGFloat PADDING       = 14;
static const CGFloat TEXT_SIZE     = 14;
static const CGFloat CODE_SCALE    = 0.92;
static const CGFloat LINE_SPACING  = 4;
static const CGFloat VALUES_LEFT   = 68;

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation InfoView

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
  return [[NSAttributedString alloc] initWithString:stringOf(run.text()) attributes:run.isCode() ? [self attributesOfCodeIn:style] : [self attributesWith:[UIFont systemFontOfSize:TEXT_SIZE] color:[self colorOf:style] of:style]];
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
    NSFontAttributeName: [UIFont monospacedSystemFontOfSize:TEXT_SIZE * CODE_SCALE weight:UIFontWeightRegular],
    NSForegroundColorAttributeName: UIColor.whiteColor,
    NSBackgroundColorAttributeName: RoomPalette.highSurface,
    NSParagraphStyleAttributeName: [self paragraphOf:style]
  };
}

- (NSParagraphStyle*)paragraphOf:(InfoStyle)style {
  NSMutableParagraphStyle* paragraph = [[NSMutableParagraphStyle alloc] init];
  paragraph.paragraphSpacing         = LINE_SPACING;
  if (style == InfoStyle::FIELD) {
    paragraph.tabStops   = @[ [[NSTextTab alloc] initWithTextAlignment:NSTextAlignmentLeft location:VALUES_LEFT options:@{}] ];
    paragraph.headIndent = VALUES_LEFT;
  }
  return paragraph;
}

- (UIColor*)colorOf:(InfoStyle)style {
  switch (style) {
    case InfoStyle::DESCRIPTION:
    case InfoStyle::FIELD:
      return UIColor.whiteColor;
    case InfoStyle::HELP:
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
