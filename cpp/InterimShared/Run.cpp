#include "Run.hpp"

#include "BlankTridentPack.hpp"
#include "SharedConversions.hpp"


const std::string Run::UDP_CABLE = "udp";

Run::Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
         const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
         const std::string& drive1, bool featured, bool printsOnDover, const std::vector<RunCommand>& commands, const std::vector<std::string>& tridents,
         const Background& background) :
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
  _commands(commands),
  _tridents(tridents),
  _background(background)
{
}

Run::Run(const Run& other) :
  _file(other._file),
  _name(other._name),
  _description(other._description),
  _help(other._help),
  _screenshot(other._screenshot),
  _systemName(other._systemName),
  _controlRAM(other._controlRAM),
  _hostAddress(other._hostAddress),
  _ethernet(other._ethernet),
  _drive0(other._drive0),
  _drive1(other._drive1),
  _featured(other._featured),
  _printsOnDover(other._printsOnDover),
  _commands(other._commands),
  _tridents(other._tridents),
  _background(other._background)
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
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, hostAddress, _ethernet, _drive0, _drive1, _featured, _printsOnDover, _commands, _tridents, _background);
}

Run Run::onBackground(const Background& background) const {
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, _drive0, _drive1, _featured, _printsOnDover, _commands, _tridents, background);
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
  return Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, drive0, drive1, _featured, _printsOnDover, _commands, _tridents, _background);
}

bool Run::featured() const {
  return _featured;
}

bool Run::printsOnDover() const {
  return _printsOnDover;
}

const std::vector<RunCommand>& Run::commands() const {
  return _commands;
}

const Background& Run::background() const {
  return _background;
}

bool Run::hasTridentBoard() const {
  return !_tridents.empty();
}

const std::vector<std::string>& Run::tridents() const {
  return _tridents;
}

std::string Run::drive0In(const std::string& restricted) const {
  return pathIn(restricted, _drive0);
}

std::string Run::drive1In(const std::string& restricted) const {
  return pathIn(restricted, _drive1);
}

std::vector<std::string> Run::tridentsIn(const std::string& restricted) const {
  std::vector<std::string> tridents;
  for (int drive = 0; drive < SharedConversions::toInt(_tridents.size()); drive++) {
    const std::string& trident = _tridents[SharedConversions::toIndex(drive)];
    tridents.push_back(BlankTridentPack::isNamed(trident) ? trident : pathIn(restricted, trident));
  }
  return tridents;
}

std::string Run::screenshotIn(const std::string& restricted) const {
  return pathIn(restricted, _screenshot);
}

bool Run::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
  for (int drive = 0; drive < SharedConversions::toInt(_tridents.size()); drive++) {
    const std::string& trident = _tridents[SharedConversions::toIndex(drive)];
    if (!BlankTridentPack::isNamed(trident) && !isIn(restricted, trident, files)) {
      return false;
    }
  }
  return isIn(restricted, _drive0, files) && isIn(restricted, _drive1, files);
}

bool Run::hasScreenshotIn(const std::string& restricted, const ResourceFiles* files) const {
  return hasScreenshot() && isIn(restricted, _screenshot, files);
}

bool Run::isIn(const std::string& folder, const std::string& relative, const ResourceFiles* files) {
  return relative.empty() || files->exists(pathIn(folder, relative));
}

std::string Run::pathIn(const std::string& folder, const std::string& relative) {
  if (relative.empty()) {
    return relative;
  }
  const bool endsWithSlash = !folder.empty() && folder.back() == '/';
  return folder + (endsWithSlash ? "" : "/") + relative;
}
