#ifndef TestRuns_hpp
#define TestRuns_hpp

#include "Background.hpp"
#include "Run.hpp"
#include "RunCommand.hpp"

#include <vector>


class TestRuns {
public:
  static Run blank() {
    return commanding({});
  }

  static Run commanding(const std::vector<RunCommand>& commands) {
    return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, false, false, "", commands, {}, Background::none(), Run::AUTO_AND_BUTTON);
  }

  static Run on(const Background& background) {
    return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, false, false, "", {}, {}, background, Run::AUTO_AND_BUTTON);
  }

};


#endif
