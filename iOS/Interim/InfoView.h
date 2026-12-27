#import <UIKit/UIKit.h>

#include "panels/InfoLine.hpp"

#include <vector>

class Run;

@interface InfoView : UIView

@property(nonatomic, readonly) UITextView* textView;

- (instancetype)initWithRun:(const Run&)run;

- (instancetype)initWithLines:(const std::vector<InfoLine>&)lines NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
