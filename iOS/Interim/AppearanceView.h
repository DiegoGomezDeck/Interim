#import <UIKit/UIKit.h>

#include "SetupValues.hpp"

class RoomSetup;
class SetupText;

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
@property(nonatomic, copy) void (^changeListener)(void);

- (SetupValues)values;

- (void)showValues:(const SetupValues&)values;

- (void)markWhatDiffersIn:(const RoomSetup&)setup text:(const SetupText&)text;

- (void)withdrawTheMarks;

@end
