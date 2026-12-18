#import "RightPanelView.h"

#import "MouseButtonsView.h"
#import "PageGeometry.hpp"

#include "RightPanelLayout.hpp"

@implementation RightPanelView {
  MouseButtonsView* _mouseButtons;
}

- (instancetype)initWithListener:(MouseButtonListener*)listener {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _runsButton   = [UIButton buttonWithType:UIButtonTypeSystem];
    _mouseButtons = [[MouseButtonsView alloc] initWithListener:listener];
    [_runsButton setTitle:@"Runs" forState:UIControlStateNormal];
    [self addSubview:_runsButton];
    [self addSubview:_mouseButtons];
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const RightPanelLayout layout = RightPanelLayout(PageGeometry::rectOf(self.bounds));
  _runsButton.frame   = PageGeometry::cgRectOf(layout.runsButtonFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
}

@end
