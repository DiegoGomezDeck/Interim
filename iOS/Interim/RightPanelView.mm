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
    _runsButton            = [UIButton buttonWithType:UIButtonTypeSystem];
    _overviewButton        = [UIButton buttonWithType:UIButtonTypeSystem];
    _overviewButton.hidden = YES;
    [_runsButton setTitle:@"Runs" forState:UIControlStateNormal];
    [_overviewButton setTitle:@"Overview" forState:UIControlStateNormal];
    [self addSubview:_runsButton];
    [self addSubview:_overviewButton];
    [self showInfoView:infoView printTrayView:printTrayView];
  }
  return self;
}

- (void)offerOverview {
  _overviewButton.hidden = NO;
  [self setNeedsLayout];
}

- (void)showInfoView:(InfoView*)infoView printTrayView:(PrintTrayView*)printTrayView {
  [self showInfoView:infoView];
  [self showPrintTrayView:printTrayView];
  [self setNeedsLayout];
}

- (void)showInfoView:(InfoView*)infoView {
  [_infoView removeFromSuperview];
  _infoView                 = infoView;
  _infoView.backgroundColor = UIColor.clearColor;
  [self addSubview:_infoView];
}

- (void)showPrintTrayView:(PrintTrayView*)printTrayView {
  [_printTrayView removeFromSuperview];
  _printTrayView = printTrayView;
  if (_printTrayView != nil) {
    [self addSubview:_printTrayView];
  }
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PageRect         area   = PageGeometry::rectOf(self.bounds);
  const RightPanelLayout layout = _overviewButton.hidden ? RightPanelLayout(area) : RightPanelLayout::withOverviewButton(area);
  _runsButton.frame     = PageGeometry::cgRectOf(layout.runsButtonFrame());
  _overviewButton.frame = PageGeometry::cgRectOf(layout.overviewButtonFrame());
  if (_printTrayView == nil) {
    _infoView.frame = PageGeometry::cgRectOf(layout.infoFrame());
  } else {
    _infoView.frame      = PageGeometry::cgRectOf(layout.infoFrameAbovePrinter());
    _printTrayView.frame = PageGeometry::cgRectOf(layout.printerFrame());
  }
}

@end
