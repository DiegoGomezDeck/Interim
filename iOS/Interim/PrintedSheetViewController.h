#import <UIKit/UIKit.h>

@interface PrintedSheetViewController : UIViewController

@property(nonatomic, readonly) UIScrollView* pageView;
@property(nonatomic, readonly) UIImageView*  sheetView;
@property(nonatomic, readonly) UIButton*     closeButton;

- (instancetype)initWithSheet:(UIImage*)sheet title:(NSString*)title NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
