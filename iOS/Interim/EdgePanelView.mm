#import "EdgePanelView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"

static const CGFloat HANDLE_THICKNESS = 5;
static const CGFloat HANDLE_LENGTH    = 44;
static const CGFloat RIM_THICKNESS    = 2;
static const CGFloat PANEL_WHITE      = 0.12;
static const CGFloat OPAQUE           = 1;

@implementation EdgePanelView {
  Edge              _edge;
  const EdgePanels* _panels;
  UIView*           _content;
  UIView*           _handle;
  UIView*           _veil;
}

- (instancetype)initWithEdge:(Edge)edge content:(UIView*)content panels:(const EdgePanels*)panels {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _edge                       = edge;
    _panels                     = panels;
    _content                    = content;
    _grip                       = [[UIView alloc] initWithFrame:CGRectZero];
    _handle                     = [[UIView alloc] initWithFrame:CGRectZero];
    _handle.backgroundColor     = panels->isOverlay(edge) ? RoomPalette.secondaryText : UIColor.systemGrayColor;
    _handle.layer.cornerRadius  = HANDLE_THICKNESS / 2;
    _rim                        = [[UIView alloc] initWithFrame:CGRectZero];
    _rim.backgroundColor        = UIColor.blackColor;
    _rim.userInteractionEnabled = NO;
    _rim.hidden                 = YES;
    _veil                       = [[UIView alloc] initWithFrame:CGRectZero];
    _veil.backgroundColor       = RoomPalette.veil;
    _veil.hidden                = !panels->isOverlay(edge);
    self.backgroundColor        = self.panelColor;
    [_grip addSubview:_handle];
    [self addSubview:_veil];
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
  _veil.frame          = [self veilUpToTheEdgesOfThePage];
  self.backgroundColor = self.panelColor;
}

- (UIColor*)panelColor {
  return _panels->isOverlay(_edge) ? UIColor.clearColor : [UIColor colorWithWhite:PANEL_WHITE alpha:OPAQUE];
}

- (CGRect)veilUpToTheEdgesOfThePage {
  const UIEdgeInsets page  = self.superview.safeAreaInsets;
  const CGFloat      left  = _edge == Edge::LEFT ? -page.left : 0;
  const CGFloat      right = _edge == Edge::RIGHT ? -page.right : 0;
  return UIEdgeInsetsInsetRect(self.bounds, UIEdgeInsetsMake(-page.top, left, -page.bottom, right));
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
