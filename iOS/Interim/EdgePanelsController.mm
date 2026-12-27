#import "EdgePanelsController.h"

#import "EdgePanelTab.h"
#import "EdgePanelView.h"
#import "PageGeometry.hpp"

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"
#include "panels/EdgeSwipe.hpp"
#include "panels/PanelChange.hpp"

static const NSTimeInterval SLIDE_SECONDS = 0.25;
static const Edge           EDGES[]       = { Edge::BOTTOM, Edge::LEFT, Edge::RIGHT };

@interface EdgePanelsController () <UIGestureRecognizerDelegate>
@end

@implementation EdgePanelsController {
  __weak UIView*                                  _page;
  EdgePanels                                      _panels;
  NSMutableDictionary<NSNumber*, EdgePanelView*>* _views;
  NSMutableDictionary<NSNumber*, UIButton*>*      _tabs;
}

- (instancetype)initWithPage:(UIView*)page {
  self = [super init];
  if (self) {
    _page  = page;
    _views = [NSMutableDictionary dictionary];
    _tabs  = [NSMutableDictionary dictionary];
  }
  return self;
}

- (void)addPanel:(UIView*)content atEdge:(Edge)edge thickness:(CGFloat)thickness {
  _panels.add(edge, thickness);
  [self showPanel:content atEdge:edge];
}

- (void)addOverlayPanel:(UIView*)content atEdge:(Edge)edge thickness:(CGFloat)thickness {
  _panels.addOverlay(edge, thickness);
  [self showPanel:content atEdge:edge];
  [self showTabAtEdge:edge];
}

- (void)showTabAtEdge:(Edge)edge {
  __weak EdgePanelsController* weakSelf = self;
  UIButton*                    tab      = [EdgePanelTab tab];
  [tab addAction:[UIAction actionWithHandler:^(UIAction* action) {
    [weakSelf openAtEdge:edge];
  }] forControlEvents:UIControlEventPrimaryActionTriggered];
  _tabs[[self keyOf:edge]] = tab;
  [_page addSubview:tab];
  [self layOutPanels];
}

- (void)showPanel:(UIView*)content atEdge:(Edge)edge {
  EdgePanelView* panel = [[EdgePanelView alloc] initWithEdge:edge content:content panels:&_panels];
  _views[[self keyOf:edge]] = panel;
  [_page addSubview:panel];
  [panel.grip addGestureRecognizer:[[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(swiped:)]];
  [_page addGestureRecognizer:[self swipeFromEdge:edge]];
  [self layOutPanels];
}

- (UIScreenEdgePanGestureRecognizer*)swipeFromEdge:(Edge)edge {
  UIScreenEdgePanGestureRecognizer* swipe = [[UIScreenEdgePanGestureRecognizer alloc] initWithTarget:self action:@selector(swiped:)];
  swipe.edges             = [self rectEdgeOf:edge];
  swipe.delegate          = self;
  swipe.allowedTouchTypes = @[ @(UITouchTypeDirect) ];
  return swipe;
}

- (NSNumber*)keyOf:(Edge)edge {
  return @((int) edge);
}

- (UIRectEdge)rectEdgeOf:(Edge)edge {
  switch (edge) {
    case Edge::BOTTOM:
      return UIRectEdgeBottom;
    case Edge::LEFT:
      return UIRectEdgeLeft;
    case Edge::RIGHT:
      return UIRectEdgeRight;
  }
  return UIRectEdgeNone;
}

- (void)resizePanelAtEdge:(Edge)edge thickness:(CGFloat)thickness {
  _panels.resize(edge, thickness);
  [self layOutPanels];
}

- (BOOL)isOpenAtEdge:(Edge)edge {
  return _panels.isOpen(edge);
}

- (UIView*)panelAtEdge:(Edge)edge {
  return _views[[self keyOf:edge]];
}

- (UIButton*)tabAtEdge:(Edge)edge {
  return _tabs[[self keyOf:edge]];
}

- (CGRect)pageRect {
  return UIEdgeInsetsInsetRect(_page.bounds, _page.safeAreaInsets);
}

- (CGRect)freeRect {
  return PageGeometry::cgRectOf(_panels.freeIn(PageGeometry::rectOf(self.pageRect)));
}

- (void)makePanelsStandOut {
  for (EdgePanelView* panel in _views.allValues) {
    panel.rim.hidden = NO;
  }
}

- (void)layOutPanels {
  for (const Edge edge : EDGES) {
    if (_panels.has(edge)) {
      const CGRect room  = _panels.isOpen(edge) ? self.pageRect : _page.bounds;
      UIView*      panel = [self panelAtEdge:edge];
      panel.frame = PageGeometry::cgRectOf(_panels.frameIn(edge, PageGeometry::rectOf(room)));
      [panel setNeedsLayout];
      [self placeTheTabAtEdge:edge];
    }
  }
}

- (void)placeTheTabAtEdge:(Edge)edge {
  UIButton* tab = [self tabAtEdge:edge];
  tab.frame = PageGeometry::cgRectOf(_panels.tabIn(PageGeometry::rectOf(self.pageRect)));
  tab.alpha = _panels.isOpen(edge) ? 0 : 1;
}

- (BOOL)swipeFrom:(CGPoint)start by:(CGPoint)move {
  const EdgeSwipe   swipe(PageGeometry::pointOf(start), PageGeometry::pointOf(move));
  const PanelChange change = swipe.changeOf(_panels, PageGeometry::rectOf(self.pageRect));
  if (change.isNone()) {
    return NO;
  }
  change.applyTo(&_panels);
  [self slide];
  return YES;
}

- (void)openAtEdge:(Edge)edge {
  _panels.open(edge);
  [self slide];
}

- (void)closeAtEdge:(Edge)edge onTapOf:(UIButton*)button {
  __weak EdgePanelsController* weakSelf = self;
  [button addAction:[UIAction actionWithHandler:^(UIAction* action) {
    [weakSelf closeAtEdge:edge];
  }] forControlEvents:UIControlEventPrimaryActionTriggered];
}

- (void)closeAtEdge:(Edge)edge {
  _panels.close(edge);
  [self slide];
}

- (void)slide {
  [UIView animateWithDuration:SLIDE_SECONDS animations:^{
    [self layOutPanels];
    [self->_page setNeedsLayout];
    [self->_page layoutIfNeeded];
  }];
}

- (void)swiped:(UIPanGestureRecognizer*)pan {
  if (pan.state != UIGestureRecognizerStateChanged && pan.state != UIGestureRecognizerStateEnded) {
    return;
  }
  const CGPoint location = [pan locationInView:_page];
  const CGPoint move     = [pan translationInView:_page];
  if ([self swipeFrom:CGPointMake(location.x - move.x, location.y - move.y) by:move]) {
    pan.enabled = NO;
    pan.enabled = YES;
  }
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer*)recognizer shouldReceiveTouch:(UITouch*)touch {
  const UIRectEdge rectEdge = ((UIScreenEdgePanGestureRecognizer*) recognizer).edges;
  for (const Edge edge : EDGES) {
    if ([self rectEdgeOf:edge] == rectEdge && _panels.isOpen(edge)) {
      return NO;
    }
  }
  return YES;
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer*)recognizer shouldBeRequiredToFailByGestureRecognizer:(UIGestureRecognizer*)other {
  return ![other isKindOfClass:UIHoverGestureRecognizer.class];
}

@end
