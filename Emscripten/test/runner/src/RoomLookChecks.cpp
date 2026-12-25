#include "RoomLookChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "TestSite.hpp"


const std::string RoomLookChecks::PICTURE_PATH           = "backgrounds/parc.png";
const std::string RoomLookChecks::TWO_ALTOS_ON_A_PICTURE = R"json({"name":"Two","backgroundImage":"backgrounds/parc.png","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string RoomLookChecks::GROUND                 = R"js(() => {
  const ground   = getComputedStyle(document.getElementById('roomGround'));
  const backdrop = getComputedStyle(document.getElementById('roomBackdrop'));
  return {
    chosen:   document.querySelector('input[name=roomGround]:checked').value,
    shown:    ground.backgroundColor !== 'rgba(0, 0, 0, 0)' || ground.backgroundImage !== 'none',
    color:    ground.backgroundColor,
    dithered: ground.backgroundImage.startsWith('url("data:image/png') && ground.backgroundSize === '2px 2px' && ground.imageRendering === 'pixelated',
    alone:    backdrop.backgroundColor
  };
})js";
const std::string RoomLookChecks::BORDERS                = "() => Array.from(document.querySelectorAll('#roomScreens > canvas')).map(canvas => getComputedStyle(canvas).boxShadow)";
const std::string RoomLookChecks::STRAY_CHOICES          = R"js(() => {
  document.getElementById('roomOpen').scrollIntoView({ block: 'end' });
  const inside = (box, around) => box.left >= around.left && box.top >= around.top && box.right <= around.right && box.bottom <= around.bottom;
  return Array.from(document.querySelectorAll('.look input')).filter(input => !inside(input.getBoundingClientRect(), input.parentElement.getBoundingClientRect())).map(input => input.name + ' ' + input.value);
})js";

RoomLookChecks::RoomLookChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomLookChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomOpensOnItsOwnBackgroundWithNoBorderChosen(report); });
  checks.add([this](Report& report) { testPanelPaintsTheBackgroundAndGivesBackTheOneOfTheRoom(report); });
  checks.add([this](Report& report) { testPanelPaintsTheBackgroundOfAnAltoAlone(report); });
  checks.add([this](Report& report) { testPanelPutsABorderAroundEveryAltoAndTakesItAway(report); });
  checks.add([this](Report& report) { testChoicesStayOnTheirSwatchesWhenThePanelScrolls(report); });
}

std::unique_ptr<Room> RoomLookChecks::room() const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/pictured.json",
                                     App::withoutPROMs({ { "**/rooms/pictured.json", Route::fulfill(200, "application/json", TWO_ALTOS_ON_A_PICTURE) },
                                                         { "**/" + PICTURE_PATH, Route::fulfill(200, "image/png", TestSite::readFile(_tests.build().app("splash.png"))) } }));
  room->statusOnceSettled();
  return room;
}

JSON RoomLookChecks::groundAfter(const Room& room, const std::string& choice) {
  room.page().click("input[name=roomGround][value=" + choice + "]");
  return room.page().evaluate(GROUND);
}

JSON RoomLookChecks::bordersAfter(const Room& room, const std::string& choice) {
  room.page().click("input[name=roomBorder][value=" + choice + "]");
  return room.page().evaluate(BORDERS);
}

void RoomLookChecks::testRoomOpensOnItsOwnBackgroundWithNoBorderChosen(Report& report) const {
  const auto room   = this->room();
  const JSON ground = room->page().evaluate(GROUND);
  report.check("room: it opens on the background of its file", ground["chosen"] == JSON("room") && ground["shown"] == JSON(false), ground.stringify());
  const JSON border = room->page().evaluate("() => document.querySelector('input[name=roomBorder]:checked').value");
  report.check("room: it opens with no border chosen", border == JSON("none"), border.stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testPanelPaintsTheBackgroundAndGivesBackTheOneOfTheRoom(Report& report) const {
  const auto room    = this->room();
  const JSON screens = room->screenBoxes();
  const JSON black   = groundAfter(*room, "black");
  const JSON gray    = groundAfter(*room, "gray");
  const JSON white   = groundAfter(*room, "white");
  report.check("room: the panel paints the background black, gray or white",
               black["shown"] == JSON(true) && black["color"] == JSON("rgb(0, 0, 0)") && gray["color"] == JSON("rgb(128, 128, 128)") && white["color"] == JSON("rgb(255, 255, 255)"),
               JSON::array({ black, gray, white }).stringify());
  const JSON dither = groundAfter(*room, "dither");
  report.check("room: the panel paints the background with the dither of the Smalltalk desktop", dither["shown"] == JSON(true) && dither["dithered"] == JSON(true), dither.stringify());
  const JSON again = groundAfter(*room, "room");
  report.check("room: Room's gives back the background of the room, with the screens where they were", again["shown"] == JSON(false) && room->screenBoxes() == screens, again.stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testPanelPaintsTheBackgroundOfAnAltoAlone(Report& report) const {
  const auto room    = this->room();
  const JSON atFirst = room->page().evaluate(GROUND);
  const JSON gray    = groundAfter(*room, "gray");
  report.check("room: an Alto alone is on black, or on the background chosen in the panel", atFirst["alone"] == JSON("rgb(0, 0, 0)") && gray["alone"] == JSON("rgb(128, 128, 128)"), JSON::array({ atFirst, gray }).stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testPanelPutsABorderAroundEveryAltoAndTakesItAway(Report& report) const {
  const auto room    = this->room();
  const JSON screens = room->screenBoxes();
  room->clickTheMiddleOf(screens[0]);
  const JSON focused = room->screenBoxes();
  const JSON atFirst = room->page().evaluate(BORDERS);
  const JSON black   = bordersAfter(*room, "black");
  const JSON white   = bordersAfter(*room, "white");
  report.check("room: the panel puts a black or a white border outside the screen of every Alto, focused or not",
               black == JSON::array({ "rgb(0, 0, 0) 0px 0px 0px 2px", "rgb(0, 0, 0) 0px 0px 0px 2px" }) && white == JSON::array({ "rgb(255, 255, 255) 0px 0px 0px 2px", "rgb(255, 255, 255) 0px 0px 0px 2px" }),
               JSON::array({ black, white }).stringify());
  const JSON again = bordersAfter(*room, "none");
  report.check("room: without the border the screens look as at first, and they never moved", again == atFirst && room->screenBoxes() == focused, JSON::array({ atFirst, again }).stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testChoicesStayOnTheirSwatchesWhenThePanelScrolls(Report& report) const {
  const auto room  = this->room();
  const JSON stray = room->page().evaluate(STRAY_CHOICES);
  report.check("room: the choices of the background and the border stay on their swatches when the panel scrolls, off the buttons under them", stray == JSON::array({}), stray.stringify());
  room->checkNoPageErrors(report);
}
