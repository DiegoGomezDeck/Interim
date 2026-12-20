#include "session/HostAddressProposal.hpp"

#include "HostAddress.hpp"
#include "system/AltoHardware.hpp"
#include "words/Octal.hpp"


std::string HostAddressProposal::of(const Run& run, RandomSource* random) {
  if (run.hostAddress() != AltoHardware::DEFAULT_HOST_ADDRESS) {
    return Octal::text(run.hostAddress());
  }
  return Octal::text(HostAddress::FIRST + random->below(HostAddress::LAST - HostAddress::FIRST + 1));
}
