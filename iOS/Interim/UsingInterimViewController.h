#import <UIKit/UIKit.h>

@class HelpView;

@interface UsingInterimViewController : UIViewController

- (instancetype)initWithHelpView:(HelpView*)helpView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
