#import "HardwareMouse.h"
#import "TextSource.h"

#import <UIKit/UIKit.h>

@class AltoScreenView;
@class AltoViewController;
@class EdgePanelsController;
@class InfoView;

class InputDevices_iOS;
class Run;

@protocol AltoViewControllerDelegate <NSObject>

- (void)altoViewControllerDidAskForRuns:(AltoViewController*)controller;

@end

@interface AltoViewController : UIViewController <HardwareMouseListener>

@property(nonatomic, readonly) EdgePanelsController*     panels;
@property(nonatomic, weak) id<AltoViewControllerDelegate> delegate;
@property(nonatomic) id<TextSource>                       clipboard;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView infoView:(InfoView*)infoView panelInfoView:(InfoView*)panelInfoView input:(InputDevices_iOS*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pasteFromClipboard;

- (void)offerCommandsOf:(const Run&)run;

- (void)typeCommandAt:(NSInteger)index;

- (void)dropTheInput;

@end
