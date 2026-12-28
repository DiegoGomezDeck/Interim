#import "EdgePanelView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"
#include "panels/PanelGround.hpp"

static const CGFloat HANDLE_THICKNESS = 5;
static const CGFloat HANDLE_LENGTH    = 44;
static const CGFloat RIM_THICKNESS    = 2;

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
    _handle.backgroundColor     = panels->isOverlay(edge) ? RoomPalette.secondaryText : UIColor.systemGrayColor;
    _handle.layer.cornerRadius  = HANDLE_THICKNESS / 2;
    _rim                        = [[UIView alloc] initWithFrame:CGRectZero];
    _rim.backgroundColor        = UIColor.blackColor;
    _rim.userInteractionEnabled = NO;
    _rim.hidden                 = YES;
    _ground                     = [[UIView alloc] initWithFrame:CGRectZero];
    _ground.backgroundColor     = panels->isOverlay(edge) ? RoomPalette.veil : RoomPalette.beige;
    [_grip addSubview:_handle];
    [self addSubview:_ground];
    [self addSubview:_grip];
    [self addSubview:_content];
    [self addSubview:_rim];
  }
  return self;
}

- (void)standOut {
  _rim.hidden = !_panels->isOverlay(_edge);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PageRect bounds = PageGeometry::rectOf(self.bounds);
  _ground.frame  = [self groundUpToTheEdgesOfThePage];
  _grip.frame    = PageGeometry::cgRectOf(_panels->gripIn(_edge, bounds));
  _content.frame = PageGeometry::cgRectOf(_panels->contentIn(_edge, bounds));
  _handle.frame  = [self handleIn:_grip.bounds];
  _rim.frame     = [self rimIn:_ground.frame];
}

- (CGRect)groundUpToTheEdgesOfThePage {
  UIView*        page   = self.superview;
  const CGRect   safe   = UIEdgeInsetsInsetRect(page.bounds, page.safeAreaInsets);
  const PageRect ground = PanelGround::of(PageGeometry::rectOf(page.bounds), PageGeometry::rectOf(safe), PageGeometry::rectOf(self.frame));
  return [self convertRect:PageGeometry::cgRectOf(ground) fromView:page];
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
