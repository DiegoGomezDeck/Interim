#include "InfoText.hpp"

#include "HostAddress.hpp"
#include "credits/Origins.hpp"
#include "panels/MarkedText.hpp"


static const std::string NONE         = "none";
static const std::string AUDIO_DAC    = "audio DAC";
static const std::string LOUDSPEAKER  = "loudspeaker on the utility port";
static const std::string DOVER        = "Dover laser printer, with its Orbit board";
static const std::string HYTYPE       = "HyType daisy wheel printer on the utility port";
static const std::string HOST_ADDRESS = "host address ";
static const std::string AND_ANOTHER  = ", ";

std::vector<InfoLine> InfoText::of(const Room& room) {
  std::vector<InfoLine> lines;
  addMarked(&lines, InfoStyle::DESCRIPTION, room.description());
  addCredit(&lines, room.background().credit());
  addOrigins(&lines, Origins::of(room));
  return lines;
}

std::vector<InfoLine> InfoText::ofTheOnlyAlto(const Run& run) {
  std::vector<InfoLine> lines;
  addMachine(&lines, run);
  return lines;
}

std::vector<InfoLine> InfoText::ofAltoOfARoom(const Run& run) {
  std::vector<InfoLine> lines;
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMarked(&lines, InfoStyle::HELP, run.help());
  addMachine(&lines, run);
  return lines;
}

std::vector<InfoLine> InfoText::ofAltoOfARoomFromASnapshot(const Run& run) {
  std::vector<InfoLine> lines;
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMachine(&lines, run);
  return lines;
}

void InfoText::addMachine(std::vector<InfoLine>* lines, const Run& run) {
  lines->push_back(field("Model", model(run)));
  for (const InfoLine& device : devices(run)) {
    lines->push_back(device);
  }
  lines->push_back(field("Drive 0", packIn(run.drive0())));
  lines->push_back(field("Drive 1", packIn(run.drive1())));
}

std::vector<InfoLine> InfoText::devices(const Run& run) {
  std::vector<InfoLine> devices;
  devices.push_back(field("Sound", present(run.playsAudioDAC(), AUDIO_DAC, run.hasLoudspeaker(), LOUDSPEAKER)));
  devices.push_back(field("Printer", present(run.printsOnDover(), DOVER, run.printsOnHyType(), HYTYPE)));
  devices.push_back(field("Ethernet", HOST_ADDRESS + HostAddress::textOf(run.hostAddress())));
  addTridents(&devices, run.tridents());
  return devices;
}

void InfoText::addTridents(std::vector<InfoLine>* devices, const std::vector<std::string>& tridents) {
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    if (!tridents[drive].empty()) {
      devices->push_back(field("Trident " + std::to_string(drive), packIn(tridents[drive])));
    }
  }
}

std::string InfoText::present(bool hasOne, const std::string& one, bool hasOther, const std::string& other) {
  if (hasOne && hasOther) {
    return one + AND_ANOTHER + other;
  }
  if (hasOne) {
    return one;
  }
  return hasOther ? other : NONE;
}

std::string InfoText::packIn(const std::string& drive) {
  return drive.empty() ? NONE : drive.substr(drive.rfind('/') + 1);
}

std::string InfoText::model(const Run& run) {
  return run.systemName() + ", " + run.controlRAM() + " control RAM";
}

std::string InfoText::off() {
  return "Off";
}

std::string InfoText::running() {
  return "Running";
}

std::string InfoText::halted() {
  return "Halted";
}

std::string InfoText::halted(const std::string& reason, long long cycles) {
  return halted() + " at cycle " + std::to_string(cycles) + ": " + reason;
}

InfoLine InfoText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

void InfoText::addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text) {
  if (!text.empty()) {
    lines->emplace_back(style, MarkedText::runsOf(text));
  }
}

void InfoText::addCredit(std::vector<InfoLine>* lines, const std::string& credit) {
  if (!credit.empty()) {
    lines->push_back(plain(InfoStyle::HEADING, "Background"));
    lines->push_back(plain(InfoStyle::TEXT, credit));
  }
}

void InfoText::addOrigins(std::vector<InfoLine>* lines, const std::vector<Origin>& origins) {
  lines->push_back(plain(InfoStyle::HEADING, "Packs and PROMs"));
  for (const Origin& origin : origins) {
    lines->push_back(plain(InfoStyle::TEXT, origin.name() + ": " + origin.site() + ". " + origin.account()));
  }
}

InfoLine InfoText::field(const std::string& name, const std::string& value) {
  return InfoLine(InfoStyle::FIELD, { MarkedRun(name, false), MarkedRun(value, false) });
}
