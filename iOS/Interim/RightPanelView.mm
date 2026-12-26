#import "RightPanelView.h"

#import "CloseButton.h"
#import "HelpView.h"
#import "InfoView.h"
#import "LookChoice.h"
#import "LookChoiceButton.h"
#import "PageGeometry.hpp"

#include "panels/PanelPartsLayout.hpp"
#include "panels/RightPanelLayout.hpp"

static const NSUInteger BLACK_BORDER = 1;

@implementation RightPanelView {
  InfoView*      _infoView;
  HelpView*      _helpView;
  HelpView*      _usingInterimView;
  BOOL           _infoFolded;
  BOOL           _helpFolded;
  BOOL           _usingInterimFolded;
}

- (instancetype)initWithInfoView:(InfoView*)infoView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _infoView                 = infoView;
    _infoView.backgroundColor = UIColor.clearColor;
    _closeButton              = [CloseButton onDark];
    _lobbyButton              = [UIButton buttonWithType:UIButtonTypeSystem];
    _saveButton               = [UIButton buttonWithType:UIButtonTypeSystem];
    _overviewButton           = [UIButton buttonWithType:UIButtonTypeSystem];
    _overviewButton.hidden    = YES;
    _storyButton              = [UIButton buttonWithType:UIButtonTypeSystem];
    _storyButton.hidden       = YES;
    _titleBarsButton          = [RightPanelView titleBarsCheckbox];
    _backgroundButton         = [[LookChoiceButton alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _borderButton             = [[LookChoiceButton alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    [_borderButton chooseAt:BLACK_BORDER];
    _infoTitle                = [RightPanelView titleOfAPartTapping:@selector(foldOrUnfoldInfo) of:self];
    _helpTitle                = [RightPanelView titleOfAPartTapping:@selector(foldOrUnfoldHelp) of:self];
    _usingInterimTitle        = [RightPanelView titleOfAPartTapping:@selector(foldOrUnfoldUsingInterim) of:self];
    _usingInterimFolded       = YES;
    [_lobbyButton setTitle:@"Lobby" forState:UIControlStateNormal];
    [_saveButton setTitle:@"Save" forState:UIControlStateNormal];
    _saveButton.accessibilityLabel = @"Save a snapshot";
    [_overviewButton setTitle:@"Overview" forState:UIControlStateNormal];
    [_storyButton setTitle:@"Its story" forState:UIControlStateNormal];
    [self addSubview:_closeButton];
    [self addSubview:_lobbyButton];
    [self addSubview:_saveButton];
    [self addSubview:_overviewButton];
    [self addSubview:_storyButton];
    [self addSubview:_titleBarsButton];
    [self addSubview:_backgroundButton];
    [self addSubview:_borderButton];
    [self addSubview:_infoTitle];
    [self addSubview:_helpTitle];
    [self addSubview:_usingInterimTitle];
    [self addSubview:_infoView];
  }
  return self;
}

+ (UIButton*)titleBarsCheckbox {
  UIButton* checkbox = [UIButton buttonWithType:UIButtonTypeCustom];
  checkbox.selected  = YES;
  [checkbox setTitle:@"Title bars" forState:UIControlStateNormal];
  [checkbox setTitleColor:checkbox.tintColor forState:UIControlStateNormal];
  [checkbox setImage:[UIImage systemImageNamed:@"square"] forState:UIControlStateNormal];
  [checkbox setImage:[UIImage systemImageNamed:@"checkmark.square"] forState:UIControlStateSelected];
  return checkbox;
}

+ (UIButton*)titleOfAPartTapping:(SEL)action of:(RightPanelView*)panel {
  UIButton* title                  = [UIButton buttonWithType:UIButtonTypeSystem];
  title.hidden                     = YES;
  title.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
  title.titleLabel.font            = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
  [title addTarget:panel action:action forControlEvents:UIControlEventPrimaryActionTriggered];
  return title;
}

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView {
  [_helpView removeFromSuperview];
  [_usingInterimView removeFromSuperview];
  _helpView                 = helpView;
  _usingInterimView         = usingInterimView;
  _infoTitle.hidden         = NO;
  _helpTitle.hidden         = NO;
  _usingInterimTitle.hidden = NO;
  [self addSubview:_helpView];
  [self addSubview:_usingInterimView];
  [self showTheParts];
}

- (void)foldOrUnfoldInfo {
  _infoFolded = !_infoFolded;
  [self showTheParts];
}

- (void)foldOrUnfoldHelp {
  _helpFolded         = !_helpFolded;
  _usingInterimFolded = _usingInterimFolded || !_helpFolded;
  [self showTheParts];
}

- (void)foldOrUnfoldUsingInterim {
  _usingInterimFolded = !_usingInterimFolded;
  _helpFolded         = _helpFolded || !_usingInterimFolded;
  [self showTheParts];
}

- (void)showTheParts {
  [_infoTitle setTitle:_infoFolded ? @"▶ Info" : @"▼ Info" forState:UIControlStateNormal];
  [_helpTitle setTitle:_helpFolded ? @"▶ Help" : @"▼ Help" forState:UIControlStateNormal];
  [_usingInterimTitle setTitle:_usingInterimFolded ? @"▶ Using Interim" : @"▼ Using Interim" forState:UIControlStateNormal];
  _infoView.hidden         = _infoFolded;
  _helpView.hidden         = _helpFolded;
  _usingInterimView.hidden = _usingInterimFolded;
  [self setNeedsLayout];
}

- (void)offerOverview {
  _overviewButton.hidden = NO;
  [self setNeedsLayout];
}

- (void)offerStory {
  _storyButton.hidden = NO;
  [self setNeedsLayout];
}

- (RightPanelLayout)layoutOfTheButtons {
  const PageRect         area   = PageGeometry::rectOf(self.bounds);
  const RightPanelLayout layout = _overviewButton.hidden ? RightPanelLayout(area) : RightPanelLayout::withOverviewButton(area);
  return _storyButton.hidden ? layout : layout.withStoryButton();
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const RightPanelLayout layout = [self layoutOfTheButtons];
  _closeButton.frame      = PageGeometry::cgRectOf(layout.closeButtonFrame());
  _lobbyButton.frame      = PageGeometry::cgRectOf(layout.lobbyButtonFrame());
  _saveButton.frame       = PageGeometry::cgRectOf(layout.saveButtonFrame());
  _overviewButton.frame   = PageGeometry::cgRectOf(layout.overviewButtonFrame());
  _storyButton.frame      = PageGeometry::cgRectOf(layout.storyButtonFrame());
  _titleBarsButton.frame  = PageGeometry::cgRectOf(layout.titleBarsFrame());
  _backgroundButton.frame = PageGeometry::cgRectOf(layout.backgroundFrame());
  _borderButton.frame     = PageGeometry::cgRectOf(layout.borderFrame());
  [self placeThePartsIn:layout.infoFrame()];
}

- (void)placeThePartsIn:(const PageRect&)area {
  if (_helpView == nil) {
    _infoView.frame = PageGeometry::cgRectOf(area);
    return;
  }
  const PanelPartsLayout parts(area, !_infoFolded, !_helpFolded, !_usingInterimFolded);
  _infoTitle.frame         = PageGeometry::cgRectOf(parts.infoTitleFrame());
  _infoView.frame          = PageGeometry::cgRectOf(parts.infoFrame());
  _helpTitle.frame         = PageGeometry::cgRectOf(parts.helpTitleFrame());
  _helpView.frame          = PageGeometry::cgRectOf(parts.helpFrame());
  _usingInterimTitle.frame = PageGeometry::cgRectOf(parts.usingInterimTitleFrame());
  _usingInterimView.frame  = PageGeometry::cgRectOf(parts.usingInterimFrame());
}

@end
