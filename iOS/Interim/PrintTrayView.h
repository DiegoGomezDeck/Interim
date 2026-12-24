#import <UIKit/UIKit.h>

@interface PrintTrayView : UIView

@property(nonatomic, readonly) NSArray<UIImage*>* pageImages;
@property(nonatomic, readonly) UIButton*          shareButton;
@property(nonatomic, copy) NSData* (^pdfProvider)(void);
@property(nonatomic, copy) UIImage* (^sheetProvider)(NSUInteger page);

- (instancetype)initWithPDFName:(NSString*)pdfName NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)addPage:(UIImage*)image;

- (void)openSheetOfPage:(NSUInteger)page;

- (NSArray*)sharedItems;

@end
