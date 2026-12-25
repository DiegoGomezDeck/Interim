#ifndef Origin_hpp
#define Origin_hpp

#include <string>


class Origin {
private:
  std::string _path;
  std::string _name;
  std::string _site;
  std::string _account;
  std::string _link;

public:
  Origin(const std::string& path, const std::string& name, const std::string& site, const std::string& account, const std::string& link);

  const std::string& path() const;

  const std::string& name() const;

  const std::string& site() const;

  const std::string& account() const;

  const std::string& link() const;

};


#endif
