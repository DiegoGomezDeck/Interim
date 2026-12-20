#ifndef ControlRAMSize_hpp
#define ControlRAMSize_hpp

#include "cpu/ControlMemoryConfiguration.hpp"

#include <string>


class ControlRAMSize {
public:
  static const ControlMemoryConfiguration& named(const std::string& size);

};


#endif
