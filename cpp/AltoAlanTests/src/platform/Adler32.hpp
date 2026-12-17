#ifndef Adler32_hpp
#define Adler32_hpp

#include <vector>


class Adler32 {
private:
  static const unsigned int MODULUS   = 65521;
  static const int          SUM_SHIFT = 16;

  unsigned int _a;
  unsigned int _b;

public:
  Adler32();

  void add(const std::vector<unsigned char>& bytes);

  unsigned int value() const;

};


#endif
