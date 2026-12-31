#include "AltoViewerChecks.hpp"

#include "Gzip.hpp"
#include "TestSite.hpp"

const std::string AltoViewerChecks::ADDRESS  = "/alto-3d/index.html";
const std::string AltoViewerChecks::TEXTURES = "[data-look=textures]";
const std::string AltoViewerChecks::COLORS   = "[data-look=colors]";
const std::string AltoViewerChecks::ALTO     = "[data-machine=alto-ii]";
const std::string AltoViewerChecks::DOVER    = "[data-machine=dover]";
const std::string AltoViewerChecks::DOUBT    = "[data-doubt]:not(button)";
const std::string AltoViewerChecks::SHOWS    = "model => { const source = document.querySelector('model-viewer').getAttribute('src'); return source !== null && fetch(source).then(response => response.text()).then(text => text === model); }";
const std::string AltoViewerChecks::TELLS    = "status => document.querySelector('[role=status]').textContent === status";
const std::string AltoViewerChecks::PRESSED  = "() => Array.from(document.querySelectorAll('button[aria-pressed=true]')).map(button => button.dataset.machine || button.dataset.look)";
const std::string AltoViewerChecks::LAYOUT   = R"js(() => ({
  overflows: document.documentElement.scrollWidth > innerWidth || document.documentElement.scrollHeight > innerHeight,
  model:     document.querySelector('model-viewer').getBoundingClientRect().height / innerHeight,
  button:    Math.min(...Array.from(document.querySelectorAll('button')).map(button => button.getBoundingClientRect().height))
}))js";

AltoViewerChecks::AltoViewerChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void AltoViewerChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testTheModelWithTexturesOpensFirst(report); });
  checks.add([this](Report& report) { testAButtonChangesTheModel(report); });
  checks.add([this](Report& report) { testEachMachineHasItsModel(report); });
  checks.add([this](Report& report) { testAnAddressOpensItsMachine(report); });
  checks.add([this](Report& report) { testThePageSaysWhatIsNotKnown(report); });
  checks.add([this](Report& report) { testTheLastButtonPressedWins(report); });
  checks.add([this](Report& report) { testAModelThatDoesNotLoadIsTold(report); });
  checks.add([this](Report& report) { testThePageFitsAPhone(report); });
}

std::shared_ptr<Route> AltoViewerChecks::viewerPage() const {
  return Route::fulfill(200, "text/html", TestSite::readFile(_tests.build().build() + "/../../../models/viewer/index.html"));
}

std::unique_ptr<Page> AltoViewerChecks::open(const std::shared_ptr<Route>& textures, const std::shared_ptr<Route>& colors, const Device& device, const std::string& address) const {
  auto page = _tests.newPage(device);
  page->route("**/alto-3d/index.html", viewerPage());
  page->route("**/alto-3d/model-viewer.min.js", Route::fulfill(200, "text/javascript", ""));
  page->route("**/alto-3d/alto-ii-textures.glb.gz", textures);
  page->route("**/alto-3d/alto-ii-colors.glb.gz", colors);
  for (const std::string& model : { "hytype-textures", "hytype-colors", "dover-textures", "dover-colors" }) {
    page->route("**/alto-3d/" + model + ".glb.gz", compressed(model));
  }
  page->goTo(address);
  return page;
}

std::shared_ptr<Route> AltoViewerChecks::compressed(const std::string& model) {
  return Route::fulfill(200, "application/gzip", Gzip::of(model));
}

bool AltoViewerChecks::shows(const Page& page, const std::string& model) {
  return page.waitedForFunction(SHOWS, JSON(model), Page::DEFAULT_TIMEOUT_MILLIS);
}

bool AltoViewerChecks::tells(const Page& page, const std::string& status) {
  return page.waitedForFunction(TELLS, JSON(status), Page::DEFAULT_TIMEOUT_MILLIS);
}

void AltoViewerChecks::testTheModelWithTexturesOpensFirst(Report& report) const {
  const auto page = open(compressed("textures"), Route::held());
  report.check("alto viewer: opens the model with textures, unpacked, and its button looks pressed",
               shows(*page, "textures") && tells(*page, "") && page->evaluate(PRESSED) == JSON::array({ JSON("alto-ii"), JSON("textures") }), page->evaluate(PRESSED).stringify());
  report.check("alto viewer: no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
}

void AltoViewerChecks::testAButtonChangesTheModel(Report& report) const {
  const auto page = open(compressed("textures"), compressed("colors"));
  shows(*page, "textures");
  page->click(COLORS);
  report.check("alto viewer: Plain colors shows the other model, and only its button looks pressed",
               shows(*page, "colors") && page->evaluate(PRESSED) == JSON::array({ JSON("alto-ii"), JSON("colors") }), page->evaluate(PRESSED).stringify());
  page->click(TEXTURES);
  report.check("alto viewer: Textures shows the first model again", shows(*page, "textures"), page->evaluate(PRESSED).stringify());
}

void AltoViewerChecks::testEachMachineHasItsModel(Report& report) const {
  const auto page = open(compressed("textures"), compressed("colors"));
  shows(*page, "textures");
  page->click(COLORS);
  page->click(DOVER);
  report.check("alto viewer: the button of a machine shows it, in the look chosen before",
               shows(*page, "dover-colors") && page->evaluate(PRESSED) == JSON::array({ JSON("dover"), JSON("colors") }), page->evaluate(PRESSED).stringify());
  const std::string words = page->textContent("[data-words]");
  report.check("alto viewer: the words are those of the machine shown", words.find("Dover") != std::string::npos && words.find("Alto II") == std::string::npos, words);
  page->click(TEXTURES);
  report.check("alto viewer: Textures keeps the machine", shows(*page, "dover-textures"), page->evaluate(PRESSED).stringify());
}

void AltoViewerChecks::testAnAddressOpensItsMachine(Report& report) const {
  const auto page = open(compressed("textures"), compressed("colors"), Device::window(1280, 800), ADDRESS + "#hytype");
  report.check("alto viewer: an address that ends in a machine opens it",
               shows(*page, "hytype-textures") && page->evaluate(PRESSED) == JSON::array({ JSON("hytype"), JSON("textures") }), page->evaluate(PRESSED).stringify());
  page->click(DOVER);
  report.check("alto viewer: the address follows the machine shown", shows(*page, "dover-textures") && page->evaluate("() => location.hash") == JSON("#dover"), page->evaluate("() => location.hash").stringify());
}

void AltoViewerChecks::testThePageSaysWhatIsNotKnown(Report& report) const {
  const auto page = open(compressed("textures"), compressed("colors"), Device::window(1280, 800), ADDRESS + "#hytype");
  const std::string cover = page->textContent(DOUBT);
  report.check("alto viewer: the HyType says that its cover may not be that of the Altos", cover.find("not known whether") != std::string::npos && cover.find("cover") != std::string::npos, cover);
  page->click(DOVER);
  const std::string tray = page->textContent(DOUBT);
  report.check("alto viewer: the Dover says that its tray hangs at a height set by eye", tray.find("tray") != std::string::npos && tray.find("by eye") != std::string::npos && tray.find("cover") == std::string::npos, tray);
  page->click(ALTO);
  report.check("alto viewer: the words of a printer go with it", page->textContent(DOUBT).empty(), page->textContent(DOUBT));
}

void AltoViewerChecks::testTheLastButtonPressedWins(Report& report) const {
  const auto page = open(Route::held(), compressed("colors"));
  report.check("alto viewer: says that it loads the model", tells(*page, "Loading the model…"), page->textContent("[role=status]"));
  page->click(COLORS);
  const bool first = shows(*page, "colors");
  page->site().release();
  page->waitForNetworkIdle();
  report.check("alto viewer: a model that comes late does not replace the one asked for after it", first && shows(*page, "colors") && tells(*page, ""), page->textContent("[role=status]"));
}

void AltoViewerChecks::testAModelThatDoesNotLoadIsTold(Report& report) const {
  const auto page = open(Route::notFound(), compressed("colors"));
  report.check("alto viewer: says that a model did not load", tells(*page, "The model did not load. Press its button to try again."), page->textContent("[role=status]"));
  page->click(COLORS);
  report.check("alto viewer: the other model still opens, and the notice goes", shows(*page, "colors") && tells(*page, ""), page->textContent("[role=status]"));
}

void AltoViewerChecks::testThePageFitsAPhone(Report& report) const {
  for (const Device& device : { Device::IPHONE_15_PORTRAIT, Device::window(1280, 800) }) {
    for (const std::string& machine : { "#alto-ii", "#hytype", "#dover" }) {
      const auto page   = open(compressed("textures"), compressed("colors"), device, ADDRESS + machine);
      const JSON layout = page->evaluate(LAYOUT);
      report.check("alto viewer: " + device.name() + ", " + machine + ": nothing to scroll, most of the page for the model, and buttons as big as a finger",
                   layout["overflows"] == JSON(false) && layout["model"].asNumber() > 0.6 && layout["button"].asNumber() >= Device::TAP_TARGET_PIXELS, layout.stringify());
    }
  }
}
