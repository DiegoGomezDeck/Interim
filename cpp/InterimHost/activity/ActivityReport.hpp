#ifndef ActivityReport_hpp
#define ActivityReport_hpp

#include "activity/ActivityDetail.hpp"
#include "activity/ActivityDrive.hpp"
#include "activity/ActivityGroup.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/TridentLights.hpp"
#include "microcode/Task.hpp"

#include <string>
#include <vector>


class ActivityReport {
private:
  static const std::vector<Task> GROUPS;
  static const int               THOUSAND = 1000;

  std::vector<ActivityGroup>  _groups;
  std::vector<ActivityDrive>  _drives;
  std::string                 _ether;
  std::vector<ActivityDetail> _details;

  static std::vector<ActivityGroup> groupsOf(const AltoHardwareActivity& activity);

  static int percentOf(const std::string& group, const AltoHardwareActivity& activity);

  static std::vector<ActivityDrive> drivesOf(const AltoHardwareActivity& activity);

  static std::vector<ActivityDetail> detailsOf(const AltoHardwareActivity& activity);

  static std::string grouped(int number);

public:
  static ActivityDrive diablo(const std::string& name, const DiabloLights& lights);

  static ActivityDrive trident(const std::string& name, const TridentLights& lights);

  explicit ActivityReport(const AltoHardwareActivity& activity);

  const std::vector<ActivityGroup>& groups() const;

  const std::vector<ActivityDrive>& drives() const;

  const std::string& ether() const;

  const std::vector<ActivityDetail>& details() const;

  bool operator==(const ActivityReport& other) const;

};


#endif
