#import "LobbyTraitsView.h"

#import "LobbyIconImages.h"
#import "LobbyPalette.h"
#import "PageGeometry.hpp"

#include "lobby/WrappedRows.hpp"

static const CGFloat ICON_SIDE    = 24;
static const CGFloat COUNT_SIZE   = 13;
static const CGFloat PILL_PADDING = 8;
static const CGFloat PILL_MARGIN  = 2;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation LobbyTraitsView

- (void)showBackportLabel:(const std::string&)backportLabel altoCount:(int)altoCount named:(const std::string&)altos icons:(const std::vector<LobbyIcon>&)icons details:(const std::vector<std::string>&)details {
  for (UIView* shown in self.subviews) {
    [shown removeFromSuperview];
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
  std::vector<PageSize> sizes;
  for (UIView* trait in self.subviews) {
    sizes.push_back(PageGeometry::sizeOf(trait.bounds.size));
  }
  return WrappedRows(width, sizes);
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
