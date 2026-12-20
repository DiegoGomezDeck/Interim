#ifndef HostAddressProposal_hpp
#define HostAddressProposal_hpp

#include "Run.hpp"
#include "session/RandomSource.hpp"

#include <string>


class HostAddressProposal {
public:
  static std::string of(const Run& run, RandomSource* random);

};


#endif
