#include "Run.hpp"

#include "ControlRAMSize.hpp"
#include "SystemName.hpp"


static const std::string UDP_CABLE = "udp";


Run::Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
         const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
         const std::string& drive1, bool featured, const std::vector<RunCommand>& commands) :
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
  _commands(commands)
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

const AltoSystem& Run::system() const {
  return SystemName::named(_systemName);
}

const std::string& Run::controlRAM() const {
  return _controlRAM;
}

const ControlMemoryConfiguration& Run::controlMemory() const {
  return ControlRAMSize::named(_controlRAM);
}

int Run::hostAddress() const {
  return _hostAddress;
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

bool Run::featured() const {
  return _featured;
}

const std::vector<RunCommand>& Run::commands() const {
  return _commands;
}

std::string Run::drive0In(const std::string& restricted) const {
  return pathIn(restricted, _drive0);
}

std::string Run::drive1In(const std::string& restricted) const {
  return pathIn(restricted, _drive1);
}

std::string Run::screenshotIn(const std::string& restricted) const {
  return pathIn(restricted, _screenshot);
}

bool Run::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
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
