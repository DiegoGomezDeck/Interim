#ifndef MuNames_hpp
#define MuNames_hpp

#include <set>
#include <string>
#include <vector>


class MuNames {
private:
  std::vector<std::string> _inOrder;
  std::set<std::string>    _known;

public:
  MuNames();

  void add(const std::string& name);

  void add(const std::vector<std::string>& names);

  const std::vector<std::string>& inOrder() const;

};


#endif
