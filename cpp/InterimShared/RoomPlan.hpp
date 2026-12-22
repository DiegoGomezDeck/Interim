#ifndef RoomPlan_hpp
#define RoomPlan_hpp

#include "Background.hpp"
#include "PlannedMachine.hpp"

#include <string>
#include <vector>


class RoomPlan {
private:
  const std::string                 _file;
  const std::string                 _name;
  const std::string                 _description;
  const std::string                 _help;
  const std::string                 _screenshot;
  const std::vector<PlannedMachine> _machines;
  const Background                  _background;

public:
  RoomPlan(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
           const std::vector<PlannedMachine>& machines, const Background& background);

  const std::string& file() const;

  const std::string& name() const;

  const std::string& description() const;

  const std::string& help() const;

  const std::string& screenshot() const;

  int size() const;

  const PlannedMachine& machine(int index) const;

  const Background& background() const;

};


#endif
