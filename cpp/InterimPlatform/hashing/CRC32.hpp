#ifndef CRC32_hpp
#define CRC32_hpp

#include <vector>


class CRC32 {
private:
  unsigned int _value;

public:
  CRC32();

  void add(const std::vector<unsigned char>& bytes);

  unsigned int value() const;

};


#endif
