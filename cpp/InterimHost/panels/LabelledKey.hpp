#ifndef LabelledKey_hpp
#define LabelledKey_hpp

#include "input/AltoKey.hpp"

#include <string>


class LabelledKey {
private:
  const AltoKey     _key;
  const std::string _label;
  const double      _width;

public:
  LabelledKey(AltoKey key, const std::string& label, double width);

  AltoKey key() const;

  const std::string& label() const;

  double width() const;

};


#endif
