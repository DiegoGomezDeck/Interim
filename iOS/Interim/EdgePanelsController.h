#import <UIKit/UIKit.h>

enum class Edge;

@interface EdgePanelsController : NSObject

@property(nonatomic, readonly) CGRect pageRect;
@property(nonatomic, readonly) CGRect freeRect;
@property(nonatomic, readonly) CGRect uncoveredRect;

- (instancetype)initWithPage:(UIView*)page NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)addPanel:(UIView*)content atEdge:(Edge)edge thickness:(CGFloat)thickness;

- (void)addOverlayPanel:(UIView*)content atEdge:(Edge)edge thickness:(CGFloat)thickness;

- (void)resizePanelAtEdge:(Edge)edge thickness:(CGFloat)thickness;

- (void)layPanelAtEdge:(Edge)edge along:(Edge)side;

- (BOOL)isOpenAtEdge:(Edge)edge;

- (UIView*)panelAtEdge:(Edge)edge;

- (void)openAtEdge:(Edge)edge;

- (void)closeAtEdge:(Edge)edge;

- (void)holdPanelAtEdge:(Edge)edge besideTheRoom:(BOOL)besideTheRoom;

- (void)releasePanelAtEdge:(Edge)edge;

- (void)closeAtEdge:(Edge)edge onTapOf:(UIButton*)button;

- (void)makePanelsStandOut;

- (void)layOutPanels;

- (BOOL)swipeFrom:(CGPoint)start by:(CGPoint)move;

- (void)swiped:(UIPanGestureRecognizer*)pan;

@end
