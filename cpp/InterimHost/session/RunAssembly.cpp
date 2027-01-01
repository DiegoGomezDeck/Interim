#include "RunAssembly.hpp"

#include "BlankTridentPack.hpp"
#include "SharedConversions.hpp"
#include "session/BootKeyName.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"
#include "session/TridentPackGeometry.hpp"

#include <vector>


AltoBoards RunAssembly::boardsOf(const Run& run) {
  return AltoBoards(run.hasTridentBoard(), run.printsOnDover());
}

InterimSession RunAssembly::sessionOf(const Run& run, const PROMImages* proms, InterimSessionHost* host) {
  return InterimSession(proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), boardsOf(run), host);
}

void RunAssembly::loadPacksOf(const Run& run, const std::string& restricted, PackOpener* packs, InterimSession* session) {
  if (run.hasDrive0()) {
    session->loadPack(DiskUnit::DP0, packs->diabloPack(run.drive0In(restricted)));
  }
  if (run.hasDrive1()) {
    session->loadPack(DiskUnit::DP1, packs->diabloPack(run.drive1In(restricted)));
  }
  const std::vector<std::string> tridents = run.tridentsIn(restricted);
  for (int drive = 0; drive < SharedConversions::toInt(tridents.size()); drive++) {
    const std::string& source = tridents[SharedConversions::toIndex(drive)];
    if (!source.empty()) {
      session->loadTridentPack(drive, tridentPackOf(source, packs));
    }
  }
}

DiskPack* RunAssembly::tridentPackOf(const std::string& source, PackOpener* packs) {
  const PackGeometry& geometry = TridentPackGeometry::of(source);
  return BlankTridentPack::isNamed(source) ? packs->blankTridentPack(geometry) : packs->tridentPack(source, geometry);
}

void RunAssembly::plugDevicesOf(const Run& run, InterimSession* session) {
  if (run.playsAudioDAC()) {
    session->plugAudioDAC();
  }
  if (run.hasLoudspeaker()) {
    session->plugLoudspeaker();
  }
  if (run.printsOnHyType()) {
    session->plugHyTypePrinter();
  }
}

void RunAssembly::holdBootKeysOf(const Run& run, InterimSession* session) {
  std::vector<AltoKey> keys;
  for (const std::string& name : run.bootKeys()) {
    keys.push_back(BootKeyName::named(name));
  }
  session->holdBootKeys(keys);
}

void RunAssembly::startFromScratch(const Run& run, InterimSession* session) {
  if (!run.startsByItself()) {
    session->powerOff();
  }
}
