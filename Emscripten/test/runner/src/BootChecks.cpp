#include "BootChecks.hpp"

#include "Waiting.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <regex>
#include <set>


const std::string BootChecks::RECORD_ACTIVITY_PANEL = R"js((sampleMillis) => {
  window.interimActivity = { samples: 0, emulator: 0, tasks: {}, pcs: [], pcMoving: false, lights: {}, places: {}, states: [], dac: [], widths: {} };
  const text = id => { const element = document.getElementById(id); return element === null ? null : element.textContent; };
  const lit = id => { const element = document.getElementById(id); return element !== null && element.classList.contains('lit'); };
  const measure = (key, element) => {
    const widths = window.interimActivity.widths;
    const width  = Math.round(element.getBoundingClientRect().width * 100) / 100;
    widths[key] = widths[key] || [];
    if (!widths[key].includes(width)) {
      widths[key].push(width);
    }
  };
  setInterval(() => {
    const seen = window.interimActivity;
    if (document.getElementById('altoActivity') === null || performance.getEntriesByType('paint').length === 0) {
      return;
    }
    seen.samples++;
    for (const row of document.querySelectorAll('#activityTasks [data-task]')) {
      const cycles = Number(row.querySelector('.cycles').textContent.replace(/,/g, ''));
      seen.tasks[row.dataset.task] = Math.max(seen.tasks[row.dataset.task] || 0, cycles);
      measure(row.dataset.task, row.querySelector('.cycles'));
    }
    const pc = text('activityPC');
    if (seen.pcs[seen.pcs.length - 1] !== pc) {
      seen.pcs.push(pc);
    }
    seen.pcMoving = seen.pcMoving || lit('activityPCMoving');
    for (const light of ['dp0Read', 'dp0Write', 'dp0Seek', 'dp1Read', 'dp1Write', 'dp1Seek']) {
      seen.lights[light] = seen.lights[light] || lit(light);
    }
    seen.places.dp0 = text('dp0Place');
    seen.places.dp1 = text('dp1Place');
    for (const id of ['activityMPC', 'activityPC', 'activityDAC']) {
      measure(id, document.getElementById(id));
    }
    if (seen.places.dp0.startsWith('cylinder')) {
      measure('dp0Place', document.getElementById('dp0Place'));
    }
    const state = text('activityState');
    if (seen.states[seen.states.length - 1] !== state) {
      seen.states.push(state);
    }
    seen.dac.push(text('activityDAC'));
    seen.dac = seen.dac.slice(-5);
  }, sampleMillis);
})js";
const std::string BootChecks::SCRIPTS_THE_PAGE_COMPILED = R"js(() => {
  const inlineScripts = Array.from(document.querySelectorAll('script:not([src])')).map(script => script.textContent);
  const handlers = Array.from(document.querySelectorAll('*')).flatMap(element => Array.from(element.attributes))
    .filter(attribute => attribute.name.startsWith('on')).map(attribute => '(function (event) {\n' + attribute.value + '\n})');
  const functions = window.interimCompiledFunctions.map(compiled => '(function anonymous(' + compiled.parameters + '\n) {\n' + compiled.body + '\n})');
  return inlineScripts.concat(handlers, functions);
})js";
const std::string                               BootChecks::SPEED_TEXT       = R"(^\d+\.\d Mcycles\/s · \d+\.\d\d× real time · \d+\.\d ms\/frame$)";
const std::string                               BootChecks::SHOWN_RATIO      = R"((\d+\.\d\d)× real time)";
const std::string                               BootChecks::LIGHT_RED        = "rgb(255, 102, 102)";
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
const App::Rows BootChecks::BANNER       = { 75, 110 };
const App::Rows BootChecks::ABOVE_PROMPT = { 160, 280 };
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
  checks.add([this](Report& report) { testAppWithNoRunBootsNothing(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchTheRun(report); });
}

bool BootChecks::skipsWithoutXMSMALL(Report& report, const std::string& what) const {
  if (_resources.bootXMSMALL()) {
    return false;
  }
  report.log("SKIP app: " + what + " (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
  return true;
}

void BootChecks::testAppBootsXMSMALL(Report& report) const {
  if (skipsWithoutXMSMALL(report, "boots xmsmall.dsk")) {
    return;
  }
  const App  app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { App::RECORD_AUDIO_CONTEXTS, JSON() }, { RECORD_ACTIVITY_PANEL, ACTIVITY_SAMPLE_MILLIS } }));
  Page&      page      = app.page();
  const auto started   = std::chrono::steady_clock::now();
  const bool executive = page.waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count();
  const JSON   cycles  = page.evaluate("() => Module.altoCycles()");
  const JSON   halt    = page.evaluate("() => window.interimHalt === undefined ? null : { halt: window.interimHalt }");
  JSON         booted  = JSON::object({ { "cycles", cycles } });
  if (!halt.isNull()) {
    booted.set("halt", halt["halt"]);
  }
  report.check("app: boots xmsmall.dsk by itself, with run=runs/xmsmall.json, from the restricted/contralto2 served next to the page, and runs it past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), booted.stringify());
  char info[160];
  std::snprintf(info, sizeof info, " cycles in %.1f s, %.2f M cycles/s (an Alto runs 5.88 M)", seconds, cycles.asNumber() / seconds / 1e6);
  report.log("INFO app: " + cycles.stringify() + info);
  const std::string status = page.textContent("#altoStatus");
  report.check("app: says it is running", status.rfind("Running", 0) == 0, JSON(status).stringify());
  const std::string              run      = page.textContent("#altoRun");
  const std::vector<std::string> requests = page.requests();
  const bool                     fetched  = std::find(requests.begin(), requests.end(), "/app/runs/xmsmall.json") != requests.end();
  report.check("app: run=runs/xmsmall.json runs the Executive, with Smalltalk-76 a resume away", run == "Executive and Smalltalk-76, resume xmsmall.boot (xmsmall), Alto II XM, 1K control RAM" && fetched, JSON(run).stringify());
  const bool speed     = page.waitedForFunction("pattern => new RegExp(pattern).test(document.getElementById('altoSpeed').textContent)", SPEED_TEXT, SPEED_TIMEOUT_MILLIS);
  const JSON speedText = page.evaluate("() => { const element = document.getElementById('altoSpeed'); return element === null ? null : element.textContent; }");
  report.check("app: shows its speed under the canvas, as \"7.1 Mcycles/s · 1.21× real time · 8.3 ms/frame\"", speed, speedText.stringify());
  checkSpeedColourAgreesWithItsRatio(report, app);
  checkActivityPanel(report, app);
  const std::string cursorTip = app.pointAt(0, CURSOR_TOP);
  const std::string middle    = app.pointAt(303, 404);
  report.check("app: shows the cursor arrow, at Y 0, on the top scanline, its tip at 0," + std::to_string(CURSOR_TOP) + ", as the Alto does (manual 4.4): DVT sets YPOS to BIAS-Y, BIAS 177700 (AltoIICode3.mu, AltoConsts23.mu), at the beginning of vertical retrace (manual 4.2), with VBLANKPULSE as the last visible scanline ends (216339G sheet 7 a19d), and MRT adds 2 once a scanline, 34 times before the even field's first visible scanline, so YPOS reaches 0, row 0 of the cursor, on its first scanline (Interim 685c2bc 4 scanlines down)", cursorTip == BLACK, JSON::object({ { "cursorTip", cursorTip } }).stringify());
  report.check("app: shows the middle of the screen white", middle == WHITE, middle);
  const int banner = app.blackPoints(BANNER);
  report.check("app: shows the Executive's banner", banner > 0, std::to_string(banner));
  app.saveTheScreen(_tests.build().output("xmsmall-screen.png"));
  app.saveThePage(_tests.build().output("xmsmall-page.png"));
  const int before = app.blackPoints(ABOVE_PROMPT);
  page.focus("#altoChoose1");
  page.click("#altoScreen");
  app.typeShifted("Slash");
  page.waitForTimeout(ANSWER_MILLIS);
  const int after = app.blackPoints(ABOVE_PROMPT);
  report.check("app: the Executive answers a ? typed after clicking back on the canvas: it scrolls up and lists its files above the new prompt", before == 0 && after > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  app.saveTheScreen(_tests.build().output("xmsmall-question.png"));
  const JSON compiled = page.evaluate("() => window.interimCompiledFunctions.length");
  report.check("app: compiles no JavaScript at run time with new Function, embind and emval included", compiled == JSON(0), compiled.stringify());
  checkAudio(report, app);
  checkScriptsParseInJavaScriptCore(report, app);
  app.checkNoPageErrors(report);
}

void BootChecks::checkSpeedColourAgreesWithItsRatio(Report& report, const App& app) const {
  const JSON shown = app.page().evaluate(R"(pattern => {
  const element = document.getElementById('altoSpeed');
  const ratio   = element.textContent.match(new RegExp(pattern));
  return { text: element.textContent, ratio: ratio === null ? null : Number(ratio[1]), colour: getComputedStyle(element).color };
})", SHOWN_RATIO);
  report.check("app: shows its speed in red only when the ratio it shows is below 1.00× real time", !shown["ratio"].isNull() && (shown["colour"] == JSON(LIGHT_RED)) == (shown["ratio"].asNumber() < 1), shown.stringify());
}

void BootChecks::checkActivityPanel(Report& report, const App& app) const {
  const JSON seen = app.page().evaluate("() => window.interimActivity");
  JSON       pcs  = JSON::array({});
  bool       octal = true;
  for (const JSON& pc : seen["pcs"].items()) {
    if (!pc.isNull() && pc != JSON("-")) {
      pcs.add(pc);
      octal = octal && std::regex_match(pc.asString(), std::regex("[0-7]+"));
    }
  }
  const JSON& tasks = seen["tasks"];
  const auto  ran   = [&tasks](const std::string& task) { return tasks.has(task) && tasks[task].asNumber() > 0; };
  JSON        first = JSON::object({ { "samples", seen["samples"] } });
  if (tasks.has("emulator")) {
    first.set("emulator", tasks["emulator"]);
  }
  report.check("app: the activity panel shows the emulator's cycles each frame while xmsmall.dsk boots", seen["samples"].asNumber() > 0 && ran("emulator"), first.stringify());
  bool every = true;
  for (const std::string& task : { "KSEC", "MRT", "CURT", "DWT", "DHT", "DVT", "KWD" }) {
    every = every && ran(task);
  }
  report.check("app: the activity panel shows the disk sector, memory refresh, cursor, display and disk word tasks running", every, tasks.stringify());
  JSON firstPCs = JSON::array({});
  for (size_t pc = 0; pc < pcs.items().size() && pc < 5; pc++) {
    firstPCs.add(pcs.items()[pc]);
  }
  JSON shownPCs = JSON::object({ { "pcs", firstPCs } });
  shownPCs.set("moving", seen["pcMoving"]);
  report.check("app: the activity panel shows the Nova PC in octal, changing, with its moving light lit", pcs.items().size() > 1 && octal && seen["pcMoving"].asBoolean(), shownPCs.stringify());
  const JSON& lights = seen["lights"];
  const auto  lit    = [&lights](const std::string& light) { return lights.has(light) && lights[light].asBoolean(); };
  report.check("app: the activity panel lights DP0's read and seek lights while xmsmall.dsk boots, and none of DP1, which has no pack", lit("dp0Read") && lit("dp0Seek") && !lit("dp1Read") && !lit("dp1Write") && !lit("dp1Seek"), lights.stringify());
  const JSON&       places = seen["places"];
  const std::string dp0    = places["dp0"].kind() == JSON::Kind::STRING ? places["dp0"].asString() : "";
  const std::regex  place(u8"^cylinder (?:\u2007)*\\d+ · head [01] · sector (?:\u2007)*\\d+$");
  report.check("app: the activity panel shows where DP0's heads are, and that DP1 has no pack", std::regex_match(dp0, place) && places["dp1"] == JSON("no pack"), places.stringify());
  const std::vector<JSON>& states = seen["states"].items();
  report.check("app: the activity panel says the Alto is running", !states.empty() && states.back() == JSON("Running"), seen["states"].stringify());
  const JSON            bar = app.page().evaluate("() => Array.from(document.querySelectorAll('#activityBar span:not([hidden])')).map(segment => segment.style.background)");
  std::set<std::string> colours;
  for (const JSON& segment : bar.items()) {
    colours.insert(segment.asString());
  }
  report.check("app: the activity panel's bar has one segment per group of tasks that ran (emulator, disk, Ethernet, memory refresh, display, other), each its own colour", bar.items().size() > 1 && bar.items().size() <= 6 && colours.size() == bar.items().size(), bar.stringify());
  bool silent = !seen["dac"].items().empty();
  for (const JSON& samples : seen["dac"].items()) {
    silent = silent && samples == JSON("0");
  }
  report.check("app: the activity panel shows the DAC's samples per frame, none from the Executive", silent, seen["dac"].stringify());
  const JSON& widths = seen["widths"];
  bool        steady = true;
  for (const std::string& key : { "emulator", "KSEC", "activityMPC", "activityPC", "dp0Place", "activityDAC" }) {
    steady = steady && widths.has(key);
  }
  for (const std::string& key : widths.keys()) {
    steady = steady && widths[key].items().size() == 1;
  }
  report.check("app: the activity panel keeps each changing number (task cycles, emulator MPC, Nova PC, DP0's cylinder, head and sector, DAC samples) one width, so the labels and numbers after it do not shift", steady, widths.stringify());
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
  if (skipsWithoutXMSMALL(report, "answers a key typed between two frames")) {
    return;
  }
  const App app(_tests);
  app.page().waitForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const int before = app.blackPoints(ABOVE_PROMPT);
  app.page().click("#altoScreen");
  app.page().evaluate(R"(code => {
  const canvas = document.getElementById('altoScreen');
  const dispatch = (type, keyCode) => canvas.dispatchEvent(new KeyboardEvent(type, { code: keyCode, bubbles: true, cancelable: true }));
  dispatch('keydown', 'ShiftLeft');
  dispatch('keydown', code);
  dispatch('keyup', code);
  dispatch('keyup', 'ShiftLeft');
})", "Slash");
  app.page().waitForTimeout(ANSWER_MILLIS);
  const int after = app.blackPoints(ABOVE_PROMPT);
  report.check("app: the Executive answers a ? whose shift and slash go down and up between two frames, in one JavaScript task", before == 0 && after > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  app.checkNoPageErrors(report);
}

void BootChecks::typeKeys(const App& app, const std::vector<std::pair<std::string, bool>>& keys) const {
  for (const auto& [code, shifted] : keys) {
    if (shifted) {
      app.typeShifted(code);
    }
    else {
      app.page().keyDown(code);
      app.page().waitForTimeout(App::KEY_HOLD_MILLIS);
      app.page().keyUp(code);
    }
  }
}

int BootChecks::differingPoints(const App& app, const App::Rows& rows, const App::Rows& expectedRows) const {
  return static_cast<int>(app.page().evaluate(R"(([rows, expectedRows]) => {
  const context  = document.getElementById('altoScreen').getContext('2d');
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
    app.page().waitForTimeout(App::KEY_HOLD_MILLIS);
    differing = differingPoints(app, rows, expectedRows);
  }
  return differing;
}

void BootChecks::testAppTypesTheTextPastedWithTheShortcut(Report& report) const {
  if (skipsWithoutXMSMALL(report, "types a text pasted with Ctrl+V or Cmd+V")) {
    return;
  }
  const App app(_tests);
  app.page().grantClipboard();
  app.page().waitForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  app.page().focus("#altoChoose1");
  app.page().click("#altoScreen");
  typeKeys(app, PASTED_TEXT_KEYS);
  app.page().waitForTimeout(ANSWER_MILLIS);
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

void BootChecks::testAppWithNoRunBootsNothing(Report& report) const {
  const App app(_tests, "");
  const JSON shown = app.page().evaluate("() => ({ run: document.getElementById('altoRun').textContent, status: document.getElementById('altoStatus').textContent, openRun: !document.getElementById('altoOpenRun').disabled })");
  std::vector<std::string> fetched;
  for (const std::string& request : app.page().requests()) {
    const bool json = request.size() >= 5 && request.compare(request.size() - 5, 5, ".json") == 0;
    const bool pack = request.size() >= 4 && request.compare(request.size() - 4, 4, ".dsk") == 0;
    if (json || pack || request.find("/ROM/") != std::string::npos) {
      fetched.push_back(request);
    }
  }
  JSON got = JSON::object({ { "shown", shown } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: alto.html with no run boots nothing: it fetches no run, PROM nor pack, and says to choose a run in Runs… or to open one with Open run…",
               shown["run"] == JSON("none") && shown["status"] == JSON("No run: choose one in Runs…, or open one from your computer with Open run….") && shown["openRun"].asBoolean() && fetched.empty(), got.stringify());
  app.checkNoPageErrors(report);
}

void BootChecks::testAppSaysItCannotFetchTheRun(Report& report) const {
  const App         app(_tests, "?run=runs/nope.json");
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the run of the URL when it is not on the server", status == "Not started: cannot fetch the run runs/nope.json (runs/nope.json: 404)", JSON(status).stringify());
  app.checkNoPageErrors(report);
}
