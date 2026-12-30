#import <UIKit/UIKit.h>

@class PanelPartView;

class PanelPart;

@protocol PanelPartViewDelegate <NSObject>

- (void)panelPartDidAskToFoldOrUnfold:(PanelPartView*)part;

@end

@interface PanelPartView : UIView

@property(nonatomic, readonly) UIButton*             titleButton;
@property(nonatomic, readonly) UILabel*              detailLabel;
@property(nonatomic) UIView*                         body;
@property(nonatomic) BOOL                            folded;
@property(nonatomic, weak) id<PanelPartViewDelegate> delegate;

- (instancetype)initWithTitle:(NSString*)title symbol:(NSString*)symbol body:(UIView*)body NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)foldOrUnfold;

- (void)beginMoving;

- (void)endMoving;

- (void)rename:(NSString*)title;

- (PanelPart)partWithBodyOf:(CGFloat)height;

@end
