#import <UIKit/UIKit.h>

#include "panels/InfoLine.hpp"

#include <string>
#include <vector>

@class InfoView;

class Run;
class Speed;

@protocol InfoViewDelegate <NSObject>

- (void)infoViewDidShowHalt:(InfoView*)infoView;

@end

@interface InfoView : UIView

@property(nonatomic, readonly) UILabel*         statusLabel;
@property(nonatomic, readonly) UILabel*         activityLabel;
@property(nonatomic, readonly) UITextView*      textView;
@property(nonatomic, weak) id<InfoViewDelegate> delegate;

- (instancetype)initWithRun:(const Run&)run;

- (instancetype)initWithLines:(const std::vector<InfoLine>&)lines NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)leaveOutTheStatus;

- (void)showPower:(BOOL)on;

- (void)showSpeed:(const Speed&)speed;

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles;

- (void)showActivity:(const std::vector<InfoLine>&)lines;

@end
