#ifndef PrintedPageImage_hpp
#define PrintedPageImage_hpp

#import <UIKit/UIKit.h>

#include "dover/PrintedPage.hpp"


class PrintedPageImage {
public:
  static UIImage* of(const PrintedPage& page);

};


#endif
