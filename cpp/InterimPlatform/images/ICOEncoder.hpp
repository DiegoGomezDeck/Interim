#ifndef ICOEncoder_hpp
#define ICOEncoder_hpp

#include <stddef.h>
#include <vector>


class ICOEncoder {
private:
  static const size_t HEADER_BYTES = 6;
  static const size_t ENTRY_BYTES  = 16;
  static const size_t ICON         = 1;
  static const size_t PLANES       = 1;
  static const size_t BITS         = 32;

  std::vector<int>                        _sides;
  std::vector<std::vector<unsigned char>> _pngs;

  static void appendLittleEndian(std::vector<unsigned char>* bytes, size_t value, int count);

  static void appendEntry(std::vector<unsigned char>* bytes, int side, size_t size, size_t start);

public:
  void add(int side, const std::vector<unsigned char>& png);

  std::vector<unsigned char> encoded() const;

};


#endif
