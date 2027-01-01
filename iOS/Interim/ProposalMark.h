#import <UIKit/UIKit.h>

@interface ProposalMark : NSObject

@property(nonatomic, readonly) UIView*  ground;
@property(nonatomic, readonly) UILabel* label;

- (instancetype)initWithProposal:(NSString*)proposal NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)placeIn:(CGRect)line ground:(CGRect)ground;

@end
