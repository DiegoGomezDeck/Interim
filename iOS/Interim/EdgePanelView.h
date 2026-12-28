#import <UIKit/UIKit.h>

class EdgePanels;

enum class Edge;

@interface EdgePanelView : UIView

@property(nonatomic, readonly) UIView* ground;
@property(nonatomic, readonly) UIView* grip;
@property(nonatomic, readonly) UIView* rim;

- (instancetype)initWithEdge:(Edge)edge content:(UIView*)content panels:(const EdgePanels*)panels NS_DESIGNATED_INITIALIZER;

- (void)standOut;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
