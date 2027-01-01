#import <UIKit/UIKit.h>

#include "SetupValues.hpp"

@class SetupView;

typedef void (^SetupKeeper)(const SetupValues& values, BOOL skips);

@interface SetupViewController : UIViewController

@property(nonatomic, readonly) SetupView* setupView;

- (instancetype)initWithRoom:(NSString*)room values:(const SetupValues&)values skips:(BOOL)skips offersWiring:(BOOL)offersWiring keep:(SetupKeeper)keep NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
