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

  AltoKeyCap(AltoKey itsKey, const std::string& itsLabel, int itsRow, double itsColumn, double itsWidth);

  bool isSpecial() const;

};


#endif
