#ifndef TopicsJSON_hpp
#define TopicsJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>
#include <vector>


class TopicsJSON {
private:
  static const std::string TOPICS;

  static bool isEmptyList(const FlatJSONObject& object);

public:
  static std::vector<std::string> read(const std::string& owner, const FlatJSONObject& object);

};


#endif
