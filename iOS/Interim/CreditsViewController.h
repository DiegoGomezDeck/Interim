#import <UIKit/UIKit.h>

typedef void (^LinkOpener)(NSURL* link);

@interface CreditsViewController : UITableViewController

- (instancetype)initWithLinkOpener:(LinkOpener)linkOpener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithStyle:(UITableViewStyle)style NS_UNAVAILABLE;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
