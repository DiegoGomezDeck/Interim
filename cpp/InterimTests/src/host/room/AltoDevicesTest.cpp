#include "doctest.h"

#include "RunJSON.hpp"
#include "room/AltoDevices.hpp"

#include <vector>


static std::vector<AltoDevice> devicesOf(const std::string& json) {
  return AltoDevices::of(RunJSON::read("some.json", json));
}

TEST_CASE("AltoDevices leaves out what every Alto has: with nothing else plugged in there is none") {
  CHECK(devicesOf("{\"drive0\": \"disks/diablo/games.dsk\", \"hostAddress\": \"101\"}").empty());
}

TEST_CASE("AltoDevices tells the two sound devices and the two printers apart, each by its kind and its name") {
  CHECK(devicesOf("{\"drive0\": null, \"playsAudioDAC\": true}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::AUDIO_DAC, "Audio DAC") }));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::LOUDSPEAKER, "Loudspeaker") }));
  CHECK(devicesOf("{\"drive0\": null, \"printer\": \"dover\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::DOVER, "Dover") }));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"hytype\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::HYTYPE, "HyType") }));
}

TEST_CASE("AltoDevices has the second Diablo and each Trident drive with a pack, by the size of the pack, with the number of its drive") {
  CHECK(devicesOf("{\"drive0\": null, \"drive1\": \"disks/diablo/games.dsk\", \"trident0\": \"disks/trident/ivy.dsk300\", \"trident7\": \"blank T-80\"}") == std::vector<AltoDevice>({
    AltoDevice(DeviceKind::SECOND_DIABLO, "Second Diablo"),
    AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300"),
    AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80", 7)
  }));
  CHECK(devicesOf("{\"drive0\": null, \"trident0\": \"blank T-300\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300") }));
}
