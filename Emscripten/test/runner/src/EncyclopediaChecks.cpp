#include "EncyclopediaChecks.hpp"

#include "App.hpp"
#include "Route.hpp"


const std::string EncyclopediaChecks::HAS_A_TITLE = "() => document.querySelector('#encyclopedia h1') !== null";
const std::string EncyclopediaChecks::SHOWN = R"js(() => {
  const close = document.getElementById('closeEncyclopedia').getBoundingClientRect();
  return {
    heading:   document.querySelector('#encyclopedia h1').textContent,
    title:     document.title,
    address:   location.pathname + location.search,
    closeLeft: close.left <= innerWidth / 4 && close.top <= 24,
    tryIt:     Array.from(document.querySelectorAll('.masthead .tryIt')).map(link => link.textContent + ' ' + link.getAttribute('href') + ' ' + link.target),
    overflows: document.documentElement.scrollWidth > innerWidth
  };
})js";
const std::string EncyclopediaChecks::PICTURES_ARE_LOADED = "() => { const pictures = Array.from(document.querySelectorAll('#encyclopedia img')); return pictures.length > 0 && pictures.every(picture => picture.complete && picture.naturalWidth === Number(picture.getAttribute('width'))); }";
const std::string EncyclopediaChecks::STORIES_ON_THE_CARDS = R"js(() => Array.from(document.querySelectorAll('#rooms > li, #runs > li')).map(card =>
  Array.from(card.querySelectorAll('.traits > a.story:first-child')).map(link => link.textContent + ' ' + link.getAttribute('href'))))js";
const std::string EncyclopediaChecks::FILTERED = R"js(() => {
  const filter = document.querySelector('#filters button[data-filter=encyclopedia]');
  return {
    title:  filter.textContent,
    drawn:  getComputedStyle(filter.querySelector('.icons span'), '::before').maskImage.startsWith('url('),
    chosen: filter.getAttribute('aria-pressed') === 'true',
    names:  Array.from(document.querySelectorAll('.cards h2')).map(title => title.textContent)
  };
})js";
const std::string EncyclopediaChecks::STORY_IN_THE_DESCRIPTION = "() => { const link = document.querySelector('#roomDescriptionText a.entry'); return link === null ? null : link.getAttribute('href') + ' ' + link.target; }";
const std::string EncyclopediaChecks::STORY_IN_THE_HEADER = R"js(() => {
  const story = document.getElementById('roomStory');
  return story === null ? { seen: false, overflows: false } : {
    name:      story.getAttribute('aria-label') || story.textContent.trim(),
    leads:     story.getAttribute('href') + ' ' + story.target,
    seen:      story.checkVisibility(),
    overflows: document.documentElement.scrollWidth > innerWidth
  };
})js";
const std::string EncyclopediaChecks::LOOK = R"js(() => {
  const styleOf = selector => getComputedStyle(document.querySelector('#encyclopedia ' + selector));
  const visited = Array.from(document.styleSheets).flatMap(sheet => Array.from(sheet.cssRules)).filter(rule => (rule.selectorText || '').includes(':visited'));
  return {
    ground:         getComputedStyle(document.body).backgroundColor,
    groundPicture:  getComputedStyle(document.body).backgroundImage,
    page:           getComputedStyle(document.getElementById('encyclopedia')).backgroundColor,
    tab:            styleOf('.tab').backgroundColor + ' ' + styleOf('.tab').color,
    link:           styleOf('section p > a').color + ' ' + styleOf('section p > a').textDecorationLine,
    visitedAsOther: visited.length > 0
  };
})js";
const std::string EncyclopediaChecks::EXPECTED_LOOK = R"json({"ground":"rgb(230, 219, 192)","groundPicture":"none","page":"rgb(255, 255, 255)","tab":"rgb(138, 180, 255) rgb(18, 20, 23)","link":"rgb(18, 20, 23) underline","visitedAsOther":false})json";
const std::string EncyclopediaChecks::LIST = "/app/encyclopedia.html";
const std::string EncyclopediaChecks::PYGMALION = "/app/encyclopedia.html?entry=pygmalion";
const std::string EncyclopediaChecks::PEOPLE = "/app/encyclopedia.html?entry=people";
const std::map<std::string, std::string> EncyclopediaChecks::PAGES_OF_PERSONS = { { "kay", "Alan Kay" }, { "thacker", "Chuck Thacker" }, { "lampson", "Butler Lampson" }, { "tesler", "Larry Tesler" }, { "ingalls", "Dan Ingalls" }, { "goldberg", "Adele Goldberg" }, { "warnock", "John Warnock" } };

EncyclopediaChecks::EncyclopediaChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void EncyclopediaChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testTheLobbyLeadsToTheEncyclopediaAndBack(report); });
  checks.add([this](Report& report) { testAPhoneHasTheEncyclopediaInTheHeaderOfTheLobby(report); });
  checks.add([this](Report& report) { testAnEntryShowsItsStoryWithItsPictures(report); });
  checks.add([this](Report& report) { testThePageOfThePeopleOffersNoDemoInItsHeader(report); });
  checks.add([this](Report& report) { testThePageOfAPersonShowsTheScreensOfTheirDemos(report); });
  checks.add([this](Report& report) { testThePagesAreBlackAndWhiteOnBeigeWithALightBlueTab(report); });
  checks.add([this](Report& report) { testAnEntryNobodyWroteIsTheList(report); });
  checks.add([this](Report& report) { testTheCardOfADemoWithAnEntryLeadsToItsStory(report); });
  checks.add([this](Report& report) { testTheHelpOfADemoWithAnEntryLeadsToItsStory(report); });
  checks.add([this](Report& report) { testTheHeaderOfADemoLeadsToItsStoryOnlyWhenItHasOne(report); });
}

std::unique_ptr<Page> EncyclopediaChecks::open(const std::string& address, const Device& device) const {
  auto page = _tests.newPage(device);
  page->goTo(address);
  page->waitedForFunction(HAS_A_TITLE, JSON(), App::STATUS_TIMEOUT_MILLIS);
  return page;
}

void EncyclopediaChecks::checkNoPageErrors(Report& report, const Page& page) {
  report.check("encyclopedia: no page errors", page.errors().empty(), BrowserTests::json(page.errors()));
}

void EncyclopediaChecks::testTheLobbyLeadsToTheEncyclopediaAndBack(Report& report) const {
  auto page = _tests.newPage();
  page->goTo("/app/");
  page->click("#openEncyclopedia");
  page->waitedForFunction(HAS_A_TITLE, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON list = page->evaluate(SHOWN);
  report.check("encyclopedia: Encyclopedia, in the header of the lobby, opens the list of the entries, with a × at its top left",
               list["heading"] == JSON("Encyclopedia") && list["address"] == JSON(LIST) && list["closeLeft"] == JSON(true) && list["tryIt"] == JSON::array({}), list.stringify());
  page->click("#encyclopedia a.entry");
  page->waitedForFunction("() => document.querySelector('#encyclopedia h1') !== null && location.search !== ''", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON entry = page->evaluate(SHOWN);
  page->click("#closeEncyclopedia");
  page->waitedForFunction("() => location.search === ''", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON back = page->evaluate("() => location.pathname");
  page->click("#closeEncyclopedia");
  page->waitedForFunction("() => document.getElementById('openEncyclopedia') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON lobby = page->evaluate("() => location.pathname");
  report.check("encyclopedia: the × of an entry goes to the list, and that of the list to the lobby",
               entry["address"].asString().rfind(LIST + "?entry=", 0) == 0 && back == JSON(LIST) && lobby == JSON("/app/"), JSON::array({ entry, back, lobby }).stringify());
  checkNoPageErrors(report, *page);
}

void EncyclopediaChecks::testAPhoneHasTheEncyclopediaInTheHeaderOfTheLobby(Report& report) const {
  auto page = _tests.newPage(Device::window(375, 667));
  page->goTo("/app/");
  const JSON lobby = page->evaluate("() => ({ overflows: document.documentElement.scrollWidth > innerWidth, inTheHeader: document.getElementById('openEncyclopedia').checkVisibility() })");
  page->click("#openEncyclopedia");
  page->waitedForFunction(HAS_A_TITLE, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = page->evaluate(SHOWN);
  report.check("encyclopedia: a phone has it in the header of the lobby too",
               lobby == JSON::object({ { "overflows", false }, { "inTheHeader", true } }) && shown["address"] == JSON(LIST) && shown["overflows"] == JSON(false), JSON::object({ { "lobby", lobby }, { "shown", shown } }).stringify());
  checkNoPageErrors(report, *page);
}

void EncyclopediaChecks::testAnEntryShowsItsStoryWithItsPictures(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::window(375, 667) }) {
    const auto page  = open(PYGMALION, device);
    const bool drawn = page->waitedForFunction(PICTURES_ARE_LOADED, JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON shown = page->evaluate(SHOWN);
    report.check("encyclopedia: an entry shows its story with every picture, each of the size it says, and no sideways scrolling",
                 drawn && shown["heading"] == JSON("Pygmalion") && shown["title"] == JSON("Pygmalion - Encyclopedia") && shown["overflows"] == JSON(false), shown.stringify());
    report.check("encyclopedia: the header of an entry opens its demo in another tab, so that the reading keeps its place",
                 shown["tryIt"] == JSON::array({ JSON("Try Pygmalion room.html?room=runs/pygmalion.json _blank") }), shown.stringify());
    checkNoPageErrors(report, *page);
  }
}

void EncyclopediaChecks::testThePageOfThePeopleOffersNoDemoInItsHeader(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::window(375, 667) }) {
    const auto page  = open(PEOPLE, device);
    const JSON shown = page->evaluate(SHOWN);
    report.check("encyclopedia: the page of the people, which has the demos of many, offers none in its header, and has no sideways scrolling",
                 shown["title"] == JSON("People - Encyclopedia") && shown["tryIt"] == JSON::array({}) && shown["overflows"] == JSON(false), shown.stringify());
    checkNoPageErrors(report, *page);
  }
}

void EncyclopediaChecks::testThePageOfAPersonShowsTheScreensOfTheirDemos(Report& report) const {
  for (const auto& [entry, name] : PAGES_OF_PERSONS) {
    for (const Device& device : { Device::window(1280, 800), Device::window(375, 667) }) {
      const auto page  = open(LIST + "?entry=" + entry, device);
      const bool drawn = page->waitedForFunction(PICTURES_ARE_LOADED, JSON(), App::STATUS_TIMEOUT_MILLIS);
      const JSON shown = page->evaluate(SHOWN);
      report.check("encyclopedia: the page of " + name + " shows the screens of their demos, each of the size it says, and has no sideways scrolling",
                   drawn && shown["title"] == JSON(name + " - Encyclopedia") && shown["overflows"] == JSON(false), shown.stringify());
      checkNoPageErrors(report, *page);
    }
  }
}

void EncyclopediaChecks::testThePagesAreBlackAndWhiteOnBeigeWithALightBlueTab(Report& report) const {
  const auto page = open(PYGMALION);
  const JSON look = page->evaluate(LOOK);
  report.check("encyclopedia: a story is a white page on the beige of the case of the Alto, its tab light blue, its links black and underlined, visited or not", look.stringify() == EXPECTED_LOOK, look.stringify());
  checkNoPageErrors(report, *page);
}

void EncyclopediaChecks::testAnEntryNobodyWroteIsTheList(Report& report) const {
  for (const std::string name : { "calculator", "../about", "" }) {
    const auto page  = open(LIST + "?entry=" + name);
    const JSON shown = page->evaluate(SHOWN);
    report.check("encyclopedia: the entry \"" + name + "\", which nobody wrote, is the list", shown["heading"] == JSON("Encyclopedia"), shown.stringify());
    checkNoPageErrors(report, *page);
  }
}

void EncyclopediaChecks::testTheCardOfADemoWithAnEntryLeadsToItsStory(Report& report) const {
  auto page = _tests.newPage();
  for (const auto& [glob, route] : App::withoutPROMs({
    { "**/runs/index.json", Route::fulfill(200, "application/json", R"json(["plain.json","told.json"])json") },
    { "**/runs/plain.json", App::servedRun(JSON::parse(R"json({"name":"Plain","drive0":null})json")) },
    { "**/runs/told.json", App::servedRun(JSON::parse(R"json({"name":"Told","entry":"pygmalion","backport":"full","drive0":null})json")) },
    { "**/rooms/index.json", Route::fulfill(200, "application/json", R"json(["room.json"])json") },
    { "**/rooms/room.json", Route::fulfill(200, "application/json", R"json({"name":"Room","entry":"pygmalion","machines":[{"label":"One","drive0":null}]})json") }
  })) {
    page->route(glob, route);
  }
  page->goTo("/app/");
  page->waitedForFunction("() => document.querySelectorAll('#runs > li').length >= 2", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON stories = page->evaluate(STORIES_ON_THE_CARDS);
  report.check("encyclopedia: the card of a room or of a run with an entry has first a link to it, and no other card",
               stories.stringify() == R"json([["Its story encyclopedia.html?entry=pygmalion"],[],["Its story encyclopedia.html?entry=pygmalion"]])json", stories.stringify());
  page->click("#filters button[data-filter=encyclopedia]");
  const JSON filtered = page->evaluate(FILTERED);
  report.check("encyclopedia: the filter Encyclopedia of the lobby, with a drawing of its own, shows only the rooms and the runs with an entry",
               filtered.stringify() == R"json({"title":"Encyclopedia","drawn":true,"chosen":true,"names":["Room","Told"]})json", filtered.stringify());
  page->click("#runs a.story");
  page->waitedForFunction(HAS_A_TITLE, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = page->evaluate(SHOWN);
  report.check("encyclopedia: a click on that link reads the story, and does not open the demo as the rest of the card does", shown["address"] == JSON(PYGMALION), shown.stringify());
  checkNoPageErrors(report, *page);
}

void EncyclopediaChecks::testTheHelpOfADemoWithAnEntryLeadsToItsStory(Report& report) const {
  auto page = _tests.newPage();
  for (const auto& [glob, route] : App::withoutPROMs()) {
    page->route(glob, route);
  }
  page->goTo("/app/room.html?room=runs/pygmalion.json");
  page->waitedForFunction("() => document.querySelector('#roomDescriptionText a.entry') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON story = page->evaluate(STORY_IN_THE_DESCRIPTION);
  report.check("encyclopedia: the description of a demo with an entry leads to it in another tab, so the Alto keeps running", story == JSON("encyclopedia.html?entry=pygmalion _blank"), story.stringify());
  page->evaluate("() => openThePanel()");
  const JSON button = page->evaluate(STORY_IN_THE_HEADER);
  report.check("encyclopedia: the header of the panel of that demo leads to its entry too, in another tab",
               button.stringify() == R"json({"name":"Its story","leads":"encyclopedia.html?entry=pygmalion _blank","seen":true,"overflows":false})json", button.stringify());
  const JSON kept = page->evaluate("() => { introduceTheRoom(room.url, room.text.replace('\"entry\"', '\"formerly\"'), FROM_SCRATCH); return !document.getElementById('roomStory').hidden; }");
  report.check("encyclopedia: a snapshot made before its demo had an entry keeps that button", kept == JSON(true), kept.stringify());
  checkNoPageErrors(report, *page);
}

void EncyclopediaChecks::testTheHeaderOfADemoLeadsToItsStoryOnlyWhenItHasOne(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::window(375, 667) }) {
    for (const bool told : { true, false }) {
      auto page = _tests.newPage(device);
      for (const auto& [glob, route] : App::withoutPROMs({ { "**/rooms/room.json", Route::fulfill(200, "application/json", std::string("{\"name\":\"Room\",") + (told ? "\"entry\":\"pygmalion\"," : "") + "\"machines\":[{\"label\":\"One\",\"drive0\":null},{\"label\":\"Two\",\"drive0\":null}]}") } })) {
        page->route(glob, route);
      }
      page->goTo("/app/room.html?room=rooms/room.json");
      page->waitedForFunction("() => document.getElementById('roomName').textContent === 'Room'", JSON(), App::STATUS_TIMEOUT_MILLIS);
      page->evaluate("() => openThePanel()");
      const JSON story = page->evaluate(STORY_IN_THE_HEADER);
      report.check(std::string("encyclopedia: the header of the panel of a room ") + (told ? "with an entry leads to it, on a phone too" : "with no entry has no such button"),
                   story["seen"] == JSON(told) && story["overflows"] == JSON(false) && (!told || story["leads"] == JSON("encyclopedia.html?entry=pygmalion _blank")), story.stringify());
      checkNoPageErrors(report, *page);
    }
  }
}
