#ifndef RequestLog_hpp
#define RequestLog_hpp

#include "JSON.hpp"

#include <string>
#include <vector>


class RequestLog {
private:
  static const std::string HOOKS_PATH;

  std::vector<std::string> _sent;

  static std::string pathOf(const std::string& url);

public:
  void add(const JSON& performanceEntries);

  std::vector<std::string> paths(const std::vector<std::string>& served) const;

};


#endif
