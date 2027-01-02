#ifndef CardLabelJSON_hpp
#define CardLabelJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>


class CardLabelJSON {
public:
  static std::string read(const std::string& owner, const FlatJSONObject& object);

};


#endif
