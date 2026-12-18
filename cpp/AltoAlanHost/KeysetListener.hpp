#ifndef KeysetListener_hpp
#define KeysetListener_hpp

#include "input/KeysetKey.hpp"


class KeysetListener {
public:
  virtual ~KeysetListener() {
  }

  virtual void keysetKeyDown(KeysetKey key) = 0;

  virtual void keysetKeyUp(KeysetKey key) = 0;

};


#endif
