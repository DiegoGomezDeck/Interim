#ifndef ConstantLayout_hpp
#define ConstantLayout_hpp

#include <map>
#include <vector>


class ConstantLayout {
private:
  static const int SOURCE_VALUES           = 8;
  static const int UNMASKED_SOURCES        = 4;
  static const int RSELECTS_BESIDE_REFRESH = 037;

  std::map<unsigned short, int> _addresses;

public:
  static const int CONSTANTS = 256;
  static const int USABLE    = RSELECTS_BESIDE_REFRESH * UNMASKED_SOURCES;

  ConstantLayout();

  int addressOf(unsigned short constant);

  int count() const;

  std::vector<unsigned short> memory() const;

};


#endif
