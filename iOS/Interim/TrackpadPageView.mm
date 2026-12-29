#import "TrackpadPageView.h"

#import "MouseButtonsView.h"
#import "PageGeometry.hpp"
#import "PanelButtonView.h"
#import "TrackpadView.h"

#include "panels/TrackpadPageLayout.hpp"

@implementation TrackpadPageView

- (instancetype)initWithMouseButtonListener:(std::shared_ptr<MouseButtonListener>)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _trackpad          = [[TrackpadView alloc] initWithFrame:CGRectZero];
    _mouseButtons      = [[MouseButtonsView alloc] initWithListener:listener];
    _panelButton       = [PanelButtonView button];
    _showsMouseButtons = YES;
    for (UIView* piece in @[_trackpad, _mouseButtons, _panelButton]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (void)setShowsMouseButtons:(BOOL)showsMouseButtons {
  _showsMouseButtons   = showsMouseButtons;
  _mouseButtons.hidden = !showsMouseButtons;
  [self setNeedsLayout];
}

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free {
  return free;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const TrackpadPageLayout layout(PageGeometry::rectOf(UIEdgeInsetsInsetRect(self.bounds, self.safeAreaInsets)), _showsMouseButtons);
  _trackpad.frame     = PageGeometry::cgRectOf(layout.trackpadFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsFrame());
  _panelButton.frame  = PageGeometry::cgRectOf(layout.panelButtonFrame());
}

@end
