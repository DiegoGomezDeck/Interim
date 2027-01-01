#include "RoomLookChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "TestSite.hpp"


const std::string RoomLookChecks::PICTURE_PATH           = "backgrounds/parc.png";
const std::string RoomLookChecks::TWO_ALTOS_ON_A_PICTURE = R"json({"name":"Two","backgroundImage":"backgrounds/parc.png","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string RoomLookChecks::TWO_ALTOS              = R"json({"name":"Two","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string RoomLookChecks::GROUND                 = R"js(() => {
  const ground   = getComputedStyle(document.getElementById('roomGround'));
  const backdrop = getComputedStyle(document.getElementById('roomBackdrop'));
  return {
    chosen:   document.querySelector('input[name=roomGround]:checked').value,
    shown:    ground.backgroundColor !== 'rgba(0, 0, 0, 0)' || ground.backgroundImage !== 'none',
    color:    ground.backgroundColor,
    dithered: ground.backgroundImage.startsWith('url("data:image/png') && ground.backgroundSize === '2px 2px' && ground.imageRendering === 'pixelated',
    page:     getComputedStyle(document.documentElement).backgroundColor,
    alone:    backdrop.backgroundColor
  };
})js";
const std::string RoomLookChecks::BORDERS                = "() => Array.from(document.querySelectorAll('#roomScreens > canvas')).map(canvas => getComputedStyle(canvas).boxShadow)";
const std::string RoomLookChecks::TITLE_BORDERS          = R"js(() => Array.from(document.querySelectorAll('.altoTitle')).map(title => {
  const style  = getComputedStyle(title);
  const bar    = title.getBoundingClientRect();
  const screen = document.querySelectorAll('#roomScreens > canvas')[Number(title.id.replace('altoTitle', ''))].getBoundingClientRect();
  const turned = title.classList.contains('turned');
  return {
    line:    style.boxShadow.startsWith('none') ? 'none' : style.boxShadow.split(' 0px 0px 0px 2px')[0],
    atFoot:  style.boxShadow.endsWith(turned ? '2px 0px 0px 0px inset' : '0px -2px 0px 0px inset'),
    touches: Math.abs(turned ? bar.right - screen.left : bar.bottom - screen.top) < 0.1
  };
}))js";
const std::string RoomLookChecks::STRAY_CHOICES          = R"js(() => {
  document.getElementById('roomBorders').scrollIntoView({ block: 'end' });
  const inside = (box, around) => box.left >= around.left && box.top >= around.top && box.right <= around.right && box.bottom <= around.bottom;
  return Array.from(document.querySelectorAll('.look input')).filter(input => !inside(input.getBoundingClientRect(), input.parentElement.getBoundingClientRect())).map(input => input.name + ' ' + input.value);
})js";

RoomLookChecks::RoomLookChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomLookChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomOpensOnItsOwnBackgroundWithABlackBorder(report); });
  checks.add([this](Report& report) { testRoomThatSaysNoBackgroundOpensOnGray(report); });
  checks.add([this](Report& report) { testPanelPaintsTheBackgroundAndGivesBackTheOneOfTheRoom(report); });
  checks.add([this](Report& report) { testPanelPaintsTheBackgroundOfAnAltoAlone(report); });
  checks.add([this](Report& report) { testPanelPutsABorderAroundEveryAltoAndTakesItAway(report); });
  checks.add([this](Report& report) { testChoicesStayOnTheirSwatchesWhenThePanelScrolls(report); });
}

std::unique_ptr<Room> RoomLookChecks::room() const {
  return roomOf(TWO_ALTOS_ON_A_PICTURE);
}

std::unique_ptr<Room> RoomLookChecks::roomOf(const std::string& json) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/looked.json",
                                     App::withoutPROMs({ { "**/rooms/looked.json", Route::fulfill(200, "application/json", json) },
                                                         { "**/" + PICTURE_PATH, Route::fulfill(200, "image/png", TestSite::readFile(_tests.build().app("splash.png"))) } }));
  room->statusOnceSettled();
  room->openSetup();
  room->page().click("#roomBackgroundAndBorder > summary");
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

bool RoomLookChecks::touches(const JSON& titles) {
  return titles[0]["touches"] == JSON(true) && titles[1]["touches"] == JSON(true);
}

bool RoomLookChecks::isBordered(const JSON& titles) {
  return titles[0]["line"] == JSON("rgb(0, 0, 0)") && titles[1]["line"] == JSON("rgb(0, 0, 0)") && titles[0]["atFoot"] == JSON(true) && titles[1]["atFoot"] == JSON(true);
}

void RoomLookChecks::testRoomOpensOnItsOwnBackgroundWithABlackBorder(Report& report) const {
  const auto room   = this->room();
  const JSON ground = room->page().evaluate(GROUND);
  report.check("room: it opens on the background of its file, with no gray", ground["chosen"] == JSON("room") && ground["shown"] == JSON(false) && ground["page"] == JSON("rgb(0, 0, 0)"), ground.stringify());
  const JSON border = room->page().evaluate("() => document.querySelector('input[name=roomBorder]:checked').value");
  report.check("room: it opens with the black border chosen", border == JSON("black"), border.stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testRoomThatSaysNoBackgroundOpensOnGray(Report& report) const {
  const auto room    = roomOf(TWO_ALTOS);
  const JSON atFirst = room->page().evaluate(GROUND);
  report.check("room: one that says no background opens on gray, also behind an Alto alone",
               atFirst["chosen"] == JSON("room") && atFirst["page"] == JSON("rgb(128, 128, 128)") && atFirst["alone"] == JSON("rgb(128, 128, 128)"), atFirst.stringify());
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
  const JSON beige = groundAfter(*room, "beige");
  report.check("room: the panel paints the background beige, and says so", beige["color"] == JSON("rgb(230, 219, 192)") && room->page().textContent("#roomGrounds .chosen") == "Beige", beige.stringify());
  const JSON dither = groundAfter(*room, "dither");
  report.check("room: the panel paints the background with the dither of the Smalltalk desktop", dither["shown"] == JSON(true) && dither["dithered"] == JSON(true), dither.stringify());
  const JSON again = groundAfter(*room, "room");
  report.check("room: Original gives back the background of the room, with the screens where they were", again["shown"] == JSON(false) && room->screenBoxes() == screens, again.stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testPanelPaintsTheBackgroundOfAnAltoAlone(Report& report) const {
  const auto room    = this->room();
  const JSON atFirst = room->page().evaluate(GROUND);
  const JSON gray    = groundAfter(*room, "gray");
  report.check("room: an Alto alone is on the color of the page, black under an image, or on the background chosen in the panel", atFirst["alone"] == JSON("rgb(0, 0, 0)") && gray["alone"] == JSON("rgb(128, 128, 128)"), JSON::array({ atFirst, gray }).stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testPanelPutsABorderAroundEveryAltoAndTakesItAway(Report& report) const {
  const auto room    = this->room();
  const JSON screens = room->screenBoxes();
  room->clickTheMiddleOf(screens[1]);
  const JSON focused = room->screenBoxes();
  const JSON atFirst = room->page().evaluate(BORDERS);
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON titles  = room->page().evaluate(TITLE_BORDERS);
  const JSON white   = bordersAfter(*room, "white");
  const JSON none    = bordersAfter(*room, "none");
  const JSON bare    = room->page().evaluate(TITLE_BORDERS);
  const JSON black   = bordersAfter(*room, "black");
  report.check("room: the title of every Alto, focused or not, touches its screen", touches(titles) && touches(bare), JSON::array({ titles, bare }).stringify());
  report.check("room: the line of the border goes round the title too, and over its foot, where that of the screen is", isBordered(titles) && bare[0]["line"] == JSON("none") && bare[1]["line"] == JSON("none"), JSON::array({ titles, bare }).stringify());
  report.check("room: the screen of every Alto, focused or not, has outside it the black border of the start or the white one of the panel",
               atFirst == JSON::array({ "rgb(0, 0, 0) 0px 0px 0px 2px", "rgb(0, 0, 0) 0px 0px 0px 2px" }) && white == JSON::array({ "rgb(255, 255, 255) 0px 0px 0px 2px", "rgb(255, 255, 255) 0px 0px 0px 2px" }),
               JSON::array({ atFirst, white }).stringify());
  report.check("room: without the border no screen, focused or not, has a line around it, and the screens never moved", none == JSON::array({ "none", "none" }) && black == atFirst && room->screenBoxes() == focused, JSON::array({ none, black }).stringify());
  room->checkNoPageErrors(report);
}

void RoomLookChecks::testChoicesStayOnTheirSwatchesWhenThePanelScrolls(Report& report) const {
  const auto room  = this->room();
  const JSON stray = room->page().evaluate(STRAY_CHOICES);
  report.check("room: the choices of the background and the border stay on their swatches when the panel scrolls, off the buttons under them", stray == JSON::array({}), stray.stringify());
  room->checkNoPageErrors(report);
}
