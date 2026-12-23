#import <UIKit/UIKit.h>

@class HelpView;

@interface HelpPageViewController : UIViewController

- (instancetype)initWithHelpView:(HelpView*)helpView title:(NSString*)title NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
