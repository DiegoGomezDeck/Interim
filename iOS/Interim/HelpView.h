#import <UIKit/UIKit.h>
#import <WebKit/WebKit.h>

#include <string>

@class HelpView;

@protocol HelpViewDelegate <NSObject>

- (void)helpView:(HelpView*)helpView didAskToType:(NSString*)text onMachine:(NSInteger)machine;

@end

@interface HelpView : UIView

@property(nonatomic, readonly) WKWebView*       webView;
@property(nonatomic, weak) id<HelpViewDelegate> delegate;

- (instancetype)initWithPage:(const std::string&)page folder:(const std::string&)folder NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)takeMessage:(id)message;

@end
