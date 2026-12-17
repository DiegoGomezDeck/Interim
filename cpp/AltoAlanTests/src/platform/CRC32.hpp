#ifndef CRC32_hpp
#define CRC32_hpp

#include <vector>


class CRC32 {
private:
  static const unsigned int POLYNOMIAL = 0xEDB88320u;
  static const unsigned int ALL_ONES   = 0xFFFFFFFFu;
  static const int          BYTE_BITS  = 8;

  unsigned int _register;

public:
  CRC32();

  void add(const std::vector<unsigned char>& bytes);

  unsigned int value() const;

};


#endif
