#include "help/StepsLeft.hpp"

#include "TextPrefix.hpp"


const std::string StepsLeft::SKIPPED         = "\n  <li data-skipped=\"";
const std::string StepsLeft::ONLY            = "\n  <li data-only=\"";
const std::string StepsLeft::STEP            = "\n  <li";
const std::string StepsLeft::STEP_END        = "\n  </li>";
const std::string StepsLeft::STEPS_END       = "\n</ol>";
const std::string StepsLeft::TURN            = " data-turn=\"";
const std::string StepsLeft::TURN_LEFT       = " data-turn-left=\"";
const std::string StepsLeft::NO_STEPS        = "<ol>";
const std::string StepsLeft::COMMAND         = "<code class=\"type\">";
const std::string StepsLeft::SKIPPED_COMMAND = "<code class=\"skipped\">";
const std::string StepsLeft::SKIPPED_STEPS   = "<details class=\"skipped\"><summary>The other steps of the demo</summary>\n<ol>";
const std::string StepsLeft::WHOLE_HELP      = "<details class=\"skipped\"><summary>How to do it from scratch</summary>\n";
const std::string StepsLeft::FOLD_END        = "\n</details>";
const std::string StepsLeft::EXTENSION       = ".snapshot";

StepsLeft::StepsLeft(const std::string& fragment, const std::string& snapshotFile) :
  _snapshot(nameOf(snapshotFile)),
  _isKnown(isKnown(fragment, _snapshot)),
  _scanner(fragment),
  _isInTheSteps(false),
  _html(),
  _skipped()
{
}

std::string StepsLeft::fragment() {
  while (!_scanner.atEnd()) {
    addNext();
  }
  return _snapshot.empty() || _isKnown ? _html : WHOLE_HELP + _html + FOLD_END;
}

void StepsLeft::addNext() {
  if (_scanner.skip(SKIPPED)) {
    addUnlessSkipped();
  }
  else if (_scanner.skip(ONLY)) {
    addIfOfThisStart();
  }
  else if (_scanner.skip(TURN_LEFT)) {
    addTurnOfThisStart();
  }
  else if (_isInTheSteps && _scanner.skip(STEPS_END)) {
    addEndOfTheSteps();
  }
  else {
    _html += _scanner.next();
  }
}

void StepsLeft::addUnlessSkipped() {
  const bool        isSkipped = isOfThisStart(_scanner.through("\""));
  const std::string step      = takeStep();
  if (isSkipped) {
    _skipped += onlyToRead(step);
  }
  else {
    _html += step;
  }
}

void StepsLeft::addIfOfThisStart() {
  const bool        isLeft = isOfThisStart(_scanner.through("\""));
  const std::string step   = takeStep();
  _html += isLeft ? step : "";
}

void StepsLeft::addEndOfTheSteps() {
  _isInTheSteps = false;
  if (_skipped.empty()) {
    _html += STEPS_END;
    return;
  }
  closeTheStepsLeft();
  _html += SKIPPED_STEPS + _skipped + STEPS_END + FOLD_END;
}

void StepsLeft::closeTheStepsLeft() {
  const std::size_t noSteps = _html.rfind(NO_STEPS);
  if (noSteps != std::string::npos && noSteps + NO_STEPS.size() == _html.size()) {
    _html = _html.substr(0, noSteps);
  }
  else {
    _html += STEPS_END + "\n";
  }
}

void StepsLeft::addTurnOfThisStart() {
  const std::string turn = _scanner.through("\"");
  _html += _isKnown ? TURN + turn + "\"" : "";
}

std::string StepsLeft::takeStep() {
  _isInTheSteps = true;
  return STEP + _scanner.through(STEP_END) + STEP_END;
}

bool StepsLeft::isOfThisStart(const std::string& snapshots) const {
  return _isKnown && lists(snapshots, _snapshot);
}

std::string StepsLeft::nameOf(const std::string& snapshotFile) {
  const std::string name = snapshotFile.substr(snapshotFile.rfind('/') + 1);
  return TextPrefix::upTo(name, name.rfind(EXTENSION));
}

bool StepsLeft::isKnown(const std::string& fragment, const std::string& snapshot) {
  TextScanner scanner(fragment);
  scanner.through(SKIPPED);
  while (!scanner.atEnd()) {
    if (!snapshot.empty() && lists(scanner.upTo("\""), snapshot)) {
      return true;
    }
    scanner.through(SKIPPED);
  }
  return false;
}

bool StepsLeft::lists(const std::string& snapshots, const std::string& snapshot) {
  return (" " + snapshots + " ").find(" " + snapshot + " ") != std::string::npos;
}

std::string StepsLeft::onlyToRead(const std::string& step) {
  TextScanner scanner(step);
  std::string text;
  while (!scanner.atEnd()) {
    if (scanner.skip(COMMAND)) {
      text += SKIPPED_COMMAND;
    }
    else if (scanner.skip(TURN)) {
      scanner.through("\"");
    }
    else {
      text += scanner.next();
    }
  }
  return text;
}
