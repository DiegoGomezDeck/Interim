#include "AltoDevices.hpp"


static const std::string T300 = "300";

std::vector<AltoDevice> AltoDevices::of(const Run& run) {
  std::vector<AltoDevice> devices;
  if (run.playsAudioDAC()) {
    devices.emplace_back(DeviceKind::AUDIO_DAC, "Audio DAC");
  }
  if (run.hasLoudspeaker()) {
    devices.emplace_back(DeviceKind::LOUDSPEAKER, "Loudspeaker");
  }
  if (run.printsOnDover()) {
    devices.emplace_back(DeviceKind::DOVER, "Dover");
  }
  if (run.printsOnHyType()) {
    devices.emplace_back(DeviceKind::HYTYPE, "HyType");
  }
  if (run.hasDrive1()) {
    devices.emplace_back(DeviceKind::SECOND_DIABLO, "Second Diablo");
  }
  for (const std::string& pack : run.tridents()) {
    if (!pack.empty()) {
      devices.emplace_back(DeviceKind::TRIDENT, tridentWith(pack));
    }
  }
  return devices;
}

std::string AltoDevices::tridentWith(const std::string& pack) {
  const bool isT300 = pack.size() >= T300.size() && pack.compare(pack.size() - T300.size(), T300.size(), T300) == 0;
  return isT300 ? "Trident T-300" : "Trident T-80";
}
