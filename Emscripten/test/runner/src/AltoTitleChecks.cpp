#include "AltoTitleChecks.hpp"

#include "App.hpp"
#include "Route.hpp"

#include <algorithm>
#include <cmath>
#include <regex>


const std::string AltoTitleChecks::READ_TITLES = R"js(() => {
  const boxOf = element => { const box = element.getBoundingClientRect(); return { x: box.x, y: box.y, width: box.width, height: box.height }; };
  window.interimTitleOf = machine => {
    const title  = document.getElementById('altoTitle' + machine);
    const label  = title.querySelector('.label');
    const figure = title.querySelector('.figure');
    const style  = element => { const shown = getComputedStyle(element); return { weight: Number(shown.fontWeight), size: parseFloat(shown.fontSize), colour: shown.color }; };
    return {
      title:   boxOf(title),
      label:   Object.assign(boxOf(label), style(label), { text: label.textContent }),
      figure:  Object.assign(boxOf(figure), style(figure), { text: figure.textContent }),
      chart:   boxOf(title.querySelector('.bars')),
      bars:    Array.from(title.querySelectorAll('.bars .bar')).map(bar => Object.assign(boxOf(bar), { colour: getComputedStyle(bar).backgroundColor })),
      average: title.querySelector('.average') && boxOf(title.querySelector('.average')),
      alone:   boxOf(title.querySelector('.alone'))
    };
  };
  window.interimThreeSpeeds = {
    figure: '1.00×', belowRealTime: false,
    bars: [{ height: 0.25, belowRealTime: true }, { height: 1, belowRealTime: false }, { height: 1, belowRealTime: false }]
  };
  window.interimFortySpeeds = {
    figure: '1.00×', belowRealTime: false,
    bars: Array.from({ length: 40 }, (_, second) => ({ height: second < 35 ? 0.25 : 1, belowRealTime: second < 35 }))
  };
  window.interimTitleTold = (placed, isTurned, speeds) => {
    Module.onAltoSpeedBars(0, speeds);
    titles[0].show({ shown: true, title: placed }, isTurned, false, false);
    return window.interimTitleOf(0);
  };
})js";
const std::string AltoTitleChecks::TOLD_TITLE  = "([placed, turned]) => window.interimTitleTold(placed, turned, window.interimThreeSpeeds)";
const std::string AltoTitleChecks::TOLD_FORTY  = "([placed, turned]) => window.interimTitleTold(placed, turned, window.interimFortySpeeds)";
const std::string AltoTitleChecks::ONE_ALTO    = R"json({"name":"One","machines":[{"label":"101 Alto II XM","drive0":null}]})json";
const std::string AltoTitleChecks::LONG_NAME   = R"json({"name":"One","machines":[{"label":"101: Alan, with the museum disks","drive0":null}]})json";
const std::string AltoTitleChecks::TWO_ALTOS   = R"json({"name":"Two","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string AltoTitleChecks::SHOWN       = "() => Array.from(document.querySelectorAll('.altoTitle')).map(title => title.checkVisibility({ opacityProperty: true, visibilityProperty: true }))";
const std::string AltoTitleChecks::MOVES       = "() => document.getElementById('roomScreens').classList.contains('moving')";
const std::string AltoTitleChecks::LONG_TITLE  = R"json([{"width":600,"height":36},false])json";
const std::string AltoTitleChecks::SHORT_TITLE = R"json([{"width":340,"height":36},false])json";
const std::string AltoTitleChecks::THUMBNAIL   = R"json([{"width":140,"height":24},false])json";
const std::string AltoTitleChecks::MIDDLE      = R"json([{"width":450,"height":36},false])json";
const std::string AltoTitleChecks::TURNED      = R"json([{"width":36,"height":600},true])json";
const std::string AltoTitleChecks::ACCENT      = "rgb(138, 180, 255)";
const Device      AltoTitleChecks::LARGE_WINDOW = Device::window(1800, 1000);

AltoTitleChecks::AltoTitleChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void AltoTitleChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testTitleShowsTheSpeedOfEveryAltoFocusedOrNot(report); });
  checks.add([this](Report& report) { testTitleDrawsABarForEachSecondAndDotsAtTheirAverage(report); });
  checks.add([this](Report& report) { testTitleTurnsItsSpeedWithItsName(report); });
  checks.add([this](Report& report) { testTitleIsAsLongAsTheShortSideOfItsScreen(report); });
  checks.add([this](Report& report) { testTitleShowsTheBarsThatFit(report); });
  checks.add([this](Report& report) { testShortTitleKeepsOnlyTheName(report); });
  checks.add([this](Report& report) { testTitleSetsTheNameApartFromTheSpeed(report); });
  checks.add([this](Report& report) { testTitleNamesTheSnapshotUnderTheAlto(report); });
  checks.add([this](Report& report) { testSpeedInTheTitleOpensTheCard(report); });
  checks.add([this](Report& report) { testPanelHidesAndShowsTheTitlesOfAllTheAltos(report); });
  checks.add([this](Report& report) { testHiddenTitleShowsUnderThePointer(report); });
}

std::unique_ptr<Room> AltoTitleChecks::roomOfOne() const {
  return roomOf(ONE_ALTO);
}

std::unique_ptr<Room> AltoTitleChecks::roomOf(const std::string& altos) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/titled.json", App::withoutPROMs({ { "**/rooms/titled.json", Route::fulfill(200, "application/json", altos) } }), App::InitScripts{ { READ_TITLES, JSON() } });
  room->statusOnceSettled();
  return room;
}

JSON AltoTitleChecks::told(const Room& room, const std::string& place) {
  return room.page().evaluate(TOLD_TITLE, JSON::parse(place));
}

bool AltoTitleChecks::isNear(const JSON& pixels, double expected) {
  return std::abs(pixels.asNumber() - expected) <= 0.6;
}

double AltoTitleChecks::rightOf(const JSON& box) {
  return box["x"].asNumber() + box["width"].asNumber();
}

double AltoTitleChecks::bottomOf(const JSON& box) {
  return box["y"].asNumber() + box["height"].asNumber();
}

void AltoTitleChecks::testTitleShowsTheSpeedOfEveryAltoFocusedOrNot(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the title of each Alto shows its speed")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { READ_TITLES, JSON() } }, LARGE_WINDOW);
  room.statusOnceSettled();
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().waitedForFunction("() => [0, 1].every(machine => document.querySelectorAll('#altoTitle' + machine + ' .bar').length >= 2)", JSON(), App::SPEED_TIMEOUT_MILLIS);
  const JSON       shown = room.page().evaluate("() => [0, 1].map(window.interimTitleOf)");
  const std::regex figure(u8"\\d+\\.\\d\\d×");
  bool             all = shown.size() == 2;
  for (const JSON& title : shown.items()) {
    all = all && title["bars"].size() >= 2 && std::regex_match(title["figure"]["text"].asString(), figure);
  }
  report.check("room: the title of each Alto, focused or not, when it is not a thumbnail, shows a bar for each second and its speed now, as \"0.82×\"", all, shown.stringify());
  room.checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleDrawsABarForEachSecondAndDotsAtTheirAverage(Report& report) const {
  const auto  room  = roomOfOne();
  const JSON  shown = told(*room, LONG_TITLE);
  const JSON& bars  = shown["bars"];
  const JSON& chart = shown["chart"];
  report.check("room: the bars of a title are as high as their part of real time, stand on one line, 3 pixels apart, the newest at the end",
               bars.size() == 3 && isNear(bars[0]["height"], 3.5) && isNear(bars[1]["height"], 14) && isNear(bars[1]["x"], bars[0]["x"].asNumber() + 3) && isNear(bars[0]["width"], 2) &&
                 std::abs(bottomOf(bars[0]) - bottomOf(bars[1])) <= 0.6 && std::abs(rightOf(bars[2]) - rightOf(chart)) <= 0.6 && isNear(chart["width"], 119),
               shown.stringify());
  report.check("room: a bar below real time is red, one at real time light blue, and so is the speed now", bars[0]["colour"] == JSON(App::LIGHT_RED) && bars[1]["colour"] == JSON(ACCENT) && shown["figure"]["colour"] == JSON(ACCENT), shown.stringify());
  report.check("room: the dots of a title cross all its bars at their average", isNear(shown["average"]["width"], 119) && std::abs(bottomOf(chart) - bottomOf(shown["average"]) - 0.75 * 14) <= 1, shown.stringify());
  report.check("room: the title with its speed is 36 pixels high", shown["title"]["height"] == JSON(36), shown.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleTurnsItsSpeedWithItsName(Report& report) const {
  const auto  room  = roomOfOne();
  const JSON  shown = told(*room, TURNED);
  const JSON& bars  = shown["bars"];
  report.check("room: in a turned title the speed turns with the name: it reads upwards, the time goes up and the bars grow to the left",
               bars.size() == 3 && shown["title"]["width"] == JSON(36) && isNear(bars[0]["width"], 3.5) && isNear(bars[1]["width"], 14) && isNear(bars[1]["y"], bars[0]["y"].asNumber() - 3) &&
                 std::abs(rightOf(bars[0]) - rightOf(bars[1])) <= 0.6 && shown["label"]["y"].asNumber() > shown["chart"]["y"].asNumber() && shown["chart"]["y"].asNumber() > shown["figure"]["y"].asNumber() &&
                 std::abs(rightOf(shown["chart"]) - rightOf(shown["average"]) - 0.75 * 14) <= 1,
               shown.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleIsAsLongAsTheShortSideOfItsScreen(Report& report) const {
  const auto room   = roomOfOne();
  const JSON across = told(*room, LONG_TITLE);
  report.check("room: a title is as long as it is told, with its name at the start and its icon at the end",
               isNear(across["title"]["width"], 600) && across["label"]["x"].asNumber() - across["title"]["x"].asNumber() < 40 && std::abs(rightOf(across["alone"]) - rightOf(across["title"])) <= 0.6 && std::abs(rightOf(across["figure"]) + 8 - across["alone"]["x"].asNumber()) <= 0.6,
               across.stringify());
  const JSON up = told(*room, TURNED);
  report.check("room: a turned title too, with its name at the bottom and its icon at the top",
               isNear(up["title"]["height"], 600) && bottomOf(up["title"]) - bottomOf(up["label"]) < 40 && isNear(up["alone"]["y"], up["title"]["y"].asNumber()),
               up.stringify());
  const JSON sides = room->page().evaluate("() => Module.roomPlacement().machines.map(machine => ({ screen: machine.screen, title: machine.title, turned: machine.turned }))");
  bool       all   = sides.size() == 1;
  for (const JSON& machine : sides.items()) {
    const JSON& length = machine["title"][machine["turned"] == JSON(true) ? "height" : "width"];
    all = all && isNear(length, std::min(machine["screen"]["width"].asNumber(), machine["screen"]["height"].asNumber()));
  }
  report.check("room: the title of an Alto is as long as the short side of its screen, turned or not", all, sides.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleShowsTheBarsThatFit(Report& report) const {
  const auto   room  = roomOf(LONG_NAME);
  const JSON   shown = room->page().evaluate(TOLD_FORTY, JSON::parse(MIDDLE));
  const double bars  = static_cast<double>(shown["bars"].size());
  report.check("room: a title with a long name shows the newest bars, the ones that fit whole, with the dots at their average",
               bars > 5 && bars < 40 && isNear(shown["chart"]["width"], 3 * bars - 1) && isNear(shown["title"]["width"], 450) && shown["bars"][shown["bars"].size() - 1]["colour"] == JSON(ACCENT) &&
                 std::abs(bottomOf(shown["chart"]) - bottomOf(shown["average"]) - (5 + 0.25 * (bars - 5)) / bars * 14) <= 1,
               shown.stringify());
  const JSON longer = room->page().evaluate(TOLD_FORTY, JSON::parse(LONG_TITLE));
  report.check("room: a long title shows 40 bars", longer["bars"].size() == 40 && isNear(longer["chart"]["width"], 119), longer.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testShortTitleKeepsOnlyTheName(Report& report) const {
  const auto room  = roomOfOne();
  const JSON brief = told(*room, SHORT_TITLE);
  report.check("room: a short title, as that of a thumbnail, shows the name without the speed", brief["chart"]["width"] == JSON(0) && brief["figure"]["width"] == JSON(0) && brief["label"]["width"].asNumber() > 0, brief.stringify());
  const JSON again = told(*room, LONG_TITLE);
  report.check("room: the speed comes back when the title has room for it", isNear(again["chart"]["width"], 119) && again["figure"]["width"].asNumber() > 0, again.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleSetsTheNameApartFromTheSpeed(Report& report) const {
  const auto room  = roomOfOne();
  const JSON shown = told(*room, LONG_TITLE);
  report.check("room: the name in a title is bold and a little bigger than the speed", shown["label"]["weight"] == JSON(700) && shown["label"]["size"].asNumber() > shown["figure"]["size"].asNumber() && shown["figure"]["weight"] == JSON(400), shown.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testTitleNamesTheSnapshotUnderTheAlto(Report& report) const {
  const auto room  = roomOfOne();
  const JSON plain = told(*room, LONG_TITLE);
  room->page().evaluate("() => { document.querySelector('#altoTitle0 .snapshot').textContent = 'Song for two voices'; }");
  const std::string named  = "() => { const box = document.querySelector('#altoTitle0 .snapshot').getBoundingClientRect(); return { x: box.x, y: box.y, width: box.width, height: box.height }; }";
  const JSON        titled = told(*room, LONG_TITLE);
  const JSON        name   = room->page().evaluate(named);
  report.check("room: the name of the snapshot goes under that of the Alto, inside a title as high as without it, and the speed stays",
               titled["title"] == plain["title"] && name["y"].asNumber() >= titled["label"]["y"].asNumber() + 15 && name["y"].asNumber() + name["height"].asNumber() <= bottomOf(titled["title"]) && titled["label"]["y"].asNumber() >= titled["title"]["y"].asNumber() && titled["bars"].size() == 3,
               JSON::array({ plain, titled, name }).stringify());
  told(*room, TURNED);
  const JSON turned = room->page().evaluate(named);
  report.check("room: in a turned title the name of the snapshot turns too", turned["height"].asNumber() > turned["width"].asNumber(), turned.stringify());
  told(*room, THUMBNAIL);
  const JSON thumbnail = room->page().evaluate(named);
  report.check("room: the title of a thumbnail has no room for the name of the snapshot", thumbnail["height"] == JSON(0), thumbnail.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testSpeedInTheTitleOpensTheCard(Report& report) const {
  const auto room = roomOfOne();
  told(*room, LONG_TITLE);
  room->page().click("#altoTitle0 .bars");
  const JSON open = room->page().evaluate("() => document.getElementById('altoCard0').checkVisibility()");
  report.check("room: a click on the speed in a title opens the card of its Alto, as one on the name", open == JSON(true), open.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testPanelHidesAndShowsTheTitlesOfAllTheAltos(Report& report) const {
  const auto room    = roomOf(TWO_ALTOS);
  const JSON both    = JSON::array({ true, true });
  const JSON neither = JSON::array({ false, false });
  const JSON atStart = room->page().evaluate(SHOWN);
  const JSON screens = room->screenBoxes();
  const JSON moving  = room->page().evaluate(MOVES);
  room->page().click("#roomAppearance summary");
  room->page().click("#roomTitles");
  const JSON hidden = room->page().evaluate(SHOWN);
  report.check("room: the title bars show until the panel hides them all", atStart == both && hidden == neither, JSON::array({ atStart, hidden }).stringify());
  const JSON slides = room->page().evaluate(MOVES);
  report.check("room: the screens slide when the title bars hide", moving == JSON(false) && slides == JSON(true), JSON::array({ moving, slides }).stringify());
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON withoutTitles = room->screenBoxes();
  const bool movedOnly     = !(withoutTitles == screens) && withoutTitles[0]["width"] == screens[0]["width"] && withoutTitles[1]["height"] == screens[1]["height"];
  report.check("room: without the title bars the screens go to other places, as large as with them", movedOnly, JSON::array({ screens, withoutTitles }).stringify());
  room->page().click("#roomTitles");
  const JSON again = room->page().evaluate(SHOWN);
  room->page().waitForTimeout(MOVE_MILLIS);
  report.check("room: the panel shows the title bars again, with the screens back in their places", again == both && room->screenBoxes() == screens, again.stringify());
  room->checkNoPageErrors(report);
}

void AltoTitleChecks::testHiddenTitleShowsUnderThePointer(Report& report) const {
  const auto room = roomOfOne();
  room->page().click("#roomAppearance summary");
  room->page().click("#roomTitles");
  const JSON away = room->page().evaluate(SHOWN);
  room->page().click("#altoTitle0 .label");
  const JSON underThePointer = room->page().evaluate(SHOWN);
  report.check("room: a hidden title bar shows only while the pointer is over its place", away == JSON::array({ false }) && underThePointer == JSON::array({ true }), JSON::array({ away, underThePointer }).stringify());
  const std::string isAlone = "() => Module.roomPlacement().alone";
  room->page().click("#altoTitle0 .alone");
  const JSON alone = room->page().evaluate(isAlone);
  room->page().click("#altoTitle0 .alone");
  const JSON back = room->page().evaluate(isAlone);
  report.check("room: the icon of a hidden title bar leaves its Alto alone and brings the room back", alone == JSON(true) && back == JSON(false), JSON::array({ alone, back }).stringify());
  room->checkNoPageErrors(report);
}
