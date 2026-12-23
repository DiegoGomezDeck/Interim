#include "BootChecks.hpp"

#include "AltoKeyboard.hpp"
#include "Waiting.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>


const std::string BootChecks::SCRIPTS_THE_PAGE_COMPILED = R"js(() => {
  const inlineScripts = Array.from(document.querySelectorAll('script:not([src])')).map(script => script.textContent);
  const handlers = Array.from(document.querySelectorAll('*')).flatMap(element => Array.from(element.attributes))
    .filter(attribute => attribute.name.startsWith('on')).map(attribute => '(function (event) {\n' + attribute.value + '\n})');
  const functions = window.interimCompiledFunctions.map(compiled => '(function anonymous(' + compiled.parameters + '\n) {\n' + compiled.body + '\n})');
  return inlineScripts.concat(handlers, functions);
})js";
const std::string                               BootChecks::BLACK            = "0,0,0,255";
const std::string                               BootChecks::WHITE            = "255,255,255,255";
const std::string                               BootChecks::PASTED_TEXT      = "Hello, Alto! (A+B)=4 \"Q\" {~|} <$%&>\n";
const std::vector<std::pair<std::string, bool>> BootChecks::PASTED_TEXT_KEYS = {
  { "KeyH", true }, { "KeyE", false }, { "KeyL", false }, { "KeyL", false }, { "KeyO", false }, { "Comma", false }, { "Space", false },
  { "KeyA", true }, { "KeyL", false }, { "KeyT", false }, { "KeyO", false }, { "Digit1", true }, { "Space", false }, { "Digit9", true },
  { "KeyA", true }, { "Equal", true }, { "KeyB", true }, { "Digit0", true }, { "Equal", false }, { "Digit4", false }, { "Space", false },
  { "Quote", true }, { "KeyQ", true }, { "Quote", true }, { "Space", false }, { "BracketLeft", true }, { "Digit6", true },
  { "Backslash", true }, { "BracketRight", true }, { "Space", false }, { "Comma", true }, { "Digit4", true }, { "Digit5", true },
  { "Digit7", true }, { "Period", true }, { "Enter", false }
};
const App::Rows BootChecks::PASTED_LINES = { 272, 296 };
const App::Rows BootChecks::TYPED_LINES  = { 248, 272 };

BootChecks::BootChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources()),
  _javaScriptCore(JavaScriptCore::fromTheEnvironment())
{
}

void BootChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppBootsXMSMALL(report); });
  checks.add([this](Report& report) { testAppAnswersAKeyTypedBetweenTwoFrames(report); });
  checks.add([this](Report& report) { testAppTypesTheTextPastedWithTheShortcut(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchTheRun(report); });
}

void BootChecks::testAppBootsXMSMALL(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "boots xmsmall.dsk")) {
    return;
  }
  const App  app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { App::RECORD_AUDIO_CONTEXTS, JSON() } }));
  Page&      page      = app.page();
  const auto started   = std::chrono::steady_clock::now();
  const bool executive = page.waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count();
  const JSON   cycles  = page.evaluate("() => Module.roomCycles(0)");
  const JSON   halt    = page.evaluate("() => window.interimHalts.length === 0 ? null : { halt: window.interimHalts[0] }");
  JSON         booted  = JSON::object({ { "cycles", cycles } });
  if (!halt.isNull()) {
    booted.set("halt", halt["halt"]);
  }
  report.check("app: boots xmsmall.dsk by itself, with room=runs/xmsmall.json, from the restricted/contralto2 served next to the page, and runs it past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), booted.stringify());
  char info[160];
  std::snprintf(info, sizeof info, " cycles in %.1f s, %.2f M cycles/s (an Alto runs 5.88 M)", seconds, cycles.asNumber() / seconds / 1e6);
  report.log("INFO app: " + cycles.stringify() + info);
  const std::string status = page.textContent("#roomStatus");
  report.check("app: says it is running", status.rfind("Running", 0) == 0, JSON(status).stringify());
  const std::string              run      = app.run();
  const std::vector<std::string> requests = page.requests();
  const bool                     fetched  = std::find(requests.begin(), requests.end(), "/app/runs/xmsmall.json") != requests.end();
  report.check("app: room=runs/xmsmall.json runs the Executive, with Smalltalk-76 a resume away", run == "Executive and Smalltalk-76, resume xmsmall.boot (xmsmall), Alto II XM, 1K control RAM" && fetched, JSON(run).stringify());
  const bool speed     = page.waitedForFunction("pattern => new RegExp(pattern).test(document.querySelector('#altoCard0 .speed').textContent)", App::SPEED_TEXT, App::SPEED_TIMEOUT_MILLIS);
  const JSON speedText = page.evaluate("() => { const element = document.querySelector('#altoCard0 .speed'); return element === null ? null : element.textContent; }");
  report.check("app: shows its speed in the card of its Alto, as \"7.1 Mcycles/s · 1.21× real time · 8.3 ms/frame\"", speed, speedText.stringify());
  checkSpeedColourAgreesWithItsRatio(report, app);
  const std::string cursorTip = app.pointAt(0, CURSOR_TOP);
  const std::string middle    = app.pointAt(303, 404);
  report.check("app: shows the cursor arrow, at Y 0, on the top scanline, its tip at 0," + std::to_string(CURSOR_TOP) + ", as the Alto does (manual 4.4): DVT sets YPOS to BIAS-Y, BIAS 177700 (AltoIICode3.mu, AltoConsts23.mu), at the beginning of vertical retrace (manual 4.2), with VBLANKPULSE as the last visible scanline ends (216339G sheet 7 a19d), and MRT adds 2 once a scanline, 34 times before the even field's first visible scanline, so YPOS reaches 0, row 0 of the cursor, on its first scanline (Interim 685c2bc 4 scanlines down)", cursorTip == BLACK, JSON::object({ { "cursorTip", cursorTip } }).stringify());
  report.check("app: shows the middle of the screen white", middle == WHITE, middle);
  const int banner = app.blackPoints(App::BANNER);
  report.check("app: shows the Executive's banner", banner > 0, std::to_string(banner));
  app.saveTheScreen(_tests.build().output("xmsmall-screen.png"));
  app.saveThePage(_tests.build().output("xmsmall-page.png"));
  const int before = app.blackPoints(App::ABOVE_PROMPT);
  page.focus("#roomPanelToggle");
  page.click("#altoScreen0");
  app.typeShifted("Slash");
  page.waitForTimeout(App::ANSWER_MILLIS);
  const int after = app.blackPoints(App::ABOVE_PROMPT);
  report.check("app: the Executive answers a ? typed after clicking back on the canvas: it scrolls up and lists its files above the new prompt", before == 0 && after > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  app.saveTheScreen(_tests.build().output("xmsmall-question.png"));
  const JSON compiled = page.evaluate("() => window.interimCompiledFunctions.length");
  report.check("app: compiles no JavaScript at run time with new Function, embind and emval included", compiled == JSON(0), compiled.stringify());
  checkAudio(report, app);
  checkScriptsParseInJavaScriptCore(report, app);
  app.checkNoPageErrors(report);
}

void BootChecks::checkSpeedColourAgreesWithItsRatio(Report& report, const App& app) const {
  const JSON shown = app.shownSpeed();
  report.check("app: shows its speed in red only when the ratio it shows is below 1.00× real time", !shown["ratio"].isNull() && (shown["colour"] == JSON(App::LIGHT_RED)) == (shown["ratio"].asNumber() < 1), shown.stringify());
}

void BootChecks::checkAudio(Report& report, const App& app) const {
  const std::string audioContexts = "() => window.interimAudioContexts.map(context => ({ state: context.state, seconds: context.currentTime }))";
  const JSON        before        = app.page().evaluate(audioContexts);
  app.page().waitForTimeout(AUDIO_MILLIS);
  const JSON after   = app.page().evaluate(audioContexts);
  const bool playing = before.items().size() == 1 && after.items().size() == 1 && after[0]["state"] == JSON("running") && after[0]["seconds"].asNumber() > before[0]["seconds"].asNumber();
  JSON       got     = JSON::object({ { "before", before } });
  got.set("after", after);
  report.check("app: plays the Alto's DAC through one AudioContext, running and advancing after the user's gestures", playing, got.stringify());
}

void BootChecks::checkScriptsParseInJavaScriptCore(Report& report, const App& app) const {
  if (!_javaScriptCore.isAvailable()) {
    report.log("SKIP app: every script the page compiled parses in JavaScriptCore, Safari's engine (no " + _javaScriptCore.executable() + "; set JSC_EXECUTABLE)");
    return;
  }
  std::vector<std::string> scripts;
  const JSON compiled = app.page().evaluate(SCRIPTS_THE_PAGE_COMPILED);
  for (const JSON& script : compiled.items()) {
    scripts.push_back(script.asString());
  }
  scripts.push_back(TestSite::readFile(_tests.build().app("InterimAppEmscripten.js")));
  const std::vector<std::string> errors = _javaScriptCore.syntaxErrors(scripts);
  report.check("app: every script the page compiled (" + std::to_string(scripts.size()) + ") parses in JavaScriptCore, Safari's engine", errors.empty(), BrowserTests::json(errors));
}

void BootChecks::testAppAnswersAKeyTypedBetweenTwoFrames(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "answers a key typed between two frames")) {
    return;
  }
  const App app(_tests);
  app.page().waitForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const int before = app.blackPoints(App::ABOVE_PROMPT);
  app.page().click("#altoScreen0");
  app.page().evaluate(R"(code => {
  const canvas = document.getElementById('altoScreen0');
  const dispatch = (type, keyCode, shiftKey) => canvas.dispatchEvent(new KeyboardEvent(type, { code: keyCode, shiftKey, bubbles: true, cancelable: true }));
  dispatch('keydown', 'ShiftLeft', true);
  dispatch('keydown', code, true);
  dispatch('keyup', code, true);
  dispatch('keyup', 'ShiftLeft', false);
})", "Slash");
  app.page().waitForTimeout(App::ANSWER_MILLIS);
  const int after = app.blackPoints(App::ABOVE_PROMPT);
  report.check("app: the Executive answers a ? whose shift and slash go down and up between two frames, in one JavaScript task", before == 0 && after > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  app.checkNoPageErrors(report);
}

void BootChecks::typeKeys(const App& app, const std::vector<std::pair<std::string, bool>>& keys) const {
  for (const auto& [code, shifted] : keys) {
    if (shifted) {
      app.typeShifted(code);
    }
    else {
      app.typeOnTheAlto({ code });
    }
  }
}

int BootChecks::differingPoints(const App& app, const App::Rows& rows, const App::Rows& expectedRows) const {
  return static_cast<int>(app.page().evaluate(R"(([rows, expectedRows]) => {
  const context  = document.getElementById('altoScreen0').getContext('2d');
  const height   = rows.bottom - rows.top;
  const data     = context.getImageData(0, rows.top, 606, height).data;
  const expected = context.getImageData(0, expectedRows.top, 606, height).data;
  let differing = 0;
  for (let i = 0; i < data.length; i += 4) {
    differing += data[i] === expected[i] ? 0 : 1;
  }
  return differing;
})", JSON::array({ JSON::object({ { "top", rows.top }, { "bottom", rows.bottom } }), JSON::object({ { "top", expectedRows.top }, { "bottom", expectedRows.bottom } }) })).asNumber());
}

int BootChecks::differingPointsOnceSettled(const App& app, const App::Rows& rows, const App::Rows& expectedRows, int timeoutMillis) const {
  const auto start     = std::chrono::steady_clock::now();
  int        differing = differingPoints(app, rows, expectedRows);
  while (differing != 0 && std::chrono::steady_clock::now() - start < std::chrono::milliseconds(timeoutMillis)) {
    app.page().waitForTimeout(AltoKeyboard::KEY_HOLD_MILLIS);
    differing = differingPoints(app, rows, expectedRows);
  }
  return differing;
}

void BootChecks::testAppTypesTheTextPastedWithTheShortcut(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "types a text pasted with Ctrl+V or Cmd+V")) {
    return;
  }
  const App app(_tests);
  app.page().grantClipboard();
  app.page().waitForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  app.page().focus("#roomPanelToggle");
  app.page().click("#altoScreen0");
  typeKeys(app, PASTED_TEXT_KEYS);
  app.page().waitForTimeout(App::ANSWER_MILLIS);
  const int typed = app.blackPoints(PASTED_LINES);
  app.page().evaluate("text => navigator.clipboard.writeText(text)", PASTED_TEXT);
#ifdef __APPLE__
  const std::string shortcut = "Meta";
  const std::string named    = "Cmd+V";
#else
  const std::string shortcut = "Control";
  const std::string named    = "Ctrl+V";
#endif
  app.page().keyDown(shortcut);
  app.page().keyDown("KeyV");
  app.page().keyUp("KeyV");
  app.page().keyUp(shortcut);
  const int differing = differingPointsOnceSettled(app, PASTED_LINES, TYPED_LINES, PASTE_TIMEOUT_MILLIS);
  const int pasted    = app.blackPoints(PASTED_LINES);
  app.saveTheScreen(_tests.build().output("xmsmall-pasted.png"));
  report.check("app: the Executive takes a line pasted with " + named + " after clicking back on the canvas as it takes the line typed key by key before it: the two commands and answers show alike, shift, upper case, symbols and RETURN, no V and no CTRL", typed > 0 && pasted > 0 && differing == 0, JSON::object({ { "typed", typed }, { "pasted", pasted }, { "differing", differing } }).stringify());
  app.checkNoPageErrors(report);
}

void BootChecks::testAppSaysItCannotFetchTheRun(Report& report) const {
  const App         app(_tests, "?room=runs/nope.json");
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the run of the URL when it is not on the server", status == "Not started: cannot fetch the room runs/nope.json (runs/nope.json: 404)", JSON(status).stringify());
  app.checkNoPageErrors(report);
}
