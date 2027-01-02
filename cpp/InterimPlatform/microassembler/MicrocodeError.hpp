#ifndef MicrocodeError_hpp
#define MicrocodeError_hpp

#include <stdexcept>
#include <string>


class MicrocodeError : public std::runtime_error {
public:
  MicrocodeError(int line, const std::string& reason);

  MicrocodeError(const std::string& place, const std::string& reason);

};


#endif
