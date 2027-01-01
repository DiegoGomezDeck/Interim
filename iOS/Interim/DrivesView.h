#import <UIKit/UIKit.h>

@class DrivesView;

class Run;

@protocol DrivesViewDelegate <NSObject>

- (void)drives:(DrivesView*)drives didChoose:(NSURL*)file forDrive:(NSInteger)drive;

- (NSData*)drives:(DrivesView*)drives packOfDrive:(NSInteger)drive;

- (void)drivesDidAskToStartFromThePack:(DrivesView*)drives;

@end

@interface DrivesView : UIView

@property(nonatomic, readonly) NSArray<UILabel*>*     packLabels;
@property(nonatomic, readonly) NSArray<UIButton*>*    changeButtons;
@property(nonatomic, readonly) NSArray<UIButton*>*    downloadButtons;
@property(nonatomic, readonly) UIButton*              startButton;
@property(nonatomic, weak) id<DrivesViewDelegate>     delegate;

- (instancetype)initWithRun:(const Run&)run NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showPack:(NSString*)name fromFilesInDrive:(NSInteger)drive;

- (NSURL*)fileOfThePackOfDrive:(NSInteger)drive;

@end
