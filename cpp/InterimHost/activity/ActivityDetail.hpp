#ifndef ActivityDetail_hpp
#define ActivityDetail_hpp

#include <string>


class ActivityDetail {
private:
  std::string _name;
  std::string _value;

public:
  ActivityDetail(const std::string& name, const std::string& value);

  const std::string& name() const;

  const std::string& value() const;

  bool operator==(const ActivityDetail& other) const;

};


#endif
