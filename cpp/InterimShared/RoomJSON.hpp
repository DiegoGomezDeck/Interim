#ifndef RoomJSON_hpp
#define RoomJSON_hpp

#include "FlatJSONObject.hpp"
#include "PlannedMachine.hpp"
#include "RoomPlan.hpp"

#include <string>
#include <vector>


class RoomJSON {
private:
  static const std::string NONE;
  static const std::string MACHINES;
  static const std::string RUN;
  static const std::string LABEL;
  static const std::string HOST_ADDRESS;
  static const std::string HELP;
  static const std::string LIST_OF_MACHINES;

  static FlatJSONObject objectOf(const std::string& file, const std::string& json);

  static std::vector<PlannedMachine> machines(const std::string& file, const FlatJSONObject& room);

  static bool hasNoMachine(const FlatJSONObject& room);

  static PlannedMachine machine(const std::string& file, const FlatJSONObject& machine, int index);

  static PlannedMachine placed(const std::string& file, const FlatJSONObject& machine, int index);

  static PlannedMachine withHelp(const PlannedMachine& planned, const std::string& file, const FlatJSONObject& machine, int index);

  static PlannedMachine withCommands(const PlannedMachine& planned, const std::string& file, const FlatJSONObject& machine, int index);

  static bool isText(const FlatJSONObject& object, const std::string& key);

  static std::string machineOf(int index);

  static int hostAddress(const std::string& file, const FlatJSONObject& machine, int index);

public:
  static RoomPlan read(const std::string& file, const std::string& json);

};


#endif
