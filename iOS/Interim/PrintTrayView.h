#import <UIKit/UIKit.h>

class Run;

@interface PrintTrayView : UIView

@property(nonatomic, readonly) NSArray<UIImage*>* pageImages;
@property(nonatomic, readonly) UILabel*           countLabel;
@property(nonatomic, readonly) UIButton*          shareButton;
@property(nonatomic, copy) NSData* (^pdfProvider)(void);

+ (instancetype)trayOf:(const Run&)run;

- (instancetype)initWithPDFName:(NSString*)pdfName lastSheetOnTop:(BOOL)lastSheetOnTop NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)addPage:(UIImage*)image;

- (void)openPDF;

- (NSArray*)sharedItems;

@end
