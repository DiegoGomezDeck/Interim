#ifndef ActivityGroup_hpp
#define ActivityGroup_hpp

#include <string>


class ActivityGroup {
private:
  std::string _name;
  int         _percent;

public:
  ActivityGroup(const std::string& name, int percent);

  const std::string& name() const;

  int percent() const;

  bool operator==(const ActivityGroup& other) const;

};


#endif
