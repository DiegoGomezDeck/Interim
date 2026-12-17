#include "Bus.hpp"

#include <stdexcept>


unsigned short Bus::drive(BusSource bs, unsigned short r) const {
  switch (bs) {
    case BusSource::READ_R:
      return r;
    case BusSource::LOAD_R:
      return ZERO;
    case BusSource::NONE:
      return ALL_ONES;
    default:
      throw std::logic_error("bus source not emulated yet");
  }
}
