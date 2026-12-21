#ifndef ActivityText_hpp
#define ActivityText_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/TridentLights.hpp"
#include "microcode/Task.hpp"
#include "panels/InfoLine.hpp"

#include <string>
#include <vector>


class ActivityText {
private:
  static const int TASKS_PER_LINE = 4;

  static InfoLine plain(InfoStyle style, const std::string& text);

  static std::vector<std::string> tasks(const AltoHardwareActivity& activity);

  static void addTasks(std::vector<InfoLine>* lines, const AltoHardwareActivity& activity);

  static std::string name(Task task);

  static InfoLine pcs(const AltoHardwareActivity& activity);

  static std::string grouped(int number, size_t digitsWide);

  static std::string rightAligned(const std::string& digits, size_t digitsWide);

  static std::string place(const DiabloLights& lights);

  static void addTridents(std::vector<InfoLine>* lines, const AltoHardwareActivity& activity);

public:
  static InfoLine drive(const std::string& name, const DiabloLights& lights);

  static InfoLine trident(const std::string& name, const TridentLights& lights);

  static std::vector<InfoLine> of(const AltoHardwareActivity& activity, bool halted);

};


#endif
