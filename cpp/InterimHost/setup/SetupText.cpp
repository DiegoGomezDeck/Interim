#include "SetupText.hpp"

#include "SetupSetting.hpp"
#include "SharedConversions.hpp"

#include <vector>


const std::string SetupText::SNAPSHOT = "snapshot";
const std::string SetupText::DEMO     = "demo";

SetupText::SetupText(const std::string& proposer) :
  _proposer(proposer)
{
}

SetupText SetupText::ofASnapshot() {
  return SetupText(SNAPSHOT);
}

SetupText SetupText::ofADemo() {
  return SetupText(DEMO);
}

std::string SetupText::capitalized(const std::string& word) {
  return word == SNAPSHOT ? "Snapshot" : "Demo";
}

std::string SetupText::title() {
  return "Setup";
}

std::string SetupText::lookAndSound() {
  return "Look and sound";
}

std::string SetupText::nothingRuns() {
  return "Nothing runs until START.";
}

std::string SetupText::start() {
  return "START";
}

std::string SetupText::done() {
  return "Done";
}

std::string SetupText::skip() {
  return "Skip Setup next time";
}

std::string SetupText::aboutSkipping(bool choosesAStart) {
  return choosesAStart ? "The room runs as soon as you choose a start" : "This demo starts at once";
}

std::string SetupText::wordLabel(const std::string& word) {
  const std::vector<std::string> words  = { SetupSetting::ON, SetupSetting::OFF, "screen", "keyboard", "whole", "room", "black", "gray", "white", "beige", "dither", "none" };
  const std::vector<std::string> labels = { "on", "off", "Screen", "With keyboard", "Whole Alto", "Original", "Black", "Gray", "White", "Beige", "Dither", "None" };
  for (int index = 0; index < SharedConversions::toInt(words.size()); index++) {
    if (words[SharedConversions::toIndex(index)] == word) {
      return labels[SharedConversions::toIndex(index)];
    }
  }
  return word;
}

std::string SetupText::origin(SetupOrigin origin) const {
  if (origin == SetupOrigin::YOURS) {
    return "Yours";
  }
  if (origin == SetupOrigin::PROPOSED) {
    return "As this " + _proposer + " proposes";
  }
  return origin == SetupOrigin::LAST_DEMO ? "As in your last demo" : "";
}

std::string SetupText::comesWith() const {
  return "This " + _proposer + " comes with ";
}

std::string SetupText::differences(int differences) const {
  return differences == 1 ? "1 setting that is not yours" : std::to_string(differences) + " settings that are not yours";
}

std::string SetupText::yoursAreKept() const {
  return "Yours are kept unless you take them.";
}

std::string SetupText::take() const {
  return "Use the " + _proposer + "’s";
}

std::string SetupText::takeYoursBack() {
  return "Back to yours";
}

std::string SetupText::proposed(const RoomSetup& setup, const std::string& setting) const {
  return setup.differs(setting) ? capitalized(_proposer) + ": " + wordLabel(setup.proposal().word(setting)) : "";
}

std::string SetupText::staysOff() const {
  return "Off, as in your last demo. This one proposes it on.";
}
