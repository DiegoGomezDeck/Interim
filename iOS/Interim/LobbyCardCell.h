#import "LobbyTraitsView.h"

#include "lobby/LobbyCardShape.hpp"

class LobbyCard;

@interface LobbyCardCell : UICollectionViewCell

@property(nonatomic, readonly) UIImageView*     thumbnailView;
@property(nonatomic, readonly) UILabel*         noScreenshotLabel;
@property(nonatomic, readonly) UILabel*         nameLabel;
@property(nonatomic, readonly) UILabel*         descriptionLabel;
@property(nonatomic, readonly) UILabel*         noteLabel;
@property(nonatomic, readonly) LobbyTraitsView* traitsView;

- (void)showCard:(const LobbyCard&)card shape:(const LobbyCardShape&)shape;

- (void)showThumbnail:(UIImage*)thumbnail;

- (CGFloat)neededHeight;

@end
