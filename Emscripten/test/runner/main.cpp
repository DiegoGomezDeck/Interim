#include "AltoActivityChecks.hpp"
#include "AltoTitleChecks.hpp"
#include "BrowserTests.hpp"
#include "CheckConcurrency.hpp"
#include "CheckList.hpp"
#include "BootChecks.hpp"
#include "CableChecks.hpp"
#include "ChromeDriver.hpp"
#include "LauncherChecks.hpp"
#include "LayoutChecks.hpp"
#include "MusicChecks.hpp"
#include "ParallelChecks.hpp"
#include "PowerChecks.hpp"
#include "ProgramChecks.hpp"
#include "RoomChecks.hpp"
#include "RoomDriveChecks.hpp"
#include "RoomFileChecks.hpp"
#include "RunChecks.hpp"
#include "RunFileChecks.hpp"
#include "SaveSnapshotChecks.hpp"
#include "SmalltalkChecks.hpp"
#include "SnapshotChecks.hpp"
#include "SpeedChecks.hpp"
#include "SpruceChecks.hpp"
#include "StartChecks.hpp"
#include "TestBuild.hpp"
#include "TouchChecks.hpp"
#include "WebKitChecks.hpp"
#include "WebKitDriver.hpp"

#include <csignal>
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <string>
#include <utility>
#include <vector>


static std::string resourcesOf(const std::string& build) {
  const char* const resources = std::getenv("INTERIM_RESOURCES");
  return resources == nullptr ? build + "/../../../resources" : resources;
}

int main(int argc, char** argv) {
  std::signal(SIGPIPE, SIG_IGN);
  if (argc != 2) {
    std::cerr << "usage: interim-browser-tests <build dir>" << std::endl;
    return 2;
  }
  const auto        chrome  = ChromeDriver::fromTheEnvironment();
  const auto        webKit  = WebKitDriver::fromTheEnvironment();
  const std::string missing = chrome->missing();
  if (!missing.empty()) {
    std::cerr << "- Chrome cannot run: " << missing << std::endl;
    return 1;
  }
  chrome->start();
  const BrowserTests       tests(TestBuild(argv[1], resourcesOf(argv[1])), *chrome, *webKit);
  const ProgramChecks      programs(tests);
  const StartChecks        start(tests);
  const RunFileChecks      runFiles(tests);
  const LayoutChecks       layout(tests);
  const TouchChecks        touch(tests);
  const BootChecks         boot(tests);
  const LauncherChecks     launcher(tests);
  const RunChecks          runs(tests);
  const SmalltalkChecks    smalltalk(tests);
  const MusicChecks        music(tests);
  const SpruceChecks       spruce(tests);
  const CableChecks        cable(tests);
  const RoomChecks         rooms(tests);
  const AltoActivityChecks activity(tests);
  const AltoTitleChecks    altoTitles(tests);
  const RoomDriveChecks    roomDrives(tests);
  const RoomFileChecks     roomFiles(tests);
  const PowerChecks        power(tests);
  const SnapshotChecks     snapshots(tests);
  const SaveSnapshotChecks saveSnapshots(tests);
  const WebKitChecks       inWebKit(tests);
  const SpeedChecks        speed(tests);
  CheckList                longOnes;
  CheckList                independent;
  CheckList                speedOnes;
  smalltalk.addTo(longOnes);
  music.addTo(longOnes);
  spruce.addTo(longOnes);
  cable.addTo(longOnes);
  const std::vector<Check*> first = longOnes.all();
  programs.addTo(independent);
  start.addTo(independent);
  runFiles.addTheAltoIRunsTo(independent);
  layout.addTo(independent);
  touch.addTo(independent);
  boot.addTo(independent);
  runFiles.addTo(independent);
  launcher.addTo(independent);
  runs.addTo(independent);
  independent.take(std::move(longOnes));
  rooms.addTo(independent);
  activity.addTo(independent);
  altoTitles.addTo(independent);
  roomDrives.addTo(independent);
  roomFiles.addTo(independent);
  power.addTo(independent);
  snapshots.addTo(independent);
  saveSnapshots.addTo(independent);
  inWebKit.addTo(independent);
  speed.addTo(speedOnes);
  std::mutex                  writing;
  const ParallelChecks::Write write = [&writing](const std::string& line) {
    std::lock_guard<std::mutex> lock(writing);
    std::cout << line << std::endl;
  };
  const int independentFailures = ParallelChecks(CheckConcurrency::fromTheEnvironment(), write).run(independent.all(), first);
  const int speedFailures       = ParallelChecks(1, write).run(speedOnes.all());
  const int failures            = independentFailures + speedFailures;
  std::cout << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
  return failures == 0 ? 0 : 1;
}
