#ifndef Credits_hpp
#define Credits_hpp

#include "Credit.hpp"

#include <string>
#include <vector>


class Credits {
public:
  Credits() = delete;

  static std::string introduction();

  static std::vector<Credit> all();

};


#endif
