#ifndef FunctionCheck_hpp
#define FunctionCheck_hpp

#include "Check.hpp"

#include <functional>


class FunctionCheck : public Check {
public:
  using Run = std::function<void(Report& report)>;

private:
  const Run _run;

public:
  explicit FunctionCheck(const Run& run);

  void run(Report& report) override;

};


#endif
