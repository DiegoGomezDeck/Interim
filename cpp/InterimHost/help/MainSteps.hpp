#ifndef MainSteps_hpp
#define MainSteps_hpp

#include "help/TextScanner.hpp"

#include <string>


class MainSteps {
private:
  static const std::string FOLD;
  static const std::string FOLD_END;
  static const std::string STEPS;
  static const std::string STEPS_END;

  const std::string _html;

  static std::string firstUnfoldedIn(TextScanner scanner);

public:
  explicit MainSteps(const std::string& fragment);

  const std::string& html() const;

};


#endif
