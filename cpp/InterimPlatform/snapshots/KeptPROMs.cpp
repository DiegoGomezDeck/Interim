#include "KeptPROMs.hpp"


KeptPROMs::KeptPROMs(const AltoSystem& system, const PROMImages& images) :
  _images()
{
  for (int prom = 0; prom < system.proms(); prom++) {
    keep(system.prom(prom), images);
  }
  keep(system.dispatchPROMChip().prom(), images);
}

KeptPROMs::KeptPROMs(const std::vector<unsigned char>& bytes) :
  _images(bytes)
{
}

void KeptPROMs::keep(const std::string& prom, const PROMImages& images) {
  std::vector<unsigned char> image;
  for (int address = 0; address < images.size(prom); address++) {
    image.push_back((unsigned char) images.read(prom, address));
  }
  _images.add(prom, image);
}

int KeptPROMs::size(const std::string& prom) const {
  return (int) _images.at(prom).size();
}

unsigned int KeptPROMs::read(const std::string& prom, int address) const {
  return _images.at(prom).at((size_t) address);
}

std::vector<unsigned char> KeptPROMs::bytes() const {
  return _images.bytes();
}
