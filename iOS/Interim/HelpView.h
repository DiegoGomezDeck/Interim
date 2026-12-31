#import <UIKit/UIKit.h>
#import <WebKit/WebKit.h>

#include <string>

@class HelpView;

@protocol HelpViewDelegate <NSObject>

- (void)helpView:(HelpView*)helpView didAskToType:(NSString*)text onMachine:(NSInteger)machine;

- (void)helpView:(HelpView*)helpView didAskToOpen:(NSString*)demo;

- (void)helpView:(HelpView*)helpView didAskToEnter:(NSString*)place;

- (void)helpView:(HelpView*)helpView didAskToRead:(NSString*)entry;

- (void)helpView:(HelpView*)helpView didAskForTurn:(NSInteger)turn;

- (void)helpView:(HelpView*)helpView didAskToBrowse:(NSURL*)site;

@end

@interface HelpView : UIView

@property(nonatomic, readonly) WKWebView*       webView;
@property(nonatomic, weak) id<HelpViewDelegate> delegate;
@property(nonatomic, readonly) CGFloat          contentHeight;
@property(nonatomic, copy) void (^heightListener)(void);
@property(nonatomic) BOOL                       scrolls;

- (instancetype)initWithPage:(const std::string&)page folder:(const std::string&)folder NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showPage:(const std::string&)page;

- (void)takeMessage:(id)message;

- (void)takeDemo:(NSString*)demo;

- (void)takePlace:(NSString*)place;

- (void)takeEntry:(NSString*)entry;

- (void)takeSite:(NSString*)site;

- (void)takeTurn:(NSNumber*)turn;

- (void)takeHeight:(NSNumber*)height;

- (void)markTurn:(NSInteger)turn;

- (void)openSection:(NSString*)section;

@end
