#ifndef ROSStatusWords_hpp
#define ROSStatusWords_hpp

#include "orbit/ROSInterface.hpp"


class ROSStatusWords : public ROSInterface {
private:
  static const int NIBBLES_PER_WORD = 4;
  static const int NIBBLE_BITS      = 4;
  static const int LAST_NIBBLE      = 3;
  static const int NIBBLE           = 017;

public:
  int statusNibble(int address) const;

  virtual unsigned short statusWord(int word) const = 0;

};


#endif
