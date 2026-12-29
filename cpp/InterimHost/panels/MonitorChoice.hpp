#ifndef MonitorChoice_hpp
#define MonitorChoice_hpp

#include "panels/PageSize.hpp"

#include <string>
#include <vector>


class MonitorChoice {
private:
  static const std::vector<MonitorChoice> ALL;

  std::string _name;
  std::string _detail;
  int         _quarterTurns;
  bool        _isMirror;

  MonitorChoice(const std::string& name, const std::string& detail, int quarterTurns, bool isMirror);

public:
  static const std::vector<MonitorChoice>& all();

  MonitorChoice();

  const std::string& name() const;

  const std::string& detail() const;

  bool isMirror() const;

  int quarterTurns() const;

  PageSize pageOn(const PageSize& monitor) const;

  bool operator==(const MonitorChoice& other) const;

};


#endif
