#import "LobbyFiltersView.h"

#import "LobbyIconImages.h"
#import "LobbyPalette.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"

#include "lobby/WrappedRows.hpp"

#include <algorithm>

static const CGFloat ICON_PADDING = 4;
static const CGFloat BORDER_WIDTH = 1;
static const CGFloat FINGER       = 44;
static const double  ONE_ROW      = 1e6;

@implementation LobbyFiltersView {
  std::vector<LobbyIcon> _filters;
  void (^_onChoice)(const std::string& filter);
}

- (instancetype)initWithFilters:(const std::vector<LobbyIcon>&)filters onChoice:(void (^)(const std::string& filter))onChoice {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    NSMutableArray<UIButton*>* buttons = [NSMutableArray array];
    _filters  = filters;
    _onChoice = [onChoice copy];
    for (const LobbyIcon& filter : filters) {
      UIButton* button = [self buttonOf:filter];
      [buttons addObject:button];
      [self addSubview:button];
    }
    _buttons                            = buttons;
    self.showsHorizontalScrollIndicator = NO;
  }
  return self;
}

- (UIButton*)buttonOf:(const LobbyIcon&)filter {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.title                  = [NSString stringWithUTF8String:filter.title().c_str()];
  configuration.image                  = [LobbyIconImages imageOf:filter];
  configuration.imagePadding           = ICON_PADDING;
  configuration.buttonSize             = UIButtonConfigurationSizeSmall;
  configuration.cornerStyle            = UIButtonConfigurationCornerStyleCapsule;
  configuration.background.strokeWidth = BORDER_WIDTH;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  [button addTarget:self action:@selector(choose:) forControlEvents:UIControlEventTouchUpInside];
  [PressedLook follow:button];
  return button;
}

- (void)choose:(UIButton*)button {
  _onChoice(_filters.at([_buttons indexOfObject:button]).name());
}

- (void)showChosen:(const std::string&)filter {
  for (UIButton* button in _buttons) {
    [self show:button chosen:_filters.at([_buttons indexOfObject:button]).name() == filter];
  }
}

- (void)show:(UIButton*)button chosen:(BOOL)chosen {
  UIButtonConfiguration* configuration = button.configuration;
  configuration.baseForegroundColor        = chosen ? LobbyPalette.background : LobbyPalette.text;
  configuration.background.backgroundColor = chosen ? LobbyPalette.accent : LobbyPalette.highSurface;
  configuration.background.strokeColor     = chosen ? LobbyPalette.accent : LobbyPalette.border;
  button.configuration = configuration;
  button.selected      = chosen;
}

- (CGFloat)placeButtonsInWidth:(CGFloat)width wrapped:(BOOL)wrapped {
  std::vector<PageSize> sizes;
  for (UIButton* button in _buttons) {
    const CGSize size = button.intrinsicContentSize;
    sizes.push_back(PageSize(ceil(size.width), std::max(FINGER, (CGFloat) ceil(size.height))));
  }
  const WrappedRows rows  = WrappedRows(wrapped ? width : ONE_ROW, sizes);
  int               index = 0;
  for (UIButton* button in _buttons) {
    button.frame = PageGeometry::cgRectOf(rows.frameOf(index++));
  }
  self.contentSize = CGSizeMake(wrapped ? width : CGRectGetMaxX(_buttons.lastObject.frame), rows.height());
  return rows.height();
}

@end
