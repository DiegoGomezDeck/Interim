#include "help/MainSteps.hpp"


const std::string MainSteps::FOLD      = "<details";
const std::string MainSteps::FOLD_END  = "</details>";
const std::string MainSteps::STEPS     = "<ol>";
const std::string MainSteps::STEPS_END = "\n</ol>";

MainSteps::MainSteps(const std::string& fragment) :
  _html(firstUnfoldedIn(TextScanner(fragment)))
{
}

std::string MainSteps::firstUnfoldedIn(TextScanner scanner) {
  int folds = 0;
  while (!scanner.atEnd()) {
    if (scanner.skip(FOLD)) {
      folds++;
    }
    else if (scanner.skip(FOLD_END)) {
      folds--;
    }
    else if (folds == 0 && scanner.skip(STEPS)) {
      return STEPS + scanner.upTo(STEPS_END) + STEPS_END;
    }
    else {
      scanner.next();
    }
  }
  return "";
}

const std::string& MainSteps::html() const {
  return _html;
}
