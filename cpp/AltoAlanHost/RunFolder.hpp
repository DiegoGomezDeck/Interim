#ifndef RunFolder_hpp
#define RunFolder_hpp

#include <string>
#include <vector>


class RunFolder {
public:
  virtual ~RunFolder() {
  }

  virtual std::vector<std::string> fileNames() const = 0;

  virtual std::string text(const std::string& fileName) const = 0;

};


#endif
