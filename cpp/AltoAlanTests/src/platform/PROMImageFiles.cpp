#include "PROMImageFiles.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


PROMImageFiles::PROMImageFiles(const std::string& folder) :
  _folder(folder),
  _images()
{
}

const std::vector<unsigned char>& PROMImageFiles::image(const std::string& prom) const {
  const std::map<std::string, std::vector<unsigned char>>::const_iterator found = _images.find(prom);
  if (found != _images.end()) {
    return found->second;
  }
  const std::string path = _folder + "/" + prom;
  std::ifstream     file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no PROM image file " + path);
  }
  const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  return _images[prom] = bytes;
}

int PROMImageFiles::size(const std::string& prom) const {
  return (int) image(prom).size();
}

unsigned int PROMImageFiles::read(const std::string& prom, int address) const {
  return image(prom).at((size_t) address);
}
