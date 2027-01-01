#import "PlacedInPage.h"

#import <UIKit/UIKit.h>

#include "room/AltoPortrait.hpp"

#include <memory>

@class AltoCardView;
@class AltoScreenView;
@class AltoTitleView;
@class DeviceLightsView;
@class HelpPlacesView;
@class HyTypePaperView;
@class RoomScreensView;

class RoomStage;

@protocol RoomScreensViewDelegate <NSObject>

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens;

- (void)roomScreens:(RoomScreensView*)roomScreens willOpenCard:(AltoCardView*)card ofMachine:(NSInteger)machine;

- (void)roomScreens:(RoomScreensView*)roomScreens didAskForPower:(BOOL)on ofMachine:(NSInteger)machine;

@end

@interface RoomScreensView : UIView <PlacedInPage>

@property(nonatomic, weak) id<RoomScreensViewDelegate>  delegate;
@property(nonatomic, readonly) NSArray<AltoTitleView*>* titleViews;
@property(nonatomic, readonly) AltoCardView*            openCard;
@property(nonatomic, copy) NSArray<DeviceLightsView*>*  lightsViews;
@property(nonatomic, copy) NSArray<HyTypePaperView*>*   paperViews;
@property(nonatomic, readonly) BOOL                     hasOverview;
@property(nonatomic, readonly) UIButton*                panelButton;
@property(nonatomic, readonly) HelpPlacesView*          helpPlacesView;
@property(nonatomic, readonly) BOOL                     offersWiring;
@property(nonatomic) BOOL                               showsWiring;
@property(nonatomic) AltoPortrait                       portrait;
@property(nonatomic) BOOL                               showsTitles;
@property(nonatomic) BOOL                               showsRoomButton;
@property(nonatomic) UIColor*                           borderColor;
@property(nonatomic) UIColor*                           aloneColor;

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews titles:(NSArray<AltoTitleView*>*)titles cards:(NSArray<AltoCardView*>*)cards stage:(std::shared_ptr<RoomStage>)stage NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)roomTapped:(UITapGestureRecognizer*)tap;

- (void)roomPinched:(UIPinchGestureRecognizer*)pinch;

- (void)tapAt:(CGPoint)point;

- (BOOL)hasAScreenAt:(CGPoint)point;

- (void)focusMachine:(NSInteger)machine;

- (void)openCardOfMachine:(NSInteger)machine;

- (void)showOverview;

- (void)showTheStage;

- (void)showPaused:(BOOL)paused;

- (void)choosePortrait:(AltoPortrait)portrait;

@end
