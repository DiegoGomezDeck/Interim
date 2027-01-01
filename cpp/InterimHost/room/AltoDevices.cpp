#include "AltoDevices.hpp"

#include "SharedConversions.hpp"


static const std::string T300 = "300";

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
    devices.push_back(AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo"));
  }
  if (run.hasDrive1()) {
    devices.push_back(AltoDevice(DeviceKind::SECOND_DIABLO, "Second Diablo"));
  }
  const std::vector<std::string>& tridents = run.tridents();
  for (size_t drive = 0; drive < tridents.size(); drive++) {
    if (!tridents[drive].empty()) {
      devices.push_back(tridentWith(tridents[drive], SharedConversions::toInt(drive)));
    }
  }
  return devices;
}

AltoDevice AltoDevices::tridentWith(const std::string& pack, int drive) {
  const bool isT300 = pack.size() >= T300.size() && pack.compare(pack.size() - T300.size(), T300.size(), T300) == 0;
  return isT300 ? AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300", drive) : AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80", drive);
}
