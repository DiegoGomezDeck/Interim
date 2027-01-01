#include "doctest.h"

#include "RunJSON.hpp"
#include "room/AltoDevices.hpp"

#include <vector>


static std::vector<AltoDevice> devicesOf(const std::string& json) {
  return AltoDevices::of(RunJSON::read("some.json", json));
}

TEST_CASE("AltoDevices has the first Diablo once it has a pack, and none of its own in an Alto with nothing in it") {
  CHECK(devicesOf("{\"drive0\": \"disks/diablo/games.dsk\", \"hostAddress\": \"101\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo 31", 0, "games") }));
  CHECK(devicesOf("{\"drive0\": null, \"hostAddress\": \"101\"}").empty());
}

TEST_CASE("AltoDevices puts the first Diablo before the second one") {
  CHECK(devicesOf("{\"drive0\": \"disks/diablo/one.dsk\", \"drive1\": \"disks/diablo/two.dsk\"}") == std::vector<AltoDevice>({
    AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo 31", 0, "one"),
    AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31", 0, "two")
  }));
}

TEST_CASE("AltoDevices calls each Diablo by its model, a 44 with a .dsk44 pack and a 31 with any other") {
  CHECK(devicesOf("{\"drive0\": \"disks/diablo/tex.dsk44\", \"drive1\": \"blank\"}") == std::vector<AltoDevice>({
    AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo 44", 0, "tex"),
    AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31", 0, "blank")
  }));
}

TEST_CASE("AltoDevices tells the two sound devices and the two printers apart, each by its kind and its name") {
  CHECK(devicesOf("{\"drive0\": null, \"playsAudioDAC\": true}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::AUDIO_DAC, "Audio DAC") }));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::LOUDSPEAKER, "Loudspeaker") }));
  CHECK(devicesOf("{\"drive0\": null, \"printer\": \"dover\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::DOVER, "Dover") }));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"hytype\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::HYTYPE, "HyType") }));
}

TEST_CASE("AltoDevices has the second Diablo and each Trident drive with a pack, by the size of the pack, with the number of its drive") {
  CHECK(devicesOf("{\"drive0\": null, \"drive1\": \"disks/diablo/games.dsk\", \"trident0\": \"disks/trident/ivy.dsk300\", \"trident7\": \"blank T-80\"}") == std::vector<AltoDevice>({
    AltoDevice(DeviceKind::SECOND_DIABLO, "Diablo 31", 0, "games"),
    AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300", 0, "ivy"),
    AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80", 7, "blank T-80")
  }));
  CHECK(devicesOf("{\"drive0\": null, \"trident0\": \"blank T-300\"}") == std::vector<AltoDevice>({ AltoDevice(DeviceKind::TRIDENT_T300, "Trident T-300", 0, "blank T-300") }));
}
