#include "MicrocodeError.hpp"


MicrocodeError::MicrocodeError(int line, const std::string& reason) :
  MicrocodeError("line " + std::to_string(line), reason)
{
}

MicrocodeError::MicrocodeError(const std::string& place, const std::string& reason) :
  std::runtime_error(place + ": " + reason)
{
}
