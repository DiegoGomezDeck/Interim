#import <UIKit/UIKit.h>

#include <string>

class Run;
class Speed;

@interface InfoView : UIView

@property(nonatomic, readonly) UILabel*    statusLabel;
@property(nonatomic, readonly) UITextView* textView;

- (instancetype)initWithRun:(const Run&)run NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showSpeed:(const Speed&)speed;

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles;

@end
