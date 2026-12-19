#ifndef PROMNibbles_hpp
#define PROMNibbles_hpp

#include "cpu/PROMImages.hpp"

#include <string>


class PROMNibbles {
public:
  static void require(const PROMImages* proms, const std::string& prom, int nibbles, const std::string& kind);

};


#endif
