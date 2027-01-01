#include "AltoDevices.hpp"

#include "SharedConversions.hpp"


static const std::string DIABLO_44 = "44";
static const std::string T300      = "300";

std::vector<AltoDevice> AltoDevices::of(const Run& run) {
  std::vector<AltoDevice> devices;
  if (run.playsAudioDAC()) {
    devices.push_back(AltoDevice(DeviceKind::AUDIO_DAC, "Audio DAC"));
  }
  if (run.hasLoudspeaker()) {
    devices.push_back(AltoDevice(DeviceKind::LOUDSPEAKER, "Loudspeaker"));
  }
  if (run.printsOnDover()) {
    devices.push_back(AltoDevice(DeviceKind::DOVER, "Dover"));
  }
  if (run.printsOnHyType()) {
    devices.push_back(AltoDevice(DeviceKind::HYTYPE, "HyType"));
  }
  if (run.hasDrive0()) {
    devices.push_back(diabloWith(run.drive0(), DeviceKind::FIRST_DIABLO));
  }
  if (run.hasDrive1()) {
    devices.push_back(diabloWith(run.drive1(), DeviceKind::SECOND_DIABLO));
  }
  const std::vector<std::string>& tridents = run.tridents();
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    if (!tridents[drive].empty()) {
      devices.push_back(tridentWith(tridents[drive], SharedConversions::toInt(drive)));
    }
  }
  return devices;
}

bool AltoDevices::endsWith(const std::string& model, const std::string& pack) {
  return pack.size() >= model.size() && pack.compare(pack.size() - model.size(), model.size(), model) == 0;
}

std::string AltoDevices::nameOf(const std::string& pack) {
  const std::string file = pack.substr(pack.rfind('/') + 1);
  return file.substr(0, file.rfind('.'));
}

AltoDevice AltoDevices::diabloWith(const std::string& pack, DeviceKind kind) {
  return AltoDevice(kind, endsWith(DIABLO_44, pack) ? "Diablo 44" : "Diablo 31", 0, nameOf(pack));
}

AltoDevice AltoDevices::tridentWith(const std::string& pack, int drive) {
  return endsWith(T300, pack) ? AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300", drive, nameOf(pack)) : AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80", drive, nameOf(pack));
}
