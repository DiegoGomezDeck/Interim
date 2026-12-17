#ifndef PROMImagesFake_hpp
#define PROMImagesFake_hpp

#include "cpu/PROMImages.hpp"

#include <map>
#include <string>
#include <vector>


class PROMImagesFake : public PROMImages {
private:
  std::map<std::string, std::vector<unsigned int>> _proms;

public:
  PROMImagesFake() :
  _proms()
  {
  }

  void erase(const std::string& prom, int size) {
    _proms[prom] = std::vector<unsigned int>((size_t) size, 0u);
  }

  void store(const std::string& prom, int address, unsigned int data) {
    _proms[prom].at((size_t) address) = data;
  }

  int size(const std::string& prom) const override {
    return (int) _proms.at(prom).size();
  }

  unsigned int read(const std::string& prom, int address) const override {
    return _proms.at(prom).at((size_t) address);
  }
};


#endif
