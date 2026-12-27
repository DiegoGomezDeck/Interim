#import "LobbyCardCell.h"

#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RunBackground.h"

#include "lobby/LobbyCard.hpp"
#include "lobby/LobbyCardLayout.hpp"

#include <optional>
#include <vector>

static NSString* const NO_SCREENSHOT     = @"No screenshot";
static NSString* const PAUSE             = @", ";
static NSString* const COMMAND_FOUND     = @"Command: ";
static const CGFloat   RADIUS            = 10;
static const CGFloat   BORDER_WIDTH      = 1;
static const CGFloat   UNAVAILABLE_ALPHA = 0.5;
static const NSInteger MOST_LINES        = 2;
static const NSInteger ANY_LINES         = 0;

static const std::vector<std::string> NO_DETAILS;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation LobbyCardCell {
  std::optional<LobbyCardShape> _shape;
  PressedLook*                  _pressedLook;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _thumbnailView     = [[UIImageView alloc] init];
    _noScreenshotLabel = [self labelWithStyle:UIFontTextStyleCaption1 lines:ANY_LINES];
    _panelView         = [[UIView alloc] init];
    _nameLabel         = [self labelWithStyle:UIFontTextStyleHeadline lines:MOST_LINES];
    _descriptionLabel  = [self labelWithStyle:UIFontTextStyleSubheadline lines:MOST_LINES];
    _commandLabel      = [self labelWithStyle:UIFontTextStyleSubheadline lines:MOST_LINES];
    _noteLabel         = [self labelWithStyle:UIFontTextStyleCaption1 lines:ANY_LINES];
    _traitsView        = [[LobbyTraitsView alloc] init];
    _pressedLook       = [PressedLook over:self.contentView];
    _noScreenshotLabel.text          = NO_SCREENSHOT;
    _noScreenshotLabel.textColor     = LobbyPalette.muted;
    _noScreenshotLabel.textAlignment = NSTextAlignmentCenter;
    _thumbnailView.contentMode       = UIViewContentModeTop;
    _panelView.backgroundColor       = LobbyPalette.panel;
    for (UIView* part in @[ _thumbnailView, _noScreenshotLabel, _panelView, _nameLabel, _descriptionLabel, _commandLabel, _noteLabel, _traitsView ]) {
      [self.contentView addSubview:part];
    }
    self.contentView.layer.cornerRadius = RADIUS;
    self.contentView.layer.borderWidth  = BORDER_WIDTH;
    self.contentView.clipsToBounds      = YES;
    self.isAccessibilityElement         = YES;
    self.accessibilityTraits            = UIAccessibilityTraitButton;
    [_traitsView.storyButton addTarget:self action:@selector(readTheStory) forControlEvents:UIControlEventTouchUpInside];
    [self showBorder];
  }
  return self;
}

- (UILabel*)labelWithStyle:(UIFontTextStyle)style lines:(NSInteger)lines {
  UILabel* label                          = [[UILabel alloc] init];
  label.font                              = [UIFont preferredFontForTextStyle:style];
  label.adjustsFontForContentSizeCategory = YES;
  label.numberOfLines                     = lines;
  return label;
}

- (void)showCard:(const LobbyCard&)card command:(const std::string&)command shape:(const LobbyCardShape&)shape {
  UIColor* textColor    = shape.isUpright() ? LobbyPalette.text : [RunBackground cardTextColorOf:card.background()];
  UIColor* commandColor = shape.isUpright() ? LobbyPalette.text : [RunBackground cardAccentColorOf:card.background()];
  _shape                           = shape;
  _nameLabel.text                  = textOf(card.name());
  _descriptionLabel.text           = textOf(card.description());
  _commandLabel.text               = command.empty() ? nil : [COMMAND_FOUND stringByAppendingString:textOf(command)];
  _noteLabel.text                  = textOf(card.note());
  _nameLabel.textColor             = textColor;
  _descriptionLabel.textColor      = textColor;
  _commandLabel.textColor          = commandColor;
  _noteLabel.textColor             = textColor;
  _nameLabel.alpha                 = card.isAvailable() ? 1 : UNAVAILABLE_ALPHA;
  _thumbnailView.alpha             = card.isAvailable() ? 1 : UNAVAILABLE_ALPHA;
  self.contentView.backgroundColor = [RunBackground cardColorOf:card.background()];
  [_traitsView showStory:!card.entry().empty() backportLabel:card.backportLabel() altoCount:card.altoCount() named:card.altos() icons:card.icons() details:shape.isUpright() ? NO_DETAILS : card.details()];
  self.accessibilityLabel         = [self spokenText];
  self.accessibilityCustomActions = card.entry().empty() ? @[] : @[ [self storyAction] ];
  [self setNeedsLayout];
}

- (void)readTheStory {
  self.onStory();
}

- (UIAccessibilityCustomAction*)storyAction {
  __weak LobbyCardCell* cell = self;
  return [[UIAccessibilityCustomAction alloc] initWithName:_traitsView.storyButton.accessibilityLabel actionHandler:^BOOL(UIAccessibilityCustomAction* action) {
    [cell readTheStory];
    return YES;
  }];
}

- (NSString*)spokenText {
  NSMutableArray<NSString*>* spoken = [NSMutableArray array];
  for (UILabel* label in [self textLabels]) {
    if (label.text.length > 0) {
      [spoken addObject:label.text];
    }
  }
  return [[spoken arrayByAddingObjectsFromArray:_traitsView.texts] componentsJoinedByString:PAUSE];
}

- (void)showThumbnail:(UIImage*)thumbnail {
  _thumbnailView.image           = thumbnail;
  _thumbnailView.backgroundColor = thumbnail == nil ? LobbyPalette.highSurface : UIColor.clearColor;
  _noScreenshotLabel.hidden      = thumbnail != nil;
}

- (NSArray<UILabel*>*)textLabels {
  return @[ _nameLabel, _descriptionLabel, _commandLabel, _noteLabel ];
}

- (LobbyCardLayout)cardLayout {
  const CGFloat       width = _shape->bodyWidth();
  std::vector<double> heights;
  for (UILabel* label in [self textLabels]) {
    heights.push_back(label.text.length == 0 ? 0 : ceil([label sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height));
  }
  return LobbyCardLayout(*_shape, heights, [_traitsView heightForWidth:width]);
}

- (CGFloat)bodyHeight {
  return ceil([self cardLayout].bodyHeight());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const LobbyCardLayout layout = [self cardLayout];
  int                   text   = 0;
  for (UILabel* label in [self textLabels]) {
    label.frame = PageGeometry::cgRectOf(layout.textFrame(text++));
  }
  _thumbnailView.frame     = PageGeometry::cgRectOf(_shape->thumbnailFrame());
  _noScreenshotLabel.frame = PageGeometry::cgRectOf(_shape->uncoveredThumbnailFrame());
  _panelView.frame         = PageGeometry::cgRectOf(_shape->panelFrame());
  _traitsView.frame        = PageGeometry::cgRectOf(layout.traitsFrame());
}

- (void)setHighlighted:(BOOL)highlighted {
  [super setHighlighted:highlighted];
  [_pressedLook hold:highlighted];
  [self showBorder];
}

- (void)showBorder {
  self.contentView.layer.borderColor = (self.highlighted ? LobbyPalette.accent : LobbyPalette.border).CGColor;
}

@end
