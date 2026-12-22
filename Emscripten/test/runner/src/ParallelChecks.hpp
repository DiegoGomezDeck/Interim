#ifndef ParallelChecks_hpp
#define ParallelChecks_hpp

#include "Check.hpp"

#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>


class ParallelChecks {
public:
  using Write = std::function<void(const std::string& line)>;

private:
  struct Output {
    std::vector<std::string> lines;
    bool                     ended = false;
  };

  const int   _concurrency;
  const Write _write;

  static std::vector<size_t> startOrder(const std::vector<Check*>& checks, const std::vector<Check*>& first);

  static void runToTheEnd(Check& check, Report& report);

public:
  ParallelChecks(int concurrency, const Write& write);

  int run(const std::vector<Check*>& checks, const std::vector<Check*>& first = {});

};


#endif
