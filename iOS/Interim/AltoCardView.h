#import <UIKit/UIKit.h>

@class AltoCardView;
@class InfoView;
@class PrintTrayView;

class Run;

@protocol AltoCardViewDelegate <NSObject>

- (void)altoCard:(AltoCardView*)card didAskToType:(NSString*)text;

- (void)altoCard:(AltoCardView*)card didAskForPower:(BOOL)on;

- (void)altoCardDidAskToClose:(AltoCardView*)card;

- (void)altoCardDidShowHalt:(AltoCardView*)card;

@end

@interface AltoCardView : UIView

@property(nonatomic, readonly) UILabel*             nameLabel;
@property(nonatomic, readonly) UIButton*            powerButton;
@property(nonatomic, readonly) UIButton*            closeButton;
@property(nonatomic, readonly) InfoView*            infoView;
@property(nonatomic, readonly) PrintTrayView*       printTrayView;
@property(nonatomic, readonly) UIButton*            screenshotButton;
@property(nonatomic, readonly) NSURL*               screenshotFile;
@property(nonatomic, readonly) UIButton*            commandListButton;
@property(nonatomic, readonly) UIButton*            typeButton;
@property(nonatomic, weak) id<AltoCardViewDelegate> delegate;
@property(nonatomic, copy) UIImage* (^screenProvider)(void);

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run NS_DESIGNATED_INITIALIZER;

- (void)showPower:(BOOL)on;

- (void)chooseCommandAt:(NSInteger)index;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
