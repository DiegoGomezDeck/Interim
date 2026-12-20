#include "BlankTridentPack.hpp"


const std::string BlankTridentPack::T80  = "blank T-80";
const std::string BlankTridentPack::T300 = "blank T-300";

bool BlankTridentPack::isNamed(const std::string& name) {
  return name == T80 || name == T300;
}
