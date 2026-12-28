#ifndef NamedSnapshot_hpp
#define NamedSnapshot_hpp

#include <string>


class NamedSnapshot {
private:
  std::string _label;
  std::string _name;
  std::string _file;
  std::string _help;

public:
  NamedSnapshot(const std::string& label, const std::string& name, const std::string& file, const std::string& help);

  explicit NamedSnapshot(const NamedSnapshot& other);

  const std::string& label() const;

  const std::string& name() const;

  const std::string& file() const;

  const std::string& help() const;

  std::string fileIn(const std::string& restricted) const;

};


#endif
