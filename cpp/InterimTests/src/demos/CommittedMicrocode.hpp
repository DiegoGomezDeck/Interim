#ifndef CommittedMicrocode_hpp
#define CommittedMicrocode_hpp

#include <string>


class CommittedMicrocode {
public:
  static std::string source(const std::string& name);

  static std::string romFolder(const std::string& name);

};


#endif
