#import <UIKit/UIKit.h>

#include "hytype/HyTypeWork.hpp"
#include "room/TypingPlace.hpp"

#include <optional>

@interface HyTypePaperView : UIView

@property(nonatomic, readonly) NSUInteger strikeCount;
@property(nonatomic, readonly) CGRect     sheetFrame;
@property(nonatomic, readonly) CGRect     carriageFrame;

- (void)placeAt:(const std::optional<TypingPlace>&)place;

- (void)showWork:(const HyTypeWork&)work;

@end
