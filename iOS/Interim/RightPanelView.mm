#import "RightPanelView.h"

#import "InfoView.h"
#import "PageGeometry.hpp"

#include "panels/RightPanelLayout.hpp"

@implementation RightPanelView {
  InfoView* _infoView;
}

- (instancetype)initWithInfoView:(InfoView*)infoView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _runsButton               = [UIButton buttonWithType:UIButtonTypeSystem];
    _infoView                 = infoView;
    _infoView.backgroundColor = UIColor.clearColor;
    [_runsButton setTitle:@"Runs" forState:UIControlStateNormal];
    [self addSubview:_runsButton];
    [self addSubview:_infoView];
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const RightPanelLayout layout = RightPanelLayout(PageGeometry::rectOf(self.bounds));
  _runsButton.frame = PageGeometry::cgRectOf(layout.runsButtonFrame());
  _infoView.frame   = PageGeometry::cgRectOf(layout.infoFrame());
}

@end
