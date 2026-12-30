#include "MicrocodeError.hpp"


MicrocodeError::MicrocodeError(int line, const std::string& reason) :
  std::runtime_error("line " + std::to_string(line) + ": " + reason)
{
}
