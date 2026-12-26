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

PageChecks::PageChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void PageChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testClickWaitsUntilTheElementStandsStill(report); });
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
