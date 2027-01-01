#import <UIKit/UIKit.h>

@interface SwitchRowView : UIView

@property(nonatomic, readonly) UISwitch* control;

- (instancetype)initWithName:(NSString*)name detail:(NSString*)detail NS_DESIGNATED_INITIALIZER;

- (void)showDetail:(NSString*)detail;

- (void)showWarning:(NSString*)warning;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
