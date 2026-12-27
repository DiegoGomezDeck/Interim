#ifndef AltoKeyCap_hpp
#define AltoKeyCap_hpp

#include "input/AltoKey.hpp"

#include <string>


struct AltoKeyCap {
  AltoKey     key;
  std::string label;
  int         row;
  double      column;
  double      width;

  bool isSpecial() const;

};


#endif
