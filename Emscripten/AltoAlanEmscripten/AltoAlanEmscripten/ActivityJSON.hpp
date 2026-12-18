#ifndef ActivityJSON_hpp
#define ActivityJSON_hpp

#include "AltoIIActivity.hpp"
#include "DiabloLights.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"

#include <string>


class ActivityJSON {
private:
  static std::string boolean(bool value);

  static std::string text(const std::string& value);

  static std::string title(Task task);

  static bool isNamed(Task task);

  static std::string task(const AltoIIActivity& activity, Task task);

  static std::string tasks(const AltoIIActivity& activity);

  static std::string drive(const std::string& name, const DiabloLights& lights);

public:
  static std::string of(const AltoIIActivity& activity, bool halted);

};


#endif
