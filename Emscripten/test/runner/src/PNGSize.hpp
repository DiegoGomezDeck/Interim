#ifndef PNGSize_hpp
#define PNGSize_hpp

#include <string>


class PNGSize {
private:
  static const std::string SIGNATURE;

  static std::string number(const std::string& bytes, size_t at);

public:
  static std::string of(const std::string& bytes);

};


#endif
