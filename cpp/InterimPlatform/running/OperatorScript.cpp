#include "OperatorScript.hpp"

#include "AwaitStep.hpp"
#include "PictureStep.hpp"
#include "RunStep.hpp"
#include "SaveStep.hpp"
#include "SnapshotStep.hpp"
#include "TypeStep.hpp"

#include <regex>
#include <sstream>
#include <stdexcept>


static const std::regex RUN("run ([0-9]+)");
static const std::regex TYPE("type ([0-9]+) (.+)");
static const std::regex SAVE("save ([0-9]+) (.+)");
static const std::regex SNAPSHOT("snapshot (.+)");
static const std::regex PICTURE("picture ([0-9]+) (.+)");
static const std::regex AWAIT("await ([0-9]+) ([0-9]+) (.+)");
static const std::regex RETURN(R"(\\r)");

OperatorScript::OperatorScript(const std::string& text) :
  _steps()
{
  std::istringstream lines(text);
  std::string        line;
  for (int number = 1; std::getline(lines, line); number++) {
    if (!line.empty()) {
      std::unique_ptr<OperatorStep> step = stepOf(line);
      if (step == nullptr) {
        throw std::invalid_argument("line " + std::to_string(number) + " of the operator script, \"" + line + "\", is no run, type, save, snapshot, picture or await");
      }
      _steps.push_back(std::move(step));
    }
  }
}

std::unique_ptr<OperatorStep> OperatorScript::stepOf(const std::string& line) {
  std::smatch part;
  if (std::regex_match(line, part, RUN)) {
    return std::make_unique<RunStep>(std::stoll(part[1]));
  }
  if (std::regex_match(line, part, TYPE)) {
    return std::make_unique<TypeStep>(std::stoi(part[1]), typedText(part[2]));
  }
  if (std::regex_match(line, part, SAVE)) {
    return std::make_unique<SaveStep>(std::stoi(part[1]), part[2]);
  }
  if (std::regex_match(line, part, SNAPSHOT)) {
    return std::make_unique<SnapshotStep>(part[1]);
  }
  if (std::regex_match(line, part, PICTURE)) {
    return std::make_unique<PictureStep>(std::stoi(part[1]), part[2]);
  }
  if (std::regex_match(line, part, AWAIT)) {
    return std::make_unique<AwaitStep>(std::stoi(part[1]), std::stoll(part[2]), part[3]);
  }
  return nullptr;
}

std::string OperatorScript::typedText(const std::string& text) {
  return std::regex_replace(text, RETURN, "\r");
}

long long OperatorScript::cycles() const {
  long long cycles = 0;
  for (const std::unique_ptr<OperatorStep>& step : _steps) {
    cycles += step->cycles();
  }
  return cycles;
}

void OperatorScript::performOn(OperatedRoom* room) const {
  for (const std::unique_ptr<OperatorStep>& step : _steps) {
    step->performOn(room);
  }
}
