#ifndef NamedSnapshotsJSON_hpp
#define NamedSnapshotsJSON_hpp

#include "FlatJSONObject.hpp"
#include "NamedSnapshot.hpp"

#include <string>
#include <vector>


class NamedSnapshotsJSON {
private:
  static const std::string NONE;
  static const std::string SNAPSHOTS;
  static const std::string LABEL;
  static const std::string NAME;
  static const std::string FILE_PATH;
  static const std::string HELP;

  static NamedSnapshot snapshot(const std::string& owner, const FlatJSONObject& snapshot, int index);

public:
  static std::vector<NamedSnapshot> read(const std::string& owner, const FlatJSONObject& object);

};


#endif
