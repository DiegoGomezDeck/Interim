#import <UIKit/UIKit.h>

@class ActivityView;
@class FoldButton;

class ActivityReport;

@protocol ActivityViewDelegate <NSObject>

- (void)activityViewDidChangeHeight:(ActivityView*)activityView;

@end

@interface ActivityView : UIView

@property(nonatomic, readonly) FoldButton*          detailsButton;
@property(nonatomic, readonly) UIView*              chart;
@property(nonatomic, weak) id<ActivityViewDelegate> delegate;

- (void)showReport:(const ActivityReport&)report;

- (void)showPowerOff;

- (void)foldOrUnfoldDetails;

@end
