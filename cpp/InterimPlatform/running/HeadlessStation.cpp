#include "HeadlessStation.hpp"

#include "images/FrameBufferPNGFile.hpp"
#include "session/SystemName.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>


static const std::string ROM_FOLDER    = "/contralto2/ROM";
static const int         TRIDENT_DRIVE = 0;

HeadlessStation::HeadlessStation(const Run& run, const std::string& restricted, std::ostream& out) :
  _restricted(restricted),
  _clock(),
  _host(&_clock, out),
  _proms(restricted + ROM_FOLDER, SystemName::named(run.systemName()).promFolder()),
  _session(run, &_proms, restricted, &_host)
{
}

HeadlessStation::HeadlessStation(const Run& run, const MachineSnapshot& snapshot, const std::string& restricted, std::ostream& out) :
  _restricted(restricted),
  _clock(),
  _host(&_clock, out),
  _proms(restricted + ROM_FOLDER, SystemName::named(run.systemName()).promFolder()),
  _session(run, &_proms, snapshot, &_host)
{
}

InterimSession* HeadlessStation::session() {
  return _session.session();
}

void HeadlessStation::type(const std::string& text) {
  session()->input()->paste(text);
}

void HeadlessStation::savePack(const std::string& path) const {
  const std::vector<unsigned char> image = packBytes();
  std::ofstream                    file(std::filesystem::path(_restricted) / path, std::ios::binary);
  file.write((const char*) image.data(), (std::streamsize) image.size());
  if (!file) {
    throw std::runtime_error("cannot write the pack " + path);
  }
}

std::vector<unsigned char> HeadlessStation::packBytes() const {
  if (_session.tridentPack(TRIDENT_DRIVE) == nullptr) {
    return _session.pack(DiskUnit::DP0)->bytes();
  }
  return _session.tridentPack(TRIDENT_DRIVE)->bytes();
}

void HeadlessStation::savePicture(const std::string& path) {
  FrameBufferPNGFile::write((std::filesystem::path(_restricted) / path).string(), session()->machine()->frameBuffer());
}

MachineSnapshot HeadlessStation::snapshot() const {
  return _session.snapshot();
}
