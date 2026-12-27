#import "LobbyTraitsView.h"

#import "LobbyIconImages.h"
#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "lobby/WrappedRows.hpp"

static NSString* const ITS_STORY     = @"Its story";
static const CGFloat   STORY_HEIGHT  = 32;
static const CGFloat   STORY_BORDER  = 1;
static const CGFloat   STORY_PADDING = 12;
static const CGFloat   ICON_SIDE     = 24;
static const CGFloat   COUNT_SIZE    = 13;
static const CGFloat   PILL_PADDING  = 8;
static const CGFloat   PILL_MARGIN   = 2;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation LobbyTraitsView {
  std::vector<PageSize> _sizes;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _storyButton                    = [UIButton buttonWithType:UIButtonTypeCustom];
    _storyButton.accessibilityLabel = ITS_STORY;
    _storyButton.titleLabel.font    = [UIFont systemFontOfSize:COUNT_SIZE weight:UIFontWeightSemibold];
    _storyButton.layer.borderColor  = LobbyPalette.accent.CGColor;
    _storyButton.layer.borderWidth  = STORY_BORDER;
    [_storyButton setTitle:ITS_STORY forState:UIControlStateNormal];
    [_storyButton setTitleColor:LobbyPalette.accent forState:UIControlStateNormal];
    _storyButton.bounds             = CGRectMake(0, 0, ceil([_storyButton sizeThatFits:CGSizeZero].width) + 2 * STORY_PADDING, STORY_HEIGHT);
    [PressedLook follow:_storyButton];
  }
  return self;
}

- (void)showStory:(BOOL)hasStory backportLabel:(const std::string&)backportLabel altoCount:(int)altoCount named:(const std::string&)altos icons:(const std::vector<LobbyIcon>&)icons details:(const std::vector<std::string>&)details {
  for (UIView* shown in self.subviews) {
    [shown removeFromSuperview];
  }
  _sizes.clear();
  if (hasStory) {
    [self addTrait:_storyButton saying:ITS_STORY];
  }
  if (!backportLabel.empty()) {
    [self addBackportPillSaying:textOf(backportLabel)];
  }
  if (altoCount > 0) {
    [self addTrait:[self circleOf:altoCount] saying:textOf(altos)];
  }
  for (const LobbyIcon& icon : icons) {
    [self addTrait:[self viewOf:icon] saying:textOf(icon.title())];
  }
  for (const std::string& detail : details) {
    [self addTrait:[self pillOf:textOf(detail)] saying:textOf(detail)];
  }
  [self setNeedsLayout];
}

- (void)addTrait:(UIView*)trait saying:(NSString*)text {
  trait.accessibilityLabel = text;
  trait.backgroundColor    = LobbyPalette.highSurface;
  trait.clipsToBounds      = YES;
  [self addSubview:trait];
  _sizes.push_back(PageGeometry::sizeOf(trait.bounds.size));
}

- (void)addBackportPillSaying:(NSString*)text {
  UILabel* pill = [self pillOf:text];
  [self addTrait:pill saying:text];
  pill.textColor       = LobbyPalette.background;
  pill.backgroundColor = LobbyPalette.accent;
}

- (UIView*)viewOf:(const LobbyIcon&)icon {
  UIImageView* view = [[UIImageView alloc] initWithImage:[LobbyIconImages imageOf:icon]];
  view.contentMode  = UIViewContentModeCenter;
  view.tintColor    = LobbyPalette.text;
  view.bounds       = CGRectMake(0, 0, ICON_SIDE, ICON_SIDE);
  return view;
}

- (UILabel*)circleOf:(int)count {
  UILabel* circle      = [[UILabel alloc] init];
  circle.text          = [NSString stringWithFormat:@"%d", count];
  circle.font          = [UIFont systemFontOfSize:COUNT_SIZE weight:UIFontWeightSemibold];
  circle.textColor     = LobbyPalette.text;
  circle.textAlignment = NSTextAlignmentCenter;
  circle.bounds        = CGRectMake(0, 0, ICON_SIDE, ICON_SIDE);
  return circle;
}

- (UILabel*)pillOf:(NSString*)text {
  UILabel* pill      = [[UILabel alloc] init];
  pill.text          = text;
  pill.font          = [UIFont preferredFontForTextStyle:UIFontTextStyleCaption1];
  pill.textColor     = LobbyPalette.muted;
  pill.textAlignment = NSTextAlignmentCenter;
  const CGSize size = [pill sizeThatFits:CGSizeZero];
  pill.bounds        = CGRectMake(0, 0, ceil(size.width) + 2 * PILL_PADDING, ceil(size.height) + 2 * PILL_MARGIN);
  return pill;
}

- (WrappedRows)rowsForWidth:(CGFloat)width {
  return WrappedRows(width, _sizes);
}

- (CGFloat)heightForWidth:(CGFloat)width {
  return [self rowsForWidth:width].height();
}

- (NSArray<NSString*>*)texts {
  return [self.subviews valueForKey:@"accessibilityLabel"];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const WrappedRows rows  = [self rowsForWidth:self.bounds.size.width];
  int               index = 0;
  for (UIView* trait in self.subviews) {
    trait.frame              = PageGeometry::cgRectOf(rows.frameOf(index++));
    trait.layer.cornerRadius = trait.bounds.size.height / 2;
  }
}

@end
