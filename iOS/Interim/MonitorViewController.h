#import <UIKit/UIKit.h>

class MonitorChoice;

@interface MonitorViewController : UIViewController

@property(nonatomic, readonly) UIView* page;
@property(nonatomic, copy) void (^whenGone)(void);

- (void)showAltos:(UIView*)altos;

- (void)turnTo:(const MonitorChoice&)choice;

- (void)monitorIsGone;

@end
