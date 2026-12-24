#ifndef SnapshotScreenImages_hpp
#define SnapshotScreenImages_hpp

#import <UIKit/UIKit.h>

#include "snapshots/RoomSnapshot.hpp"


class SnapshotScreenImages {
private:
  static UIImage* framed(UIImage* screen);

public:
  static NSArray<UIImage*>* of(const RoomSnapshot& snapshot);

  static UIImage* blank();

};


#endif
