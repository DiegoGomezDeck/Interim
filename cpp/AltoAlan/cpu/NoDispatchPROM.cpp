#include "NoDispatchPROM.hpp"

#include <stdexcept>


int NoDispatchPROM::read(int address) const {
  throw std::logic_error("no dispatch PROM: ACSOURCE and IDISP need ACSOURCE.NEW or ACSOURCE.OLD");
}
