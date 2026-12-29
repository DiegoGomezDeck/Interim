#include "MuseumChecks.hpp"

#include "App.hpp"
#include "JSON.hpp"

const std::string MuseumChecks::ADDRESS             = "/app/museum.html";
const std::string MuseumChecks::IS_SHOWN            = "() => document.querySelector('.museum h1') !== null";
const std::string MuseumChecks::IS_THE_LOBBY        = "() => document.querySelector('#interimText a.door') !== null";
const std::string MuseumChecks::PICTURES_ARE_LOADED = "() => { const pictures = Array.from(document.querySelectorAll('.museum img')); return pictures.length > 0 && pictures.every(picture => picture.complete && picture.naturalWidth === Number(picture.getAttribute('width')) && picture.naturalHeight === Number(picture.getAttribute('height'))); }";
const std::string MuseumChecks::SHOWN               = R"js(() => {
  const close  = document.getElementById('closeMuseum').getBoundingClientRect();
  const links  = Array.from(document.querySelectorAll('.museum a'));
  const pieces = Array.from(document.querySelectorAll('.inventions > li')).filter(piece => piece.querySelector('img') !== null);
  return {
    address:   location.pathname,
    heading:   document.querySelector('.museum h1').textContent,
    paper:     getComputedStyle(document.getElementById('museum')).backgroundColor,
    closeLeft: close.left <= 24 && close.top <= 24,
    ownTabs:   links.every(link => link.matches('.entry') || link.target === '_blank'),
    beside:    pieces.every(piece => piece.querySelector('img').getBoundingClientRect().left > piece.querySelector('h3').getBoundingClientRect().left),
    overflows: document.documentElement.scrollWidth > innerWidth
  };
})js";

MuseumChecks::MuseumChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void MuseumChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testTheLobbyLeadsToTheMuseumAndBack(report); });
  checks.add([this](Report& report) { testTheTextAboutInterimLeadsToTheMuseum(report); });
  checks.add([this](Report& report) { testTheMuseumShowsItsPiecesWithTheirPictures(report); });
  checks.add([this](Report& report) { testTheMuseumLeadsToTheEncyclopedia(report); });
}

std::unique_ptr<Page> MuseumChecks::open(const std::string& address, const std::string& ready, const Device& device) const {
  auto page = _tests.newPage(device);
  page->goTo(address);
  page->waitedForFunction(ready, JSON(), App::STATUS_TIMEOUT_MILLIS);
  return page;
}

void MuseumChecks::checkNoPageErrors(Report& report, const Page& page) {
  report.check("museum: no page errors", page.errors().empty(), BrowserTests::json(page.errors()));
}

void MuseumChecks::testTheLobbyLeadsToTheMuseumAndBack(Report& report) const {
  const auto page = open("/app/", IS_THE_LOBBY);
  page->click("#openMuseum");
  page->waitedForFunction(IS_SHOWN, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = page->evaluate(SHOWN);
  page->click("#closeMuseum");
  page->waitedForFunction(IS_THE_LOBBY, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON back = page->evaluate("() => location.pathname");
  report.check("museum: its button in the lobby opens it, and the × at its top left goes back to the lobby",
               shown["address"] == JSON(ADDRESS) && shown["heading"] == JSON("A museum you can use") && shown["closeLeft"] == JSON(true) && back == JSON("/app/"), JSON::array({ shown, back }).stringify());
  checkNoPageErrors(report, *page);
}

void MuseumChecks::testTheTextAboutInterimLeadsToTheMuseum(Report& report) const {
  const auto page = open("/app/", IS_THE_LOBBY);
  page->click("#openInterim");
  page->click("#aboutInterim a.door[href='museum.html']");
  report.check("museum: its door in the text about Interim opens it", page->waitedForFunction(IS_SHOWN, JSON(), App::STATUS_TIMEOUT_MILLIS), page->evaluate("() => location.pathname").stringify());
  checkNoPageErrors(report, *page);
}

void MuseumChecks::testTheMuseumShowsItsPiecesWithTheirPictures(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::window(520, 700), Device::window(375, 667) }) {
    const auto page  = open(ADDRESS, IS_SHOWN, device);
    const bool drawn = page->waitedForFunction(PICTURES_ARE_LOADED, JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON shown = page->evaluate(SHOWN);
    report.check("museum: a white page with every picture, each of the size it says and at the right of its text, and no sideways scrolling",
                 drawn && shown["paper"] == JSON("rgb(255, 255, 255)") && shown["beside"] == JSON(true) && shown["overflows"] == JSON(false), shown.stringify());
    report.check("museum: every link but those to the Encyclopedia opens in a tab of its own", shown["ownTabs"] == JSON(true), shown.stringify());
    checkNoPageErrors(report, *page);
  }
}

void MuseumChecks::testTheMuseumLeadsToTheEncyclopedia(Report& report) const {
  const auto page = open(ADDRESS, IS_SHOWN);
  page->click(".museum a.entry");
  const bool shown = page->waitedForFunction("() => document.querySelector('#encyclopedia h1') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("museum: its link to the Encyclopedia opens it", shown, page->evaluate("() => location.pathname").stringify());
  checkNoPageErrors(report, *page);
}
