#ifndef ActivityText_hpp
#define ActivityText_hpp

#include "AltoIIActivity.hpp"
#include "DiabloLights.hpp"
#include "InfoLine.hpp"
#include "microcode/Task.hpp"

#include <string>
#include <vector>


class ActivityText {
private:
  static const int TASKS_PER_LINE = 4;

  static InfoLine plain(InfoStyle style, const std::string& text);

  static std::vector<std::string> tasks(const AltoIIActivity& activity);

  static void addTasks(std::vector<InfoLine>* lines, const AltoIIActivity& activity);

  static std::string name(Task task);

  static std::string pcs(const AltoIIActivity& activity);

  static std::string grouped(int number);

  static std::string light(const std::string& name, bool lit);

  static std::string place(const DiabloLights& lights);

public:
  static std::string drive(const std::string& name, const DiabloLights& lights);

  static std::vector<InfoLine> of(const AltoIIActivity& activity, bool halted);

};


#endif
