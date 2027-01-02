#include "IsolationChecks.hpp"

#include "MarkedPage.hpp"
#include "RoomWithOwnROMs.hpp"

#include <algorithm>


const std::string IsolationChecks::LOBBY        = "/app/";
const std::string IsolationChecks::ROOM         = "/app/room.html";
const std::string IsolationChecks::WORKER       = "**/isolation-worker.js";
const std::string IsolationChecks::HAS_ENTERED  = "() => localStorage.setItem('interimEntered', 'yes')";
const std::string IsolationChecks::HAS_A_WORKER = "async () => (await navigator.serviceWorker.getRegistrations()).some(registration => registration.active !== null)";
const std::string IsolationChecks::IS_ISOLATED  = "() => window.crossOriginIsolated";
const std::string IsolationChecks::AS_WEBKIT    = "() => Object.defineProperty(navigator, 'vendor', { get: () => 'Apple Computer, Inc.' })";

IsolationChecks::IsolationChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void IsolationChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testALinkToARoomIsolatesItselfOnce(report); });
  checks.add([this](Report& report) { testTheLobbyIsolatesTheRoomsOpenedFromIt(report); });
  checks.add([this](Report& report) { testARoomRunsWhereItCannotIsolateItself(report); });
  checks.add([this](Report& report) { testWebKitGetsNoWorker(report); });
  checks.add([this](Report& report) { testAPageThatNeedsNoWorkerHasNone(report); });
}

std::unique_ptr<Page> IsolationChecks::newVisitor(const App::Routes& routes) const {
  auto page = _tests.newPage();
  page->addInitScript(HAS_ENTERED);
  for (const auto& route : routes) {
    page->route(route.first, route.second);
  }
  return page;
}

App::Routes IsolationChecks::staticHost(const std::string& attribute) const {
  App::Routes routes = { { "**", Route::withoutIsolation() } };
  for (const auto& route : RoomWithOwnROMs::served()) {
    routes.push_back({ route.first, Route::withoutIsolation(route.second) });
  }
  routes.push_back({ "**/app/", Route::withoutIsolation(MarkedPage::with(_tests.build(), "index.html", attribute)) });
  routes.push_back({ "**/room.html**", Route::withoutIsolation(MarkedPage::with(_tests.build(), "room.html", attribute)) });
  return routes;
}

bool IsolationChecks::runs(const Page& page) {
  return page.waitedForFunction("() => window.interimReady === true && [0, 1, 2].every(machine => Module.roomCycles(machine) > 0)", JSON(), App::CYCLES_TIMEOUT_MILLIS);
}

long IsolationChecks::timesFetched(const Page& page, const std::string& file) {
  const std::vector<std::string> requests = page.requests();
  return static_cast<long>(std::count(requests.begin(), requests.end(), file));
}

JSON IsolationChecks::seen(const Page& page) {
  const bool isRunning = runs(page);
  return JSON::object({ { "runs", isRunning }, { "isolated", page.evaluate(IS_ISOLATED) }, { "threads", timesFetched(page, "/app/InterimAppEmscriptenThreads.js") > 0 }, { "opened", static_cast<int>(timesFetched(page, ROOM)) } });
}

JSON IsolationChecks::expected(bool isIsolated, bool hasThreads, int timesOpened) {
  return JSON::object({ { "runs", true }, { "isolated", isIsolated }, { "threads", hasThreads }, { "opened", timesOpened } });
}

void IsolationChecks::checkRoom(Report& report, const std::string& name, const Page& page, const JSON& expected) {
  const JSON room = seen(page);
  report.check("isolation: " + name, room == expected, App::withCycles(room.stringify(), page));
  report.check("isolation: no page errors", page.errors().empty(), BrowserTests::json(page.errors()));
}

void IsolationChecks::testALinkToARoomIsolatesItselfOnce(Report& report) const {
  const auto page = newVisitor(staticHost("data-public"));
  page->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "a link to a room of the public site, on a host that sends no headers, opens again once by itself and runs its cable in threads", *page, expected(true, true, 2));
  page->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "the next time it opens only once", *page, expected(true, true, 3));
}

void IsolationChecks::testTheLobbyIsolatesTheRoomsOpenedFromIt(Report& report) const {
  const auto page = newVisitor(staticHost("data-public"));
  page->goTo(LOBBY);
  page->waitForNetworkIdle();
  const bool ready = page->evaluate(HAS_A_WORKER) == JSON(true);
  report.check("isolation: the Lobby of the public site gets its worker ready without opening again", ready && timesFetched(*page, LOBBY) == 1, ready ? "ready" : "no worker");
  page->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "a room opened after the Lobby runs its cable in threads without opening again", *page, expected(true, true, 1));
}

void IsolationChecks::testARoomRunsWhereItCannotIsolateItself(Report& report) const {
  App::Routes routes = staticHost("data-public");
  routes.push_back({ WORKER, Route::notFound() });
  const auto withoutWorker = newVisitor(routes);
  withoutWorker->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "where the browser takes no worker, the room runs its cable in turns", *withoutWorker, expected(false, false, 1));
  routes.push_back({ WORKER, Route::fulfill(200, "text/javascript", "") });
  const auto withUselessWorker = newVisitor(routes);
  withUselessWorker->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "where its worker does not isolate the page, the room opens again only once and runs its cable in turns", *withUselessWorker, expected(false, false, 2));
}

void IsolationChecks::testWebKitGetsNoWorker(Report& report) const {
  const auto page = newVisitor(staticHost("data-public"));
  page->addInitScript(AS_WEBKIT);
  page->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "in WebKit, whose Web Workers sometimes do not start behind such a worker, the room runs its cable in turns", *page, expected(false, false, 1));
  report.check("isolation: WebKit has no worker", page->evaluate(HAS_A_WORKER) == JSON(false), page->evaluate(HAS_A_WORKER).stringify());
}

void IsolationChecks::testAPageThatNeedsNoWorkerHasNone(Report& report) const {
  App::Routes routes = RoomWithOwnROMs::served();
  routes.push_back({ "**/room.html**", MarkedPage::with(_tests.build(), "room.html", "data-public") });
  const auto onItsHost = newVisitor(routes);
  onItsHost->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "a host that sends the headers needs no worker", *onItsHost, expected(true, true, 1));
  report.check("isolation: there it has none", onItsHost->evaluate(HAS_A_WORKER) == JSON(false), onItsHost->evaluate(HAS_A_WORKER).stringify());
  const auto atHome = newVisitor(staticHost("data-at-home"));
  atHome->goTo(ROOM + RoomWithOwnROMs::QUERY);
  checkRoom(report, "a copy that is not the public site runs its cable in turns where its server sends no headers", *atHome, expected(false, false, 1));
  report.check("isolation: that copy has no worker either", atHome->evaluate(HAS_A_WORKER) == JSON(false), atHome->evaluate(HAS_A_WORKER).stringify());
}
