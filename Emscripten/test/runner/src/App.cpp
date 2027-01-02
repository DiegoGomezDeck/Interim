#include "App.hpp"

#include "AltoKeyboard.hpp"
#include "Base64.hpp"
#include "Gzip.hpp"
#include "Waiting.hpp"

#include <fstream>


const std::string App::APP_PAGE                  = "/app/room.html";
const std::string App::XMSMALL_RUN               = "?room=runs/xmsmall.json";
const std::string App::BANNER_MARK               = "[XEROX]";
const std::string App::MONOSPACE                 = "font-family: monospace; white-space: pre";
const std::string App::RECORD_COMPILED_FUNCTIONS = R"(() => {
  window.interimCompiledFunctions = [];
  const NativeFunction = Function;
  window.Function = function(...parameterAndBody) {
    window.interimCompiledFunctions.push({ parameters: parameterAndBody.slice(0, -1).join(','), body: parameterAndBody[parameterAndBody.length - 1] });
    return NativeFunction(...parameterAndBody);
  };
  window.Function.prototype = NativeFunction.prototype;
})";

const std::string App::RECORD_AUDIO_CONTEXTS = R"(() => {
  window.interimAudioContexts = [];
  const NativeAudioContext = window.AudioContext;
  window.AudioContext = class extends NativeAudioContext {
    constructor(...options) {
      super(...options);
      window.interimAudioContexts.push(this);
    }
  };
})";
const std::string App::RECORD_POINTER_LOCK_REQUESTS = R"(() => {
  window.interimPointerLockRequests = [];
  HTMLCanvasElement.prototype.requestPointerLock = function() {
    window.interimPointerLockRequests.push(this.id);
  };
})";
const std::string App::SPEED_TEXT                   = R"(^\d+\.\d Mcycles\/s · \d+\.\d\d× real time · \d+\.\d ms\/frame$)";
const std::string App::SHOWN_RATIO                  = R"((\d+\.\d\d)× real time)";
const std::string App::LIGHT_RED                    = "rgb(255, 102, 102)";
const std::string App::SCREEN_CORNERS               = "() => Array.from(new Set(Array.from(document.querySelectorAll('canvas')).map(canvas => getComputedStyle(canvas).borderRadius)))";
const App::Rows   App::BANNER                       = { 75, 110 };
const App::Rows   App::ABOVE_PROMPT                 = { 160, 280 };

App::App(const BrowserTests& tests, const std::string& query, const Routes& routes, const InitScripts& initScripts, const Device& device) :
  _page(tests.newPage(device))
{
  for (const auto& [glob, route] : routes) {
    _page->route(glob, route);
  }
  for (const auto& [script, argument] : initScripts) {
    _page->addInitScript(script, argument);
  }
  _page->goTo(APP_PAGE + query);
  _page->waitForFunction("() => window.interimReady === true");
}

Page& App::page() const {
  return *_page;
}

std::string App::statusOnceSettled() const {
  _page->waitedForFunction("() => !/^(Loading|Fetching)/.test(document.getElementById('roomStatus').textContent)", JSON(), STATUS_TIMEOUT_MILLIS);
  return _page->textContent("#roomStatus");
}

std::string App::run() const {
  return _page->evaluate("() => document.getElementById('roomName').textContent + ', ' + document.querySelector('#altoCard0 .machine').textContent").asString();
}

void App::openTheCard() const {
  _page->click("#altoTitle0 .name");
}

void App::closeTheCard() const {
  _page->click("#altoCard0 .close");
}

void App::chooseThePack(int unit, const std::string& file) const {
  const std::string drive = "#altoCard0 .drive:nth-of-type(" + std::to_string(unit + 1) + ")";
  _page->waitedForFunction("cycles => Module.roomCycles(0) > cycles", JSON(RESET_CYCLE), EXECUTIVE_TIMEOUT_MILLIS);
  openTheCard();
  _page->evaluate("() => new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(() => resolve(null))))");
  _page->chooseFile(drive + " .choosePack", file);
  _page->waitedForFunction("drive => document.querySelector(drive + ' .pack').textContent.endsWith('(from your computer)')", JSON(drive), STATUS_TIMEOUT_MILLIS);
  closeTheCard();
}

void App::startFromThePackOfDrive0() const {
  openTheCard();
  _page->click("#altoCard0 .startFromPack");
  _page->waitedForFunction("cycles => Module.roomCycles(0) < cycles", JSON(RESET_CYCLE), CYCLES_TIMEOUT_MILLIS);
  closeTheCard();
}

JSON App::scrolledAndFocused() const {
  return _page->evaluate("() => ({ scrollY: Math.round(window.scrollY), focused: document.activeElement.id })");
}

int App::inkOnTheScreen() const {
  const double height = _page->boundingBox("#altoScreen0")["height"].asNumber();
  return blackPointsOfThePNG(_page->screenshotOf("#altoScreen0"), { SCREEN_CORNER_ROWS, static_cast<int>(height) - SCREEN_CORNER_ROWS });
}

int App::inkOnTheScreenOnceDrawn() const {
  int ink = 0;
  Waiting::until([this, &ink]() {
    ink = inkOnTheScreen();
    return ink != 0;
  }, STATUS_TIMEOUT_MILLIS);
  return ink;
}

int App::blackPoints(const Rows& rows) const {
  return static_cast<int>(_page->evaluate(R"(([top, bottom]) => {
  const data = document.getElementById('altoScreen0').getContext('2d').getImageData(0, top, 606, bottom - top).data;
  let black = 0;
  for (let i = 0; i < data.length; i += 4) {
    black += data[i] === 0 ? 1 : 0;
  }
  return black;
})", JSON::array({ rows.top, rows.bottom })).asNumber());
}

int App::blackPointsOfThePNG(const std::string& bytes, const Rows& rows) const {
  return static_cast<int>(_page->evaluate(R"(async ([base64, top, bottom]) => {
  const bitmap = await createImageBitmap(await (await fetch('data:image/png;base64,' + base64)).blob());
  const canvas = new OffscreenCanvas(bitmap.width, bitmap.height);
  canvas.getContext('2d').drawImage(bitmap, 0, 0);
  const data = canvas.getContext('2d').getImageData(0, top, bitmap.width, bottom - top).data;
  let black = 0;
  for (let i = 0; i < data.length; i += 4) {
    black += data[i] < 32 && data[i + 3] === 255 ? 1 : 0;
  }
  return black;
})", JSON::array({ Base64::encoded(bytes), rows.top, rows.bottom })).asNumber());
}

void App::write(const std::string& file, const std::string& bytes) {
  std::ofstream(file, std::ios::binary) << bytes;
}

std::string App::pointAt(int x, int y) const {
  return _page->evaluate("([x, y]) => Array.from(document.getElementById('altoScreen0').getContext('2d').getImageData(x, y, 1, 1).data).join(',')", JSON::array({ x, y })).asString();
}

JSON App::shownSpeed() const {
  return _page->evaluate(R"(pattern => {
  const element = document.querySelector('#altoCard0 .speed');
  const ratio   = element.textContent.match(new RegExp(pattern));
  return { text: element.textContent, ratio: ratio === null ? null : Number(ratio[1]), colour: getComputedStyle(element).color };
})", SHOWN_RATIO);
}

void App::typeOnTheAlto(const std::vector<std::string>& codes) const {
  AltoKeyboard(*_page).type(codes);
}

void App::typeShifted(const std::string& code) const {
  AltoKeyboard(*_page).typeShifted(code);
}

void App::saveTheScreen(const std::string& file) const {
  write(file, _page->screenshotOf("#altoScreen0"));
}

void App::saveThePage(const std::string& file) const {
  write(file, _page->fullPageScreenshot());
}

void App::checkBanner(Report& report) const {
  const auto containing = [this](const std::vector<std::string>& marks) {
    std::vector<JSON> lines;
    for (const JSON& line : _page->console()) {
      for (const std::string& mark : marks) {
        if (line["text"].asString().find(mark) != std::string::npos) {
          lines.push_back(line);
          break;
        }
      }
    }
    return lines;
  };
  Waiting::until([&containing]() { return !containing({ BANNER_MARK }).empty(); }, BANNER_WAIT_MILLIS);
  const std::vector<JSON> messages = containing({ BANNER_MARK });
  const std::vector<JSON> lines    = containing({ "Workspace", BANNER_MARK });
  std::vector<std::string> texts;
  for (const JSON& line : lines) {
    texts.push_back(line["text"].asString());
  }
  report.check("app: prints the AltoBanner to the console as one message", messages.size() == 1 && lines.size() == 1, BrowserTests::json(texts));
  if (messages.empty()) {
    return;
  }
  const std::vector<JSON>& args      = messages[0]["args"].items();
  const bool               monospace = args.size() == 2 && args[0].kind() == JSON::Kind::STRING && args[0].asString().compare(0, 2, "%c") == 0 && args[1] == JSON(MONOSPACE);
  JSON                     style     = JSON::array({});
  for (size_t arg = 1; arg < args.size(); arg++) {
    style.add(args[arg]);
  }
  report.check("app: prints the banner monospace, its spaces kept: \"%c\" and \"" + MONOSPACE + "\"", monospace, style.stringify());
  const bool shown = _page->evaluate("mark => document.body.innerText.includes(mark)", BANNER_MARK).asBoolean();
  report.check("app: keeps the banner off the page, on the console only", !shown, shown ? "true" : "false");
}

void App::checkNoPageErrors(Report& report) const {
  report.check("app: no page errors", _page->errors().empty(), BrowserTests::json(_page->errors()));
}

App::InitScripts App::recordingCompiledFunctions(const InitScripts& initScripts) {
  InitScripts recording = { { RECORD_COMPILED_FUNCTIONS, JSON() } };
  recording.insert(recording.end(), initScripts.begin(), initScripts.end());
  return recording;
}

std::shared_ptr<Route> App::servedRun(const JSON& run) {
  return Route::fulfill(200, "application/json", run.stringify());
}

std::shared_ptr<Route> App::servedT80Image() {
  return Route::fulfill(200, "application/gzip", Gzip::of(std::string(T80_IMAGE_BYTES, '\0')));
}

std::vector<std::string> App::requestsWhere(const std::function<bool(const std::string& request)>& wanted) const {
  std::vector<std::string> requests;
  for (const std::string& request : _page->requests()) {
    if (wanted(request)) {
      requests.push_back(request);
    }
  }
  return requests;
}

bool App::runsPastTheExecutive() const {
  const bool executive = _page->waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(EXECUTIVE_CYCLE), EXECUTIVE_TIMEOUT_MILLIS);
  return executive && halt().isNull();
}

JSON App::halt() const {
  const JSON halted = _page->evaluate("() => window.interimHalts.length === 0 ? null : { halt: window.interimHalts[0] }");
  return halted.isNull() ? halted : halted["halt"];
}

void App::waitForTheAnswerOf(const Page& page, int machine) {
  waitForCycles(page, machine, ANSWER_CYCLES, EXECUTIVE_TIMEOUT_MILLIS);
}

JSON App::cyclesOf(const Page& page) {
  return page.evaluate("() => Array.from(document.querySelectorAll('#roomScreens canvas')).map((canvas, machine) => Module.roomCycles(machine))");
}

std::string App::withCycles(const std::string& got, const Page& page) {
  return got + ", at cycles " + cyclesOf(page).stringify();
}

void App::waitForCycles(const Page& page, int machine, long long cycles, int timeoutMillis) {
  const double from = page.evaluate("machine => Module.roomCycles(machine)", machine).asNumber();
  page.waitForFunction("([machine, until]) => Module.roomCycles(machine) >= until || window.interimHalts.length > 0", JSON::array({ machine, from + cycles }), timeoutMillis);
}

bool App::skipsWithoutXMSMALL(Report& report, const Resources& resources, const std::string& what) {
  if (resources.bootXMSMALL()) {
    return false;
  }
  report.log("SKIP app: " + what + " (no PROMs or xmsmall.dsk in " + resources.folder() + "/restricted/contralto2)");
  return true;
}

bool App::endsWith(const std::string& text, const std::string& end) {
  return text.size() >= end.size() && text.compare(text.size() - end.size(), end.size(), end) == 0;
}

App::Routes App::withoutPROMs(const Routes& routes) {
  Routes without = { { "**/ROM/AltoII/*", Route::notFound() } };
  without.insert(without.end(), routes.begin(), routes.end());
  return without;
}
