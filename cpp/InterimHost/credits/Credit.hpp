#ifndef Credit_hpp
#define Credit_hpp

#include <string>


class Credit {
private:
  std::string _name;
  std::string _contribution;
  std::string _link;

public:
  Credit(const std::string& name, const std::string& contribution, const std::string& link);

  const std::string& name() const;

  const std::string& contribution() const;

  const std::string& link() const;

};


#endif
