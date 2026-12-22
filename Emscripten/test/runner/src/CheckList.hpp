#ifndef CheckList_hpp
#define CheckList_hpp

#include "Check.hpp"
#include "FunctionCheck.hpp"

#include <memory>
#include <vector>


class CheckList {
private:
  std::vector<std::unique_ptr<Check>> _checks;

public:
  Check* add(const FunctionCheck::Run& run);

  std::vector<Check*> all() const;

};


#endif
