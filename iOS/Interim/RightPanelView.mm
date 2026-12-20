#import "RightPanelView.h"

#import "InfoView.h"
#import "PageGeometry.hpp"
#import "PrintTrayView.h"

#include "panels/RightPanelLayout.hpp"

@implementation RightPanelView {
  InfoView*      _infoView;
  PrintTrayView* _printTrayView;
}

- (instancetype)initWithInfoView:(InfoView*)infoView {
  return [self initWithInfoView:infoView printTrayView:nil];
}

- (instancetype)initWithInfoView:(InfoView*)infoView printTrayView:(PrintTrayView*)printTrayView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _runsButton               = [UIButton buttonWithType:UIButtonTypeSystem];
    _infoView                 = infoView;
    _infoView.backgroundColor = UIColor.clearColor;
    [_runsButton setTitle:@"Runs" forState:UIControlStateNormal];
    [self addSubview:_runsButton];
    [self addSubview:_infoView];
    _printTrayView = printTrayView;
    if (_printTrayView != nil) {
      [self addSubview:_printTrayView];
    }
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const RightPanelLayout layout = RightPanelLayout(PageGeometry::rectOf(self.bounds));
  _runsButton.frame = PageGeometry::cgRectOf(layout.runsButtonFrame());
  if (_printTrayView == nil) {
    _infoView.frame = PageGeometry::cgRectOf(layout.infoFrame());
  } else {
    _infoView.frame      = PageGeometry::cgRectOf(layout.infoFrameAbovePrinter());
    _printTrayView.frame = PageGeometry::cgRectOf(layout.printerFrame());
  }
}

@end
