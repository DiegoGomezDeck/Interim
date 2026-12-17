#ifndef PROMImages_hpp
#define PROMImages_hpp

#include <string>


class PROMImages {
public:
  virtual ~PROMImages() {
  }

  virtual int size(const std::string& prom) const = 0;

  virtual unsigned int read(const std::string& prom, int address) const = 0;

};


#endif
