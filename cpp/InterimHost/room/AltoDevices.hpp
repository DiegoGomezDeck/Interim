#ifndef AltoDevices_hpp
#define AltoDevices_hpp

#include "Run.hpp"
#include "room/AltoDevice.hpp"

#include <string>
#include <vector>


class AltoDevices {
private:
  static bool endsWith(const std::string& model, const std::string& pack);

  static std::string nameOf(const std::string& pack);

  static AltoDevice diabloWith(const std::string& pack, DeviceKind kind);

  static AltoDevice tridentWith(const std::string& pack, int drive);

public:
  static std::vector<AltoDevice> of(const Run& run);

};


#endif
