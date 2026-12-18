#ifndef AltoKeyListener_hpp
#define AltoKeyListener_hpp

#include "input/AltoKey.hpp"


class AltoKeyListener {
public:
  virtual ~AltoKeyListener() {
  }

  virtual void altoKeyDown(AltoKey key) = 0;

  virtual void altoKeyUp(AltoKey key) = 0;

};


#endif
