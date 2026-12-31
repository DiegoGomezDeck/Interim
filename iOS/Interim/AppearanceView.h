#import <UIKit/UIKit.h>

@class FoldButton;
@class LookChoiceSwatches;

@interface AppearanceView : UIView

@property(nonatomic, readonly) UISwitch*           titleBarsSwitch;
@property(nonatomic, readonly) UISwitch*           wiringSwitch;
@property(nonatomic, readonly) UISwitch*           hardwareSoundSwitch;
@property(nonatomic, readonly) UISwitch*           fansAndMotorsSwitch;
@property(nonatomic, readonly) UISwitch*           roomButtonSwitch;
@property(nonatomic) BOOL                          offersWiring;
@property(nonatomic, readonly) LookChoiceSwatches* altos;
@property(nonatomic, readonly) FoldButton*         backgroundAndBorderButton;
@property(nonatomic, readonly) LookChoiceSwatches* background;
@property(nonatomic, readonly) LookChoiceSwatches* border;
@property(nonatomic, copy) void (^heightListener)(void);

@end
