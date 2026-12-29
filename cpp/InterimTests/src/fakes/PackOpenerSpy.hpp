#ifndef PackOpenerSpy_hpp
#define PackOpenerSpy_hpp

#include "disk/PackGeometry.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "session/PackOpener.hpp"

#include <string>
#include <vector>


class PackOpenerSpy : public PackOpener {
private:
  DiskPackFake    _diablo;
  TridentPackFake _t80;
  TridentPackFake _t300;

  TridentPackFake* tridentOf(const PackGeometry& geometry) {
    return geometry.heads() == PackGeometry::T80.heads() ? &_t80 : &_t300;
  }

public:
  std::vector<std::string> opened;

  PackOpenerSpy() :
    _diablo(),
    _t80(PackGeometry::T80),
    _t300(PackGeometry::T300),
    opened()
  {
  }

  DiskPack* diabloPack(const std::string& path) override {
    opened.push_back("Diablo " + path);
    return &_diablo;
  }

  DiskPack* tridentPack(const std::string& path, const PackGeometry& geometry) override {
    opened.push_back("Trident " + path + " of " + std::to_string(geometry.heads()) + " heads");
    return tridentOf(geometry);
  }

  DiskPack* blankTridentPack(const PackGeometry& geometry) override {
    opened.push_back("blank Trident of " + std::to_string(geometry.heads()) + " heads");
    return tridentOf(geometry);
  }

};


#endif
