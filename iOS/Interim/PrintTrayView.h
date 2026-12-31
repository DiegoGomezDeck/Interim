#import <UIKit/UIKit.h>

@class PrintTrayView;

class Run;

@protocol PrintTrayViewDelegate <NSObject>

- (void)printTrayDidGetASheet:(PrintTrayView*)tray;

@end

@interface PrintTrayView : UIView

@property(nonatomic, readonly) NSArray<UIImage*>*    pageImages;
@property(nonatomic, readonly) NSArray<UIImage*>*    printedImages;
@property(nonatomic, readonly) NSString*             countText;
@property(nonatomic, readonly) UIButton*             shareButton;
@property(nonatomic, weak) id<PrintTrayViewDelegate> delegate;
@property(nonatomic, copy) NSData* (^pdfProvider)(void);
@property(nonatomic, copy) void (^sheetCameOut)(void);

+ (instancetype)trayOf:(const Run&)run;

- (instancetype)initWithPDFName:(NSString*)pdfName lastSheetOnTop:(BOOL)lastSheetOnTop NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)addPage:(UIImage*)image;

- (void)openPDF;

- (NSArray*)sharedItems;

@end
