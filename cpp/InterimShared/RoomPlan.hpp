#ifndef RoomPlan_hpp
#define RoomPlan_hpp

#include "PlannedMachine.hpp"

#include <string>
#include <vector>


class RoomPlan {
private:
  const std::string                 _file;
  const std::string                 _name;
  const std::string                 _description;
  const std::vector<PlannedMachine> _machines;

public:
  RoomPlan(const std::string& file, const std::string& name, const std::string& description, const std::vector<PlannedMachine>& machines);

  const std::string& file() const;

  const std::string& name() const;

  const std::string& description() const;

  int size() const;

  const PlannedMachine& machine(int index) const;

};


#endif
