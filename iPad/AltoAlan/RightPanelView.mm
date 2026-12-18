#import "RightPanelView.h"

#import "InfoView.h"
#import "MouseButtonsView.h"
#import "PageGeometry.hpp"

#include "RightPanelLayout.hpp"

@implementation RightPanelView {
  InfoView*         _infoView;
  MouseButtonsView* _mouseButtons;
}

- (instancetype)initWithListener:(MouseButtonListener*)listener infoView:(InfoView*)infoView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _runsButton   = [UIButton buttonWithType:UIButtonTypeSystem];
    _infoView     = infoView;
    _mouseButtons = [[MouseButtonsView alloc] initWithListener:listener];
    [_runsButton setTitle:@"Runs" forState:UIControlStateNormal];
    [self addSubview:_runsButton];
    [self addSubview:_infoView];
    [self addSubview:_mouseButtons];
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const RightPanelLayout layout = RightPanelLayout(PageGeometry::rectOf(self.bounds));
  _runsButton.frame   = PageGeometry::cgRectOf(layout.runsButtonFrame());
  _infoView.frame     = PageGeometry::cgRectOf(layout.infoFrame());
  _mouseButtons.frame = PageGeometry::cgRectOf(layout.mouseButtonsArea());
}

@end
