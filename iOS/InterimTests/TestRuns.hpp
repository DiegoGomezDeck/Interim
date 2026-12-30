#ifndef TestRuns_hpp
#define TestRuns_hpp

#include "Background.hpp"
#include "Run.hpp"
#include "RunCommand.hpp"

#include <string>
#include <vector>


class TestRuns {
public:
  static Run blank() {
    return commanding({});
  }

  static Run commanding(const std::vector<RunCommand>& commands) {
    return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, commands, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
  }

  static Run printing() {
    return Run("spruce-print.json", "Printer", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, true, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
  }

  static Run printingOnHyType() {
    return Run("gypsy.json", "Gypsy", "", "", "", "Alto I", "1K", 042, "none", "", "", false, false, "hytype", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
  }

  static Run powered(const std::string& power) {
    return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), power, "");
  }

  static Run on(const Background& background) {
    return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, background, Run::AUTO_AND_BUTTON, "");
  }

};


#endif
