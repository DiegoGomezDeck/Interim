#ifndef Report_hpp
#define Report_hpp

#include <functional>
#include <string>


class Report {
public:
  using Write = std::function<void(const std::string& line)>;

private:
  const Write _write;
  int         _failures;

public:
  explicit Report(const Write& write);

  void check(const std::string& name, bool ok, const std::string& got);

  void log(const std::string& line);

  int failures() const;

};


#endif
