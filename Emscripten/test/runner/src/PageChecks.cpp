#include "PageChecks.hpp"

#include "Route.hpp"


const std::string PageChecks::MOVING_BUTTON = R"html(<!DOCTYPE html>
<button id="moving" style="position: absolute; top: 0; left: 0; width: 100px; height: 20px">Moving</button>
<script>
  window.clicks = 0;
  const button  = document.getElementById('moving');
  let   place   = 0;
  const move    = () => {
    place += 25;
    button.style.top = place + 'px';
    if (place < 500) {
      requestAnimationFrame(move);
    }
  };
  button.addEventListener('click', () => { window.clicks++; });
  window.startMoving = () => { requestAnimationFrame(move); };
</script>
)html";

const std::string PageChecks::SHY_BUTTONS = R"html(<!DOCTYPE html>
<body style="margin: 0; height: 600px">
<button id="moved" style="position: absolute; top: 0; left: 0; width: 100px; height: 20px">Moved</button>
<button id="disabled" style="position: absolute; top: 200px; left: 0; width: 100px; height: 20px">Disabled</button>
<script>
  window.clicks  = [];
  const moved    = document.getElementById('moved');
  const disabled = document.getElementById('disabled');
  moved.addEventListener('pointermove', () => { moved.style.top = '100px'; }, { once: true });
  disabled.addEventListener('pointermove', () => {
    disabled.disabled = true;
    setTimeout(() => { disabled.disabled = false; }, 200);
  }, { once: true });
  document.body.addEventListener('click', event => { window.clicks.push(event.target.id); });
</script>
)html";

PageChecks::PageChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void PageChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testClickWaitsUntilTheElementStandsStill(report); });
  checks.add([this](Report& report) { testClickReachesAnElementThatMovesOrIsDisabledAsTheMouseComes(report); });
}

void PageChecks::testClickWaitsUntilTheElementStandsStill(Report& report) const {
  const auto page = _tests.newPage();
  page->route("**/app/moving.html", Route::fulfill(200, "text/html", MOVING_BUTTON));
  page->goTo("/app/moving.html");
  page->evaluate("() => { window.startMoving(); }");
  page->click("#moving");
  const JSON clicks = page->evaluate("() => window.clicks");
  report.check("page: a click on an element that moves waits until it stands still", clicks == JSON(1), clicks.stringify());
}

void PageChecks::testClickReachesAnElementThatMovesOrIsDisabledAsTheMouseComes(Report& report) const {
  const auto page = _tests.newPage();
  page->route("**/app/shy.html", Route::fulfill(200, "text/html", SHY_BUTTONS));
  page->goTo("/app/shy.html");
  page->click("#moved");
  page->click("#disabled");
  const JSON clicks = page->evaluate("() => window.clicks");
  report.check("page: a click on an element that moves or is disabled as the mouse comes reaches it, once, and nothing else", clicks.stringify() == R"(["moved","disabled"])", clicks.stringify());
}
