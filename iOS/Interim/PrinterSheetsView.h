#import <UIKit/UIKit.h>

#include "room/PrintedSheets.hpp"

#include <optional>

@class PrintTrayView;

@interface PrinterSheetsView : UIView

@property(nonatomic, readonly) NSUInteger piledCount;
@property(nonatomic, readonly) NSString*  markText;
@property(nonatomic, readonly) UIButton*  openButton;

- (instancetype)initWithTray:(PrintTrayView*)tray name:(NSString*)name NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeSheets:(const std::optional<PrintedSheets>&)place;

@end
