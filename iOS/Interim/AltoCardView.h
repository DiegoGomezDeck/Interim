#import <UIKit/UIKit.h>

#include <string>

@class ActivityView;
@class AltoCardView;
@class DrivesView;
@class HelpView;
@class InfoView;
@class PanelPartView;
@class PrintTrayView;
@class TileButton;

class ActivityReport;
class Run;
class Speed;

@protocol AltoCardViewDelegate <NSObject>

- (void)altoCard:(AltoCardView*)card didAskForPower:(BOOL)on;

- (void)altoCardDidAskToClose:(AltoCardView*)card;

- (void)altoCardDidAskToEnlarge:(AltoCardView*)card;

- (void)altoCardDidAskToReduce:(AltoCardView*)card;

- (void)altoCardDidShowHalt:(AltoCardView*)card;

- (void)altoCardDidChangeSize:(AltoCardView*)card;

@end

@interface AltoCardView : UIView

@property(nonatomic, readonly) UILabel*             nameLabel;
@property(nonatomic, readonly) UILabel*             statusLabel;
@property(nonatomic, readonly) UIButton*            closeButton;
@property(nonatomic, readonly) TileButton*          enlargeButton;
@property(nonatomic, readonly) TileButton*          reduceButton;
@property(nonatomic, readonly) TileButton*          screenshotButton;
@property(nonatomic, readonly) TileButton*          powerButton;
@property(nonatomic, readonly) PanelPartView*       turnPart;
@property(nonatomic, readonly) PanelPartView*       moreCommandsPart;
@property(nonatomic, readonly) PanelPartView*       activityPart;
@property(nonatomic, readonly) PanelPartView*       sheetsPart;
@property(nonatomic, readonly) PanelPartView*       altoPart;
@property(nonatomic, readonly) ActivityView*        activityView;
@property(nonatomic, readonly) PrintTrayView*       printTrayView;
@property(nonatomic, readonly) InfoView*            infoView;
@property(nonatomic, readonly) DrivesView*          drivesView;
@property(nonatomic, readonly) NSURL*               screenshotFile;
@property(nonatomic, weak) id<AltoCardViewDelegate> delegate;
@property(nonatomic, copy) UIImage* (^screenProvider)(void);

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run alone:(BOOL)alone;

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run alone:(BOOL)alone fromScratch:(BOOL)fromScratch NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (BOOL)showsTurn:(NSString*)title;

- (void)showTurn:(NSString*)title steps:(HelpView*)steps;

- (void)showMoreCommands:(HelpView*)commands;

- (void)nameTheSnapshot:(NSString*)name;

- (void)offerLarger:(BOOL)larger smaller:(BOOL)smaller largest:(BOOL)largest alone:(BOOL)alone;

- (void)showPower:(BOOL)on;

- (void)showSpeed:(const Speed&)speed;

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles;

- (void)showActivity:(const ActivityReport&)report;

@end
