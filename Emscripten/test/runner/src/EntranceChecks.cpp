#include "EntranceChecks.hpp"

#include "MarkedPage.hpp"
#include "RoomWithOwnROMs.hpp"

#include <algorithm>


const std::string              EntranceChecks::LOBBY     = "/app/";
const std::string              EntranceChecks::ENTER     = "#entrance button";
const std::string              EntranceChecks::IS_READY  = "() => document.querySelector('#entrance[open] button') !== null";
const std::string              EntranceChecks::IS_OPEN   = "() => document.querySelector('#entrance[open]') !== null";
const std::string              EntranceChecks::IS_GONE   = "() => document.getElementById('entrance') === null";
const std::vector<std::string> EntranceChecks::ADDRESSES = { LOBBY, "/app/room.html?room=runs/prime-sieve.json", "/app/museum.html", "/app/encyclopedia.html", "/app/encyclopedia.html?entry=pygmalion" };
const std::string              EntranceChecks::SHOWN     = R"js(() => {
  const entrance = document.getElementById('entrance').getBoundingClientRect();
  return {
    covers:   entrance.left <= 0 && entrance.top <= 0 && entrance.right >= innerWidth && entrance.bottom >= innerHeight,
    title:    document.querySelector('#entrance h1').textContent,
    folded:   !document.querySelector('#entrance details').open,
    buttons:  document.querySelectorAll('#entrance button').length,
    focused:  document.activeElement === document.querySelector('#entrance button')
  };
})js";
const std::string              EntranceChecks::FITS      = R"js(() => {
  const button = document.querySelector('#entrance button').getBoundingClientRect();
  const text   = document.querySelector('#entrance .entranceText');
  return {
    button:   button.top >= 0 && button.bottom <= innerHeight && button.left >= 0 && button.right <= innerWidth && button.height >= 44,
    apart:    text.getBoundingClientRect().bottom <= button.top,
    sideways: text.scrollWidth > text.clientWidth || document.getElementById('entrance').scrollWidth > innerWidth
  };
})js";
const std::string              EntranceChecks::BLOCK_THE_STORAGE = "() => Object.defineProperty(window, 'localStorage', { get: () => { throw new DOMException('blocked', 'SecurityError'); } })";

EntranceChecks::EntranceChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void EntranceChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testEveryPublicPageAsksFirst(report); });
  checks.add([this](Report& report) { testAVisitorEntersOnlyOnce(report); });
  checks.add([this](Report& report) { testARoomFetchesNothingToRunBeforeTheVisitorEnters(report); });
  checks.add([this](Report& report) { testOnlyItsButtonOpensTheWay(report); });
  checks.add([this](Report& report) { testAVisitorWhoseBrowserKeepsNothingEntersToo(report); });
  checks.add([this](Report& report) { testFitsInEveryWindow(report); });
  checks.add([this](Report& report) { testSaysItWhenItsTextDoesNotCome(report); });
  checks.add([this](Report& report) { testACopyThatIsNotPublicAsksNothing(report); });
}

std::unique_ptr<Page> EntranceChecks::newPublicPage(const Device& device, const App::Routes& routes) const {
  const std::string isPublic = "data-public";
  auto              page     = _tests.newPage(device);
  page->route("**/app/", MarkedPage::with(_tests.build(), "index.html", isPublic));
  for (const std::string name : { "room.html", "museum.html", "encyclopedia.html" }) {
    page->route("**/" + name + "**", MarkedPage::with(_tests.build(), name, isPublic));
  }
  for (const auto& route : routes) {
    page->route(route.first, route.second);
  }
  return page;
}

std::unique_ptr<Page> EntranceChecks::openPublic(const std::string& address, const Device& device, const App::Routes& routes) const {
  auto page = newPublicPage(device, routes);
  page->goTo(address);
  return page;
}

bool EntranceChecks::isAsked(const Page& page) {
  return page.waitedForFunction(IS_READY, JSON(), App::STATUS_TIMEOUT_MILLIS);
}

void EntranceChecks::enter(const Page& page) {
  page.click(ENTER);
  page.waitedForFunction(IS_GONE, JSON(), App::STATUS_TIMEOUT_MILLIS);
}

void EntranceChecks::checkNoPageErrors(Report& report, const Page& page) {
  report.check("entrance: no page errors", page.errors().empty(), BrowserTests::json(page.errors()));
}

void EntranceChecks::testEveryPublicPageAsksFirst(Report& report) const {
  const JSON expected = JSON::parse(R"json({"covers":true,"title":"A Xerox Alto in your browser","folded":true,"buttons":1,"focused":true})json");
  for (const std::string& address : ADDRESSES) {
    const auto page  = openPublic(address);
    const bool asked = isAsked(*page);
    const JSON shown = asked ? page->evaluate(SHOWN) : JSON();
    report.check("entrance: " + address + " of the public site is behind the whole screen of the entrance, with its notice folded and one button, which has the focus", shown == expected, shown.stringify());
    if (asked) {
      enter(*page);
    }
    const JSON there = page->evaluate("() => location.pathname + location.search");
    report.check("entrance: its button leads to " + address, asked && page->evaluate(IS_GONE) == JSON(true) && there == JSON(address), there.stringify());
    checkNoPageErrors(report, *page);
  }
}

void EntranceChecks::testAVisitorEntersOnlyOnce(Report& report) const {
  const auto page  = openPublic(LOBBY);
  const bool asked = isAsked(*page);
  if (asked) {
    enter(*page);
  }
  std::vector<std::string> askedAgain;
  for (const std::string& address : ADDRESSES) {
    page->goTo(address);
    if (page->evaluate(IS_GONE) == JSON(false)) {
      askedAgain.push_back(address);
    }
  }
  report.check("entrance: whoever entered once is not asked again, on any page", asked && askedAgain.empty(), BrowserTests::json(askedAgain));
}

void EntranceChecks::testARoomFetchesNothingToRunBeforeTheVisitorEnters(Report& report) const {
  const auto page  = openPublic("/app/room.html" + RoomWithOwnROMs::QUERY, Device::window(1280, 800), RoomWithOwnROMs::served());
  const bool asked = isAsked(*page);
  page->waitForFunction("() => window.interimReady === true");
  page->waitForNetworkIdle();
  const std::vector<std::string> before = RoomWithOwnROMs::romsFetchedBy(*page);
  report.check("entrance: a link to a room fetches no ROM before the visitor enters", asked && before.empty(), BrowserTests::json(before));
  if (asked) {
    enter(*page);
  }
  const bool runs = page->waitedForFunction("() => [0, 1, 2].every(machine => Module.roomCycles(machine) > 0)", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  report.check("entrance: the room of the link runs once the visitor enters", asked && runs, App::withCycles(page->textContent("#roomStatus"), *page));
  checkNoPageErrors(report, *page);
}

void EntranceChecks::testOnlyItsButtonOpensTheWay(Report& report) const {
  const auto page  = openPublic(LOBBY);
  const bool asked = isAsked(*page);
  for (int press = 0; press < 3; press++) {
    page->keyDown("Escape");
    page->keyUp("Escape");
  }
  report.check("entrance: Escape does not go past it", asked && page->waitedForFunction(IS_OPEN, JSON(), App::STATUS_TIMEOUT_MILLIS), page->evaluate(IS_OPEN).stringify());
}

void EntranceChecks::testAVisitorWhoseBrowserKeepsNothingEntersToo(Report& report) const {
  const auto page = newPublicPage(Device::window(1280, 800));
  page->addInitScript(BLOCK_THE_STORAGE);
  page->goTo(LOBBY);
  const bool asked = isAsked(*page);
  if (asked) {
    enter(*page);
  }
  report.check("entrance: a browser that keeps nothing lets the visitor in", asked && page->evaluate(IS_GONE) == JSON(true), page->evaluate(IS_OPEN).stringify());
  checkNoPageErrors(report, *page);
}

void EntranceChecks::testFitsInEveryWindow(Report& report) const {
  const JSON          expected = JSON::parse(R"json({"button":true,"apart":true,"sideways":false})json");
  std::vector<Device> devices  = Device::PHONES;
  devices.push_back(Device::window(1280, 800));
  devices.push_back(Device::window(375, 400));
  for (const Device& device : devices) {
    const auto page   = openPublic(LOBBY, device);
    const bool asked  = isAsked(*page);
    const JSON folded = asked ? page->evaluate(FITS) : JSON();
    if (asked) {
      page->click("#entrance summary");
    }
    const JSON whole = asked ? page->evaluate(FITS) : JSON();
    report.check("entrance: its button is always in sight, also under the whole notice (" + device.name() + ")", folded == expected && whole == expected, JSON::array({ folded, whole }).stringify());
  }
}

void EntranceChecks::testSaysItWhenItsTextDoesNotCome(Report& report) const {
  const auto page = openPublic(LOBBY, Device::window(1280, 800), { { "**/entrance.html", Route::notFound() } });
  const bool said = page->waitedForFunction("() => { const entrance = document.querySelector('#entrance[open]'); return entrance !== null && entrance.textContent.includes('Reload'); }", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("entrance: says to reload the page when its text does not come", said, page->evaluate(IS_OPEN).stringify());
}

void EntranceChecks::testACopyThatIsNotPublicAsksNothing(Report& report) const {
  const auto page = _tests.newPage();
  for (const std::string& address : ADDRESSES) {
    page->goTo(address);
    page->waitForNetworkIdle();
    const std::vector<std::string> requests = page->requests();
    const bool                     fetched  = std::any_of(requests.begin(), requests.end(), [](const std::string& request) { return request.find("entrance.html") != std::string::npos; });
    report.check("entrance: " + address + " of a copy that is not the public site asks nothing", page->evaluate(IS_GONE) == JSON(true) && !fetched, page->evaluate(IS_GONE).stringify());
  }
}
