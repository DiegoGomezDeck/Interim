#import "LobbyToolsView.h"

#import "LobbyPalette.h"

static NSString* const ABOUT         = @"A museum you can use";
static NSString* const ABOUT_HELP    = @"What the Xerox Alto was, who made it and what grew up on it";
static NSString* const ABOUT_ICON    = @"chevron.forward";
static NSString* const SEARCH        = @"Search demos and their programs";
static const CGFloat   ABOUT_PADDING = 12;
static const CGFloat   WIDEST_ABOUT  = 820;
static const CGFloat   WIDEST_SEARCH = 420;
static const CGFloat   SEARCH_HEIGHT = 44;
static const CGFloat   BORDER_WIDTH  = 1;
static const CGFloat   GAP           = 12;

@implementation LobbyToolsView {
  NSLayoutConstraint* _aboutWidth;
  NSLayoutConstraint* _searchWidth;
  NSLayoutConstraint* _filtersWidth;
  NSLayoutConstraint* _filtersHeight;
}

- (instancetype)initWithFiltersView:(LobbyFiltersView*)filtersView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _aboutButton   = [LobbyToolsView newAboutButton];
    _searchField   = [LobbyToolsView newSearchField];
    _filtersView   = filtersView;
    self.axis      = UILayoutConstraintAxisVertical;
    self.alignment = UIStackViewAlignmentLeading;
    self.spacing   = GAP;
    for (UIView* tool in @[ _aboutButton, _searchField, _filtersView ]) {
      [self addArrangedSubview:tool];
    }
    _aboutWidth    = [_aboutButton.widthAnchor constraintEqualToConstant:0];
    _searchWidth   = [_searchField.widthAnchor constraintEqualToConstant:0];
    _filtersWidth  = [_filtersView.widthAnchor constraintEqualToConstant:0];
    _filtersHeight = [_filtersView.heightAnchor constraintEqualToConstant:0];
    [NSLayoutConstraint activateConstraints:@[ _aboutWidth, _searchWidth, _filtersWidth, _filtersHeight, [_searchField.heightAnchor constraintEqualToConstant:SEARCH_HEIGHT] ]];
  }
  return self;
}

+ (UIButton*)newAboutButton {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.title                      = ABOUT;
  configuration.subtitle                   = ABOUT_HELP;
  configuration.titleAlignment             = UIButtonConfigurationTitleAlignmentLeading;
  configuration.image                      = [UIImage systemImageNamed:ABOUT_ICON];
  configuration.imagePlacement             = NSDirectionalRectEdgeTrailing;
  configuration.imagePadding               = ABOUT_PADDING;
  configuration.baseForegroundColor        = LobbyPalette.text;
  configuration.background.backgroundColor = LobbyPalette.surface;
  configuration.background.strokeColor     = LobbyPalette.border;
  configuration.background.strokeWidth     = BORDER_WIDTH;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  button.contentHorizontalAlignment = UIControlContentHorizontalAlignmentFill;
  return button;
}

+ (UISearchTextField*)newSearchField {
  UISearchTextField* field = [[UISearchTextField alloc] init];
  field.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
  field.backgroundColor            = LobbyPalette.surface;
  field.textColor                  = LobbyPalette.text;
  field.attributedPlaceholder      = [[NSAttributedString alloc] initWithString:SEARCH attributes:@{ NSForegroundColorAttributeName : LobbyPalette.muted }];
  field.accessibilityLabel         = SEARCH;
  field.autocapitalizationType     = UITextAutocapitalizationTypeNone;
  field.autocorrectionType         = UITextAutocorrectionTypeNo;
  field.returnKeyType              = UIReturnKeySearch;
  return field;
}

- (CGFloat)heightForWidth:(CGFloat)width compact:(BOOL)compact {
  _aboutWidth.constant    = MIN(width, WIDEST_ABOUT);
  _searchWidth.constant   = compact ? width : MIN(width, WIDEST_SEARCH);
  _filtersWidth.constant  = width;
  _filtersHeight.constant = [_filtersView placeButtonsInWidth:width wrapped:!compact];
  return ceil([self systemLayoutSizeFittingSize:UILayoutFittingCompressedSize].height);
}

@end
