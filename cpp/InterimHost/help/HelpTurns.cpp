#include "help/HelpTurns.hpp"

#include "SharedConversions.hpp"
#include "help/HelpHTML.hpp"
#include "help/MainSteps.hpp"
#include "help/TextScanner.hpp"


const std::string HelpTurns::STEP         = "  <li data-machine=\"";
const std::string HelpTurns::SENTENCE     = "\" data-turn=\"";
const std::string HelpTurns::SENTENCE_END = "\">";
const std::string HelpTurns::STEPS        = "<ol>\n" + STEP;
const std::string HelpTurns::STEPS_END    = "</ol>";
const std::string HelpTurns::DONE         = "<code class=\"skipped\">";
const std::string HelpTurns::DONE_END     = "</code>";
const std::string HelpTurns::STEPS_TITLE  = "Steps";

HelpTurns::Turn::Turn(size_t turnMachine, const std::string& turnSentence, const std::string& turnSteps) :
  machine(turnMachine),
  sentence(turnSentence),
  steps(turnSteps)
{
}

HelpTurns::HelpTurns(const std::string& fragment, const std::vector<std::string>& labels) :
  _labels(labels),
  _isToldWhole(fragment.find(SENTENCE) == std::string::npos),
  _before(),
  _turns(),
  _after(),
  _done(doneIn(fragment))
{
  if (_isToldWhole) {
    _before = fragment;
    if (_labels.size() == 1) {
      addTheStepsOfTheOnlyAlto(MainSteps(fragment).html());
    }
    return;
  }
  TextScanner scanner(fragment);
  _before = scanner.upTo(STEPS);
  scanner.skip(STEPS);
  TextScanner steps(scanner.through("\n" + STEPS_END) + "\n");
  while (!steps.atEnd()) {
    add(steps.through(STEP));
  }
  while (!scanner.atEnd()) {
    _after += scanner.next();
  }
}

void HelpTurns::addTheStepsOfTheOnlyAlto(const std::string& steps) {
  if (!steps.empty()) {
    _turns.push_back(Turn(0, "", steps));
  }
}

std::string HelpTurns::doneIn(const std::string& fragment) {
  TextScanner scanner(fragment);
  std::string done;
  scanner.through(DONE);
  while (!scanner.atEnd()) {
    done += DONE + scanner.through(DONE_END) + DONE_END;
    scanner.through(DONE);
  }
  return done;
}

void HelpTurns::add(const std::string& step) {
  TextScanner       scanner(step);
  const std::string machine = scanner.upTo("\"");
  if (scanner.skip(SENTENCE)) {
    _turns.push_back(Turn(SharedConversions::toIndex(std::stoi(machine)), scanner.upTo(SENTENCE_END), ""));
  }
  _turns.back().steps += STEP + machine;
  while (!scanner.atEnd()) {
    _turns.back().steps += scanner.next();
  }
}

int HelpTurns::size() const {
  return SharedConversions::toInt(_turns.size());
}

int HelpTurns::machineOf(int turn) const {
  return SharedConversions::toInt(_turns.at(SharedConversions::toIndex(turn)).machine);
}

TurnOrder HelpTurns::order() const {
  std::vector<int> machines;
  for (int turn = 0; turn < size(); turn++) {
    machines.push_back(machineOf(turn));
  }
  return TurnOrder(machines);
}

std::string HelpTurns::titleOf(int turn) const {
  if (_isToldWhole) {
    return STEPS_TITLE;
  }
  return "Turn " + std::to_string(turn + 1) + " of " + std::to_string(size());
}

std::string HelpTurns::room() const {
  if (_isToldWhole) {
    return HelpHTML(_before, _labels).text();
  }
  std::string html = withCommands(_before) + "<ol class=\"turns\">\n";
  for (int turn = 0; turn < size(); turn++) {
    html += "<li>" + buttonOf(turn, "turn", "") + " <span>" + _turns.at(SharedConversions::toIndex(turn)).sentence + "</span></li>\n";
  }
  return html + STEPS_END + HelpHTML(_after, _labels).text();
}

std::string HelpTurns::stepsOf(int turn) const {
  if (_isToldWhole) {
    return withCommands(_turns.at(SharedConversions::toIndex(turn)).steps);
  }
  const std::string steps = "<ol class=\"steps\">\n" + withCommands(_turns.at(SharedConversions::toIndex(turn)).steps) + STEPS_END;
  return turn + 1 == size() ? steps : steps + "\n" + buttonOf(turn + 1, "turn next", "Next: ");
}

std::string HelpTurns::whole() const {
  std::string html = room();
  for (int turn = 0; turn < size(); turn++) {
    html += stepsOf(turn);
  }
  return html;
}

std::string HelpTurns::inTheCards() const {
  if (!_isToldWhole || _labels.size() != 1) {
    return whole();
  }
  return _turns.empty() ? _done : stepsOf(0) + _done;
}

std::string HelpTurns::labelOf(size_t machine) const {
  return machine < _labels.size() ? HelpHTML::escaped(_labels[machine]) : "";
}

std::string HelpTurns::buttonOf(int turn, const std::string& kind, const std::string& prefix) const {
  const size_t machine = _turns.at(SharedConversions::toIndex(turn)).machine;
  return "<button type=\"button\" class=\"" + kind + "\" data-turn=\"" + std::to_string(turn) + "\" data-machine=\"" + std::to_string(machine) + "\">" + prefix + labelOf(machine) + "</button>";
}

std::string HelpTurns::withCommands(const std::string& fragment) const {
  return HelpHTML(fragment, {}).text();
}
