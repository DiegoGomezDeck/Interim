#import <UIKit/UIKit.h>

@class AltoScreenView;

@interface AltoViewController : UIViewController

- (instancetype)initWithScreenView:(AltoScreenView*)screenView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
