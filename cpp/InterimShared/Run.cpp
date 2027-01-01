#include "Run.hpp"

#include "BlankTridentPack.hpp"
#include "RestrictedPath.hpp"
#include "SharedConversions.hpp"


const std::string Run::UDP_CABLE       = "udp";
const std::string Run::AUTO_AND_BUTTON = "auto+button";
const std::string Run::AUTO            = "auto";
const std::string Run::BUTTON          = "button";
const std::string Run::LOUDSPEAKER     = "loudspeaker";
const std::string Run::HYTYPE          = "hytype";

Run::Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
         const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
         const std::string& drive1, bool featured, bool printsOnDover, const std::string& utilityPort, bool playsAudioDAC, const std::vector<std::string>& topics,
         const std::vector<RunCommand>& commands, const std::vector<std::string>& tridents, const Background& background, const std::string& power, const std::string& roms) :
  Run(file, name, description, help, screenshot, systemName, controlRAM, hostAddress, ethernet, drive0, drive1, featured, printsOnDover, utilityPort, playsAudioDAC, topics, commands, tridents, background, power, roms, std::vector<std::string>())
{
}

Run::Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
         const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
         const std::string& drive1, bool featured, bool printsOnDover, const std::string& utilityPort, bool playsAudioDAC, const std::vector<std::string>& topics,
         const std::vector<RunCommand>& commands, const std::vector<std::string>& tridents, const Background& background, const std::string& power, const std::string& roms,
         const std::vector<std::string>& bootKeys) :
  _file(file),
  _name(name),
  _description(description),
  _help(help),
  _screenshot(screenshot),
  _systemName(systemName),
  _controlRAM(controlRAM),
  _hostAddress(hostAddress),
  _ethernet(ethernet),
  _drive0(drive0),
  _drive1(drive1),
  _featured(featured),
  _printsOnDover(printsOnDover),
  _utilityPort(utilityPort),
  _playsAudioDAC(playsAudioDAC),
  _topics(topics),
  _commands(commands),
  _tridents(tridents),
  _background(background),
  _power(power),
  _roms(roms),
  _bootKeys(bootKeys)
{
}

const std::string& Run::file() const {
  return _file;
}

const std::string& Run::name() const {
  return _name;
}

const std::string& Run::description() const {
  return _description;
}

const std::string& Run::help() const {
  return _help;
}

const std::string& Run::screenshot() const {
  return _screenshot;
}

bool Run::hasScreenshot() const {
  return !_screenshot.empty();
}

const std::string& Run::systemName() const {
  return _systemName;
}

const std::string& Run::controlRAM() const {
  return _controlRAM;
}

int Run::hostAddress() const {
  return _hostAddress;
}

Run Run::onHostAddress(int hostAddress) const {
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, hostAddress, _ethernet, _drive0, _drive1, _featured, _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, _bootKeys);
}

Run Run::onBackground(const Background& background) const {
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, _drive0, _drive1, _featured, _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, background, _power, _roms, _bootKeys);
}

const std::string& Run::ethernet() const {
  return _ethernet;
}

bool Run::isOnUDPCable() const {
  return _ethernet == UDP_CABLE;
}

const std::string& Run::drive0() const {
  return _drive0;
}

bool Run::hasDrive0() const {
  return !_drive0.empty();
}

const std::string& Run::drive1() const {
  return _drive1;
}

bool Run::hasDrive1() const {
  return !_drive1.empty();
}

Run Run::withPacks(const std::string& drive0, const std::string& drive1) const {
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, drive0, drive1, _featured, _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, _bootKeys);
}

bool Run::featured() const {
  return _featured;
}

bool Run::printsOnDover() const {
  return _printsOnDover;
}

bool Run::hasLoudspeaker() const {
  return _utilityPort == LOUDSPEAKER;
}

bool Run::printsOnHyType() const {
  return _utilityPort == HYTYPE;
}

bool Run::prints() const {
  return printsOnDover() || printsOnHyType();
}

bool Run::lastSheetOnTop() const {
  return printsOnDover();
}

bool Run::playsAudioDAC() const {
  return _playsAudioDAC;
}

bool Run::hasSound() const {
  return hasLoudspeaker() || playsAudioDAC();
}

const std::vector<std::string>& Run::topics() const {
  return _topics;
}

const std::vector<RunCommand>& Run::commands() const {
  return _commands;
}

const Background& Run::background() const {
  return _background;
}

bool Run::startsByItself() const {
  return _power != BUTTON;
}

bool Run::hasPowerButton() const {
  return _power != AUTO;
}

const std::vector<std::string>& Run::bootKeys() const {
  return _bootKeys;
}

Run Run::withBootKeys(const std::vector<std::string>& bootKeys) const {
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, _drive0, _drive1, _featured, _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, bootKeys);
}

const std::string& Run::roms() const {
  return _roms;
}

bool Run::hasOwnROMs() const {
  return !_roms.empty();
}

bool Run::hasTridentBoard() const {
  return !_tridents.empty();
}

const std::vector<std::string>& Run::tridents() const {
  return _tridents;
}

std::string Run::romFolderIn(const std::string& folder, const std::string& xeroxROMFolder) const {
  return hasOwnROMs() ? RestrictedPath::in(folder, _roms) : xeroxROMFolder;
}

std::string Run::drive0In(const std::string& restricted) const {
  return RestrictedPath::in(restricted, _drive0);
}

std::string Run::drive1In(const std::string& restricted) const {
  return RestrictedPath::in(restricted, _drive1);
}

std::vector<std::string> Run::tridentsIn(const std::string& restricted) const {
  std::vector<std::string> tridents;
  for (int drive = 0; drive < SharedConversions::toInt(_tridents.size()); drive++) {
    const std::string& trident = _tridents[SharedConversions::toIndex(drive)];
    tridents.push_back(BlankTridentPack::isNamed(trident) ? trident : RestrictedPath::in(restricted, trident));
  }
  return tridents;
}

std::string Run::screenshotIn(const std::string& folder) const {
  return RestrictedPath::in(folder, _screenshot);
}

std::vector<std::string> Run::missingPacksIn(const std::string& restricted, const ResourceFiles* files) const {
  std::vector<std::string> missing;
  if (!RestrictedPath::isIn(restricted, _drive0, files)) {
    missing.push_back(_drive0);
  }
  if (!RestrictedPath::isIn(restricted, _drive1, files)) {
    missing.push_back(_drive1);
  }
  for (int drive = 0; drive < SharedConversions::toInt(_tridents.size()); drive++) {
    const std::string& trident = _tridents[SharedConversions::toIndex(drive)];
    if (!BlankTridentPack::isNamed(trident) && !RestrictedPath::isIn(restricted, trident, files)) {
      missing.push_back(trident);
    }
  }
  return missing;
}

bool Run::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
  return missingPacksIn(restricted, files).empty();
}

bool Run::hasScreenshotIn(const std::string& folder, const ResourceFiles* files) const {
  return hasScreenshot() && RestrictedPath::isIn(folder, _screenshot, files);
}
