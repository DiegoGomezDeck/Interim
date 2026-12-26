#ifndef RoomJSON_hpp
#define RoomJSON_hpp

#include "Background.hpp"
#include "FlatJSONObject.hpp"
#include "Room.hpp"
#include "RoomMachine.hpp"
#include "Run.hpp"

#include <string>
#include <vector>


class RoomJSON {
private:
  static const std::string NONE;
  static const std::string MACHINES;
  static const std::string ENTRY;
  static const std::string LABEL;
  static const std::string HOST_ADDRESS;
  static const std::string DRIVE_0;
  static const std::string LIST_OF_MACHINES;

  static FlatJSONObject objectOf(const std::string& file, const std::string& json);

  static bool isARun(const FlatJSONObject& room);

  static std::vector<RoomMachine> machines(const std::string& file, const FlatJSONObject& room);

  static bool hasNoMachine(const FlatJSONObject& room);

  static RoomMachine machine(const std::string& file, const FlatJSONObject& machine, int index, const Background& background);

  static std::string placeOfMachine(const std::string& file, int index);

  static std::string runFile(const std::string& file, int index);

  static void refuseSharedHostAddresses(const std::string& file, const std::vector<RoomMachine>& machines);

  static bool shareAHostAddress(const RoomMachine& one, const RoomMachine& other);

public:
  static Room ofRun(const Run& run, const FlatJSONObject& json);

  static Room read(const std::string& file, const std::string& json);

  static std::string nameOfMachine(const std::string& file, const Room& room, int index);

};


#endif
