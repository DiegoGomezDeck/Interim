#include "PROMNibbles.hpp"

#include <stdexcept>


void PROMNibbles::require(const PROMImages* proms, const std::string& prom, int nibbles, const std::string& kind) {
  if (proms->size(prom) != nibbles) {
    throw std::logic_error("a " + kind + " PROM holds " + std::to_string(nibbles) + " nibbles");
  }
}
