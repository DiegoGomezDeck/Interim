#import <UIKit/UIKit.h>

@class AltoCardView;
@class InfoView;

class Run;

@protocol AltoCardViewDelegate <NSObject>

- (void)altoCard:(AltoCardView*)card didAskToType:(NSString*)text;

- (void)altoCardDidAskToClose:(AltoCardView*)card;

- (void)altoCardDidShowHalt:(AltoCardView*)card;

@end

@interface AltoCardView : UIView

@property(nonatomic, readonly) UILabel*             nameLabel;
@property(nonatomic, readonly) UIButton*            closeButton;
@property(nonatomic, readonly) InfoView*            infoView;
@property(nonatomic, readonly) NSArray<UIButton*>*  commandButtons;
@property(nonatomic, weak) id<AltoCardViewDelegate> delegate;

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
