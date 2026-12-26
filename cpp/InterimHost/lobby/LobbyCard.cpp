#include "LobbyCard.hpp"

#include "RunText.hpp"
#include "room/LobbyIcons.hpp"
#include "room/RoomText.hpp"


static const int NOT_COUNTED = 0;

LobbyCard::LobbyCard(const Room& room, int altoCount, const std::vector<std::string>& details, const std::string& folder, const std::string& restricted, const ResourceFiles* files) :
  _room(room),
  _altoCount(altoCount),
  _details(details),
  _icons(LobbyIcons::of(room, room.snapshotsIn(restricted, files))),
  _missingPacks(room.missingPacksIn(restricted, files)),
  _screenshot(room.hasScreenshotIn(folder, files) ? room.screenshotIn(folder) : "")
{
}

LobbyCard LobbyCard::ofRoom(const Room& room, const std::string& folder, const std::string& restricted, const ResourceFiles* files) {
  return LobbyCard(room, room.size(), RoomText::details(room), folder, restricted, files);
}

LobbyCard LobbyCard::ofRun(const Room& run, const std::string& folder, const std::string& restricted, const ResourceFiles* files) {
  return LobbyCard(run, NOT_COUNTED, RunText::details(run.machine(0).run()), folder, restricted, files);
}

const std::string& LobbyCard::name() const {
  return _room.name();
}

const std::string& LobbyCard::description() const {
  return _room.description();
}

int LobbyCard::altoCount() const {
  return _altoCount;
}

std::string LobbyCard::altos() const {
  return _altoCount == NOT_COUNTED ? "" : RoomText::altos(_room);
}

const std::vector<std::string>& LobbyCard::details() const {
  return _details;
}

const std::vector<LobbyIcon>& LobbyCard::icons() const {
  return _icons;
}

const std::string& LobbyCard::backportLabel() const {
  return _room.backportLabel();
}

const std::string& LobbyCard::entry() const {
  return _room.entry();
}

const Background& LobbyCard::background() const {
  return _room.background();
}

bool LobbyCard::isAvailable() const {
  return _missingPacks.empty();
}

std::string LobbyCard::note() const {
  return isAvailable() ? "" : RunText::notInTheApp(_missingPacks);
}

std::string LobbyCard::explanation() const {
  return isAvailable() ? "" : RunText::missingPacks(_missingPacks);
}

bool LobbyCard::hasScreenshot() const {
  return !_screenshot.empty();
}

const std::string& LobbyCard::screenshot() const {
  return _screenshot;
}
