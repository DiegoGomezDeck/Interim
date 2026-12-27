#ifndef ActivityDrive_hpp
#define ActivityDrive_hpp

#include "panels/MarkedRun.hpp"

#include <string>
#include <vector>


class ActivityDrive {
private:
  std::string            _name;
  std::vector<MarkedRun> _lamps;
  std::string            _place;

public:
  ActivityDrive(const std::string& name, const std::vector<MarkedRun>& lamps, const std::string& place);

  const std::string& name() const;

  const std::vector<MarkedRun>& lamps() const;

  const std::string& place() const;

  bool operator==(const ActivityDrive& other) const;

};


#endif
