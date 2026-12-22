#import "EdgePanelView.h"

#import "PageGeometry.hpp"

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"

static const CGFloat HANDLE_THICKNESS = 5;
static const CGFloat HANDLE_LENGTH    = 44;
static const CGFloat RIM_THICKNESS    = 5;
static const CGFloat RIM_WHITE        = 0.45;
static const CGFloat PANEL_WHITE      = 0.12;
static const CGFloat OPAQUE           = 1;
static const CGFloat OVERLAY_ALPHA    = 0.8;

@implementation EdgePanelView {
  Edge              _edge;
  const EdgePanels* _panels;
  UIView*           _content;
  UIView*           _handle;
}

- (instancetype)initWithEdge:(Edge)edge content:(UIView*)content panels:(const EdgePanels*)panels {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _edge                       = edge;
    _panels                     = panels;
    _content                    = content;
    _grip                       = [[UIView alloc] initWithFrame:CGRectZero];
    _handle                     = [[UIView alloc] initWithFrame:CGRectZero];
    _handle.backgroundColor     = UIColor.systemGrayColor;
    _handle.layer.cornerRadius  = HANDLE_THICKNESS / 2;
    _rim                        = [[UIView alloc] initWithFrame:CGRectZero];
    _rim.backgroundColor        = [UIColor colorWithWhite:RIM_WHITE alpha:OPAQUE];
    _rim.userInteractionEnabled = NO;
    _rim.hidden                 = YES;
    self.backgroundColor        = self.panelColor;
    [_grip addSubview:_handle];
    [self addSubview:_grip];
    [self addSubview:_content];
    [self addSubview:_rim];
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PageRect bounds = PageGeometry::rectOf(self.bounds);
  _grip.frame          = PageGeometry::cgRectOf(_panels->gripIn(_edge, bounds));
  _content.frame       = PageGeometry::cgRectOf(_panels->contentIn(_edge, bounds));
  _handle.frame        = [self handleIn:_grip.bounds];
  _rim.frame           = [self rimIn:self.bounds];
  _handle.hidden       = _panels->isPinned(_edge);
  self.backgroundColor = self.panelColor;
}

- (UIColor*)panelColor {
  return [UIColor colorWithWhite:PANEL_WHITE alpha:_panels->isOverlay(_edge) ? OVERLAY_ALPHA : OPAQUE];
}

- (CGRect)rimIn:(CGRect)bounds {
  CGRect rim;
  CGRect rest;
  CGRectDivide(bounds, &rim, &rest, RIM_THICKNESS, self.innerEdge);
  return rim;
}

- (CGRectEdge)innerEdge {
  switch (_edge) {
    case Edge::BOTTOM:
      return CGRectMinYEdge;
    case Edge::LEFT:
      return CGRectMaxXEdge;
    case Edge::RIGHT:
      return CGRectMinXEdge;
  }
  return CGRectMinXEdge;
}

- (CGRect)handleIn:(CGRect)grip {
  const BOOL    upright = grip.size.height > grip.size.width;
  const CGFloat width   = upright ? HANDLE_THICKNESS : HANDLE_LENGTH;
  const CGFloat height  = upright ? HANDLE_LENGTH : HANDLE_THICKNESS;
  return CGRectMake(CGRectGetMidX(grip) - width / 2, CGRectGetMidY(grip) - height / 2, width, height);
}

@end
