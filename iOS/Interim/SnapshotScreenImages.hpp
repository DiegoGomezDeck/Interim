#ifndef SnapshotScreenImages_hpp
#define SnapshotScreenImages_hpp

#import <UIKit/UIKit.h>

#include <string>


class SnapshotScreenImages {
private:
  static UIImage* framed(UIImage* screen);

public:
  static NSArray<UIImage*>* of(const std::string& file);

  static UIImage* blank();

};


#endif
