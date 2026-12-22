#include "SpruceChecks.hpp"

#include "Base64.hpp"
#include "Gzip.hpp"
#include "Route.hpp"
#include "TestSite.hpp"

#include <fstream>
#include <exception>


const App::Rows   SpruceChecks::SPRUCE_BANNER_ROWS    = { 25, 35 };
const App::Rows   SpruceChecks::EXECUTIVE_HEADER_ROWS = { 80, 105 };
const std::string SpruceChecks::SPRUCE_SHOWN          = R"js(([banner, points, header, cycles]) => {
  const canvas = document.getElementById('altoScreen');
  const black  = rows => {
    const data = canvas.getContext('2d').getImageData(0, rows.top, canvas.width, rows.bottom - rows.top).data;
    let points = 0;
    for (let i = 0; i < data.length; i += 4) {
      points += data[i] === 0 ? 1 : 0;
    }
    return points;
  };
  const shown = black(banner) === points && black(header) === 0;
  const over  = Module.altoCycles() > cycles || window.interimHalt !== undefined;
  return shown || over ? { banner: shown, cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt, screen: canvas.toDataURL() } : false;
})js";

SpruceChecks::SpruceChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void SpruceChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppRunsSpruceWithItsTridentPack(report); });
}

JSON SpruceChecks::rowsOf(const App::Rows& rows) {
  return JSON::object({ { "top", rows.top }, { "bottom", rows.bottom } });
}

JSON SpruceChecks::spruceShown(const App& app) {
  try {
    return app.page().waitForFunction(SPRUCE_SHOWN, JSON::array({ rowsOf(SPRUCE_BANNER_ROWS), SPRUCE_BANNER_POINTS, rowsOf(EXECUTIVE_HEADER_ROWS), SPRUCE_GONE_CYCLE }), SPRUCE_TIMEOUT_MILLIS);
  }
  catch (const std::exception&) {
    return JSON::object({ { "banner", false }, { "cycles", 0 }, { "halt", JSON() }, { "screen", "" } });
  }
}

void SpruceChecks::testAppRunsSpruceWithItsTridentPack(Report& report) const {
  if (!_resources.runSpruce()) {
    report.log("SKIP app: runs Spruce with spruce-server.dsk300 in Trident drive 0 (no PROMs, spruce-server.dsk or spruce-server.dsk300 in " + _resources.folder() + "/restricted)");
    return;
  }
  const std::string trident = Gzip::of(TestSite::readFile(_resources.file(Resources::SPRUCE_SERVER_T300)));
  const App         app(_tests, "?run=runs/spruce-server-trident.json", { { "**/restricted/disks/trident/spruce-server.dsk300.gz", Route::fulfill(200, "application/gzip", trident) } });
  app.page().waitedForFunction("() => !document.getElementById('altoStatus').textContent.startsWith('Fetching')", JSON(), SPRUCE_TIMEOUT_MILLIS);
  const std::string status = app.page().textContent("#altoStatus");
  report.check("app: the spruce-server-trident run fetches spruce-server.dsk300.gz and runs spruce-server.dsk with spruce-server.dsk300 in Trident drive 0",
               status == "Running. Drive 0: disks/diablo/good/spruce-server.dsk. Drive 1: none. Trident 0: disks/trident/spruce-server.dsk300.", JSON(status).stringify());
  app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(SPRUCE_TYPED_CYCLE), SPRUCE_TIMEOUT_MILLIS);
  app.page().evaluate("() => Module.typeOnAlto('spruce\\r')");
  const JSON        shown  = spruceShown(app);
  const std::string png    = _tests.build().output("spruce-server-trident.png");
  const std::string screen = shown["screen"].asString();
  const size_t      comma  = screen.find(',');
  std::ofstream(png, std::ios::binary) << Base64::decoded(comma == std::string::npos ? "" : screen.substr(comma + 1));
  report.log("app: Spruce's screen is in " + png);
  JSON got = JSON::object({ { "cycles", shown["cycles"] } });
  got.set("halt", shown["halt"]);
  report.check("app: Spruce, typed at the Executive at cycle " + std::to_string(SPRUCE_TYPED_CYCLE) + ", clears the Executive and shows its banner line below >Spruce.RUN, the 212 black points of Spruce Server 11.2 in the screen of the core test, before " + std::to_string(SPRUCE_GONE_CYCLE) + ", with no halt, as the core does with this pack",
               shown["banner"].asBoolean() && shown["halt"].isNull(), got.stringify());
  app.checkNoPageErrors(report);
}
