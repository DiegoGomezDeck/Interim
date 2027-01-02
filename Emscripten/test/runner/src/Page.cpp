#include "Page.hpp"

#include "Base64.hpp"
#include "KeyValues.hpp"

#include <chrono>
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <thread>



const std::string Page::CLICK_POINT = R"(async selector => {
  const element        = document.querySelector(selector);
  const middleInAFrame = () => new Promise(resolve => requestAnimationFrame(() => {
    const box = element.getBoundingClientRect();
    resolve({ x: box.left + box.width / 2, y: box.top + box.height / 2 });
  }));
  element.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  const before   = await middleInAFrame();
  const { x, y } = await middleInAFrame();
  const hit      = document.elementFromPoint(x, y);
  const ready    = x === before.x && y === before.y && hit !== null && element.contains(hit);
  if (ready) {
    window.interimClick = window.interimWatchClickOn(element);
  }
  return { x, y, ready };
})";

const std::string Page::PAGE_HOOKS = R"((() => {
  const post = (path, entry) => {
    try {
      const request = new XMLHttpRequest();
      request.open('POST', path, false);
      request.setRequestHeader('Content-Type', 'application/json');
      request.send(JSON.stringify(entry));
    }
    catch (error) {
    }
  };
  const valueOf = argument => {
    try {
      const value = JSON.parse(JSON.stringify(argument));
      return value === undefined ? String(argument) : value;
    }
    catch (error) {
      return String(argument);
    }
  };
  for (const [method, type] of [['log', 'log'], ['info', 'info'], ['warn', 'warning'], ['error', 'error'], ['debug', 'debug']]) {
    const native = console[method];
    console[method] = function(...args) {
      post('/__interim/console', { type, text: args.map(String).join(' '), args: args.map(valueOf) });
      return native.apply(this, args);
    };
  }
  const messageOf = thrown => thrown instanceof Error ? thrown.message.split('\n')[0] : String(thrown);
  window.addEventListener('error', event => post('/__interim/error', { message: event.error === undefined ? String(event.message) : messageOf(event.error) }));
  window.addEventListener('unhandledrejection', event => post('/__interim/error', { message: messageOf(event.reason) }));
  window.interimFileChooser = null;
  const nativeClick = HTMLInputElement.prototype.click;
  HTMLInputElement.prototype.click = function() {
    if (this.type === 'file') {
      window.interimFileChooser = this;
      return;
    }
    return nativeClick.apply(this, arguments);
  };
  window.interimWatchClickOn = element => {
    const types    = ['pointerdown', 'mousedown', 'pointerup', 'mouseup', 'click'];
    const received = [];
    let   landed   = true;
    const receive  = event => {
      if (event.type === 'pointerdown') {
        landed = element.contains(event.target) && !element.disabled;
      }
      received.push(event.type + ' ' + event.target.nodeName + '.' + event.target.className);
      if (!landed) {
        event.preventDefault();
        event.stopImmediatePropagation();
      }
    };
    types.forEach(type => window.addEventListener(type, receive, true));
    return {
      end: () => {
        types.forEach(type => window.removeEventListener(type, receive, true));
        return landed;
      },
      received
    };
  };
  window.interimWorkers = [];
  window.interimLanes   = [];
  const NativeWorker = window.Worker;
  window.Worker = class extends NativeWorker {
    constructor(url, ...options) {
      super(url, ...options);
      window.interimWorkers.push(new URL(url, location.href).pathname);
      const lane = { sent: [], heard: {} };
      window.interimLanes.push(lane);
      this.interimLane = lane;
      this.addEventListener('message', ({ data }) => { lane.heard[data.kind] = (lane.heard[data.kind] || 0) + 1; });
    }
    postMessage(message, ...transfer) {
      if (!['frame', 'mouseMoved'].includes(message.kind)) {
        this.interimLane.sent.push(message.kind);
      }
      return super.postMessage(message, ...transfer);
    }
  };
})();)";

const std::string Page::LANES = R"js(() => ({
  millis: Math.round(performance.now()),
  cycles: typeof Module === 'undefined' || !Module.roomCycles ? [] : Array.from(document.querySelectorAll('#roomScreens canvas')).map((canvas, machine) => Module.roomCycles(machine)),
  lanes:  window.interimLanes
}))js";

const std::string Page::ASK_FOR_THE_SETUP = "() => { window.interimAsksForTheSetup = true; }";

const std::string Page::SKIP_SETUP = R"js((() => {
  const read = Storage.prototype.getItem;
  Storage.prototype.getItem = function(key) {
    const kept = read.call(this, key);
    return kept === null && !window.interimAsksForTheSetup && key.startsWith('interim.setup.') && key !== 'interim.setup.last' ? '{"setup":{"titleBars":true}}' : kept;
  };
})();)js";

Page::Page(const BrowserDriver& chrome, const TestBuild& build, const Device& device, const std::string& pageLoadStrategy) :
  _site(build.build(), build.resources()),
  _downloadCount(0),
  _session(chrome.openSession(SessionOptions(_downloads.path(), pageLoadStrategy)))
{
  static_assert(HTTPClient::ANSWER_TIMEOUT_MILLIS > PAGE_LOAD_MILLIS, "a page may load longer than a WebDriver server may take to answer");
  _session->command("POST", "/timeouts", JSON::object({ { "script", 60000 }, { "pageLoad", JSON(PAGE_LOAD_MILLIS) } }));
  devTools("Emulation.setDeviceMetricsOverride", device.metrics());
  devTools("Emulation.setTouchEmulationEnabled", device.touch());
  devTools("Page.addScriptToEvaluateOnNewDocument", JSON::object({ { "source", PAGE_HOOKS } }));
  devTools("Page.addScriptToEvaluateOnNewDocument", JSON::object({ { "source", SKIP_SETUP } }));
  showMotion(false);
}

void Page::showMotion(bool shown) const {
  devTools("Emulation.setEmulatedMedia", JSON::object({ { "features", JSON::array({ JSON::object({ { "name", "prefers-reduced-motion" }, { "value", shown ? "no-preference" : "reduce" } }) }) } }));
}

TestSite& Page::site() {
  return _site;
}

std::string Page::origin() const {
  return _site.origin();
}

void Page::route(const std::string& glob, const std::shared_ptr<Route>& route) {
  _site.route(glob, route);
}

void Page::addInitScript(const std::string& function, const JSON& argument) {
  devTools("Page.addScriptToEvaluateOnNewDocument", JSON::object({ { "source", "(" + function + ")(" + argument.stringify() + ");" } }));
}

void Page::goTo(const std::string& pathAndQuery) const {
  _session->command("POST", "/url", JSON::object({ { "url", origin() + pathAndQuery } }));
}

JSON Page::devTools(const std::string& command, const JSON& parameters) const {
  return _session->command("POST", "/goog/cdp/execute", JSON::object({ { "cmd", command }, { "params", parameters } }));
}

JSON Page::execute(const std::string& script, const JSON& arguments) const {
  const JSON answer = devTools("Runtime.evaluate", JSON::object({ { "expression", "(async function() {\n" + script + "\n}).apply(null, " + arguments.stringify() + ")" }, { "awaitPromise", true }, { "returnByValue", true } }));
  if (answer.has("exceptionDetails")) {
    const JSON& details = answer["exceptionDetails"];
    const JSON& thrown  = details["exception"]["description"];
    throw std::runtime_error(thrown.kind() == JSON::Kind::STRING ? thrown.asString() : details["text"].asString());
  }
  return answer["result"].has("value") ? answer["result"]["value"] : JSON();
}

JSON Page::evaluate(const std::string& function, const JSON& argument) const {
  const JSON value = execute("return Promise.resolve((" + function + ")(arguments[0])).then(value => value === undefined ? null : JSON.stringify(value));", JSON::array({ argument }));
  return value.isNull() ? value : JSON::parse(value.asString());
}

JSON Page::poll(const std::string& function, const JSON& argument, int timeoutMillis) const {
  const std::string script = "const predicate = (" + function + R"();
const argument  = arguments[0];
const until     = performance.now() + arguments[1];
return new Promise((resolve, reject) => {
  const poll = () => {
    let value;
    try {
      value = predicate(argument);
    }
    catch (error) {
      reject(error);
      return;
    }
    if (value) {
      resolve({ value });
    }
    else if (performance.now() >= until) {
      resolve(null);
    }
    else {
      requestAnimationFrame(poll);
    }
  };
  poll();
});)";
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMillis);
  while (std::chrono::steady_clock::now() < deadline) {
    const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - std::chrono::steady_clock::now()).count();
    try {
      const JSON polled = execute(script, JSON::array({ argument, static_cast<long long>(std::min<long long>(left, SLICE_MILLIS)) }));
      if (!polled.isNull()) {
        return polled;
      }
    }
    catch (const std::exception& error) {
      if (!isNavigating(error.what())) {
        throw;
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
    }
  }
  return JSON();
}

JSON Page::waitForFunction(const std::string& function, const JSON& argument, int timeoutMillis) const {
  const JSON answer = poll(function, argument, timeoutMillis);
  if (answer.isNull()) {
    throw std::runtime_error("page.waitForFunction: Timeout " + std::to_string(timeoutMillis) + "ms exceeded. It waited for " + function + "; then the page had " + twoLooksAtTheLanes());
  }
  return answer["value"];
}

std::string Page::twoLooksAtTheLanes() const {
  try {
    const std::string first = evaluate(LANES).stringify();
    waitForTimeout(BETWEEN_LOOKS_MILLIS);
    return first + ", and later " + evaluate(LANES).stringify();
  }
  catch (const std::exception& error) {
    return std::string("no answer: ") + error.what();
  }
}

bool Page::waitedForFunction(const std::string& function, const JSON& argument, int timeoutMillis) const {
  try {
    return !poll(function, argument, timeoutMillis).isNull();
  }
  catch (const std::exception&) {
    return false;
  }
}

bool Page::isNavigating(const std::string& error) {
  for (const std::string& sign : { "navigat", "context", "detached", "unload", "no such window", "stale element" }) {
    if (error.find(sign) != std::string::npos) {
      return true;
    }
  }
  return false;
}

void Page::waitForTimeout(int millis) const {
  std::this_thread::sleep_for(std::chrono::milliseconds(millis));
}

void Page::waitForLoad() const {
  waitForFunction("() => document.readyState === 'complete'");
}

void Page::waitForNetworkIdle() const {
  waitForLoad();
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(DEFAULT_TIMEOUT_MILLIS);
  while (!_site.isIdleFor(std::chrono::milliseconds(NETWORK_IDLE_MILLIS))) {
    if (std::chrono::steady_clock::now() > deadline) {
      throw std::runtime_error("page.waitForLoadState: Timeout " + std::to_string(DEFAULT_TIMEOUT_MILLIS) + "ms exceeded.");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
  }
}

std::string Page::textContent(const std::string& selector) const {
  return waitForFunction("selector => { const element = document.querySelector(selector); return element === null ? null : { text: element.textContent }; }", selector)["text"].asString();
}

JSON Page::boundingBox(const std::string& selector) const {
  return evaluate("selector => { const element = document.querySelector(selector); if (element === null) { return null; } const box = element.getBoundingClientRect(); return { x: box.x, y: box.y, width: box.width, height: box.height }; }", selector);
}

void Page::waitUntilActionable(const std::string& selector) const {
  waitForFunction(R"(selector => {
  const element = document.querySelector(selector);
  return element !== null && element.isConnected && element.getClientRects().length > 0 && getComputedStyle(element).visibility === 'visible' && !element.disabled;
})", selector);
}

void Page::click(const std::string& selector) const {
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(DEFAULT_TIMEOUT_MILLIS);
  for (;;) {
    waitUntilActionable(selector);
    JSON point;
    try {
      point = evaluate(CLICK_POINT, selector);
    }
    catch (const std::exception& error) {
      if (!isNavigating(error.what())) {
        throw;
      }
    }
    if (!point.isNull() && point["ready"].asBoolean()) {
      mouseClick(point["x"].asNumber(), point["y"].asNumber());
      if (landed()) {
        return;
      }
    }
    if (std::chrono::steady_clock::now() > deadline) {
      throw std::runtime_error("page.click: " + selector + " does not stand still or intercepts no pointer events at its middle");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
  }
}

bool Page::landed() const {
  try {
    return evaluate("() => window.interimClick === undefined || window.interimClick.end()").asBoolean();
  }
  catch (const std::exception& error) {
    if (!isNavigating(error.what())) {
      throw;
    }
    return true;
  }
}

void Page::mouseClick(double x, double y) const {
  const JSON mouse = JSON::object({
    { "type", "pointer" },
    { "id", "mouse" },
    { "parameters", JSON::object({ { "pointerType", "mouse" } }) },
    { "actions", JSON::array({
      JSON::object({ { "type", "pointerMove" }, { "duration", 0 }, { "origin", "viewport" }, { "x", static_cast<int>(std::floor(x)) }, { "y", static_cast<int>(std::floor(y)) } }),
      JSON::object({ { "type", "pointerDown" }, { "button", 0 } }),
      JSON::object({ { "type", "pointerUp" }, { "button", 0 } })
    }) }
  });
  _session->command("POST", "/actions", JSON::object({ { "actions", JSON::array({ mouse }) } }));
}

void Page::dispatchTouch(const std::string& type, const JSON& touchPoints) const {
  devTools("Input.dispatchTouchEvent", JSON::object({ { "type", type }, { "touchPoints", touchPoints } }));
}

void Page::pinchOnTheTrackpad(double x, double y, double delta) const {
  const int CONTROL = 2;
  devTools("Input.dispatchMouseEvent", JSON::object({ { "type", "mouseWheel" }, { "x", x }, { "y", y }, { "deltaX", 0 }, { "deltaY", delta }, { "modifiers", CONTROL } }));
}

void Page::performKey(const std::string& type, const std::string& code) const {
  const JSON keyboard = JSON::object({ { "type", "key" }, { "id", "keyboard" }, { "actions", JSON::array({ JSON::object({ { "type", type }, { "value", KeyValues::of(code) } }) }) } });
  _session->command("POST", "/actions", JSON::object({ { "actions", JSON::array({ keyboard }) } }));
}

void Page::keyDown(const std::string& code) const {
  performKey("keyDown", code);
}

void Page::keyUp(const std::string& code) const {
  performKey("keyUp", code);
}

void Page::focus(const std::string& selector) const {
  waitForFunction("selector => document.querySelector(selector) !== null", selector);
  evaluate("selector => document.querySelector(selector).focus()", selector);
}

void Page::selectOption(const std::string& selector, int index) const {
  waitUntilActionable(selector);
  evaluate(R"(([selector, index]) => {
  const select = document.querySelector(selector);
  select.selectedIndex = index;
  select.dispatchEvent(new Event('input', { bubbles: true }));
  select.dispatchEvent(new Event('change', { bubbles: true }));
})", JSON::array({ selector, index }));
}

std::string Page::title() const {
  return _session->command("GET", "/title", JSON()).asString();
}

std::string Page::screenshot(const JSON& clip) const {
  JSON scaled = clip;
  scaled.set("scale", 1);
  return Base64::decoded(devTools("Page.captureScreenshot", JSON::object({ { "format", "png" }, { "clip", scaled } }))["data"].asString());
}

std::string Page::screenshotOf(const std::string& selector) const {
  waitUntilActionable(selector);
  return screenshot(evaluate(R"(selector => {
  const element = document.querySelector(selector);
  element.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  const box = element.getBoundingClientRect();
  return { x: box.x + window.scrollX, y: box.y + window.scrollY, width: box.width, height: box.height };
})", selector));
}

std::string Page::fullPageScreenshot() const {
  const JSON size = evaluate("() => ({ x: 0, y: 0, width: document.documentElement.scrollWidth, height: document.documentElement.scrollHeight, scale: 1 })");
  return Base64::decoded(devTools("Page.captureScreenshot", JSON::object({ { "format", "png" }, { "captureBeyondViewport", true }, { "clip", size } }))["data"].asString());
}

Page::FileChooser Page::chooseFile(const std::string& selector, const std::string& file) const {
  evaluate("() => { window.interimFileChooser = null; }");
  click(selector);
  if (!waitedForFunction("() => window.interimFileChooser !== null", JSON(), FILE_CHOOSER_MILLIS)) {
    throw std::runtime_error("page.chooseFile: " + selector + " opened no file chooser; its click was received as " + evaluate("() => window.interimClick.received").stringify());
  }
  const JSON shown   = evaluate("() => ({ multiple: window.interimFileChooser.multiple, accept: window.interimFileChooser.getAttribute('accept') })");
  const JSON chooser = devTools("Runtime.evaluate", JSON::object({ { "expression", "window.interimFileChooser" } }));
  devTools("DOM.setFileInputFiles", JSON::object({ { "files", JSON::array({ _chosenFiles.copyOf(file) }) }, { "objectId", chooser["result"]["objectId"] } }));
  return FileChooser{ shown["multiple"].asBoolean(), shown["accept"].asString() };
}

Page::Download Page::download(const std::string& selector) const {
  const std::string folder = _downloads.file(std::to_string(_downloadCount++));
  std::filesystem::create_directories(folder);
  devTools("Browser.setDownloadBehavior", JSON::object({ { "behavior", "allow" }, { "downloadPath", folder } }));
  click(selector);
  const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(DOWNLOAD_MILLIS);
  while (std::chrono::steady_clock::now() < deadline) {
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
    std::vector<std::filesystem::path> files;
    bool                               partial = false;
    for (const auto& entry : std::filesystem::directory_iterator(folder)) {
      partial = partial || entry.path().extension() == ".crdownload";
      files.push_back(entry.path());
    }
    if (files.size() == 1 && !partial) {
      return Download{ files[0].filename().string(), files[0].string(), TestSite::readFile(files[0].string()) };
    }
  }
  throw std::runtime_error("page.waitForEvent: Timeout " + std::to_string(DOWNLOAD_MILLIS) + "ms exceeded while waiting for event \"download\"");
}

void Page::grantClipboard() const {
  devTools("Browser.grantPermissions", JSON::object({ { "origin", origin() }, { "permissions", JSON::array({ "clipboardReadWrite", "clipboardSanitizedWrite" }) } }));
}

std::vector<std::string> Page::workers() const {
  std::vector<std::string> workers;
  const JSON started = evaluate("() => window.interimWorkers || []");
  for (const JSON& worker : started.items()) {
    workers.push_back(worker.asString());
  }
  return workers;
}

std::vector<std::string> Page::errors() const {
  return _site.errors();
}

std::vector<JSON> Page::console() const {
  return _site.console();
}

std::vector<std::string> Page::requests() const {
  _requestLog.add(_session->command("POST", "/se/log", JSON::object({ { "type", "performance" } })));
  return _requestLog.paths(_site.requests());
}
