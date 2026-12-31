#include "TestSite.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


const std::string TestSite::CONSOLE_PATH     = "/__interim/console";
const std::string TestSite::ERROR_PATH       = "/__interim/error";
const std::string TestSite::WEBKIT_ROOM_PAGE = "/app/webkit-room.html";
const std::string TestSite::SAVED_SNAPSHOTS  = "/app/snapshots.json";

const std::string TestSite::RECORD_WHAT_THE_PAGE_THROWS_AND_COMPILES = R"(function recordWhatThePageThrowsAndCompiles() {
  window.interimErrors   = [];
  window.interimCompiled = [];
  window.addEventListener('error', event => window.interimErrors.push(event.message + ' at ' + event.filename + ':' + event.lineno + ':' + event.colno));
  window.addEventListener('unhandledrejection', event => window.interimErrors.push(String(event.reason)));
  const compiled = (how, source) => window.interimCompiled.push(how + ': ' + String(source).substring(0, 200));
  const NativeFunction = Function;
  window.Function = function(...parameterAndBody) {
    compiled('new Function', parameterAndBody.join(', '));
    return NativeFunction(...parameterAndBody);
  };
  window.Function.prototype = NativeFunction.prototype;
  const nativeEval = window.eval;
  window.eval = source => {
    compiled('eval', source);
    return nativeEval(source);
  };
  for (const timer of ['setTimeout', 'setInterval']) {
    const nativeTimer = window[timer];
    window[timer] = (handler, ...rest) => {
      if (typeof handler === 'string') {
        compiled(timer, handler);
      }
      return nativeTimer(handler, ...rest);
    };
  }
})";

TestSite::TestSite(const std::string& build, const std::string& resources) :
  _build(build),
  _resources(resources),
  _answering(0),
  _lastAnswered(std::chrono::steady_clock::now()),
  _server([this](const HTTPRequest& request) { return answer(request); })
{
}

TestSite::~TestSite() {
  _gate.close();
  _server.stop();
}

int TestSite::port() const {
  return _server.port();
}

std::string TestSite::origin() const {
  return "http://127.0.0.1:" + std::to_string(port());
}

void TestSite::route(const std::string& glob, const std::shared_ptr<Route>& route) {
  std::lock_guard<std::mutex> lock(_mutex);
  _routes.emplace_back(Glob(glob), route);
}

void TestSite::release() {
  _gate.release();
}

std::vector<std::string> TestSite::requests() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _requests;
}

std::vector<JSON> TestSite::console() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _console;
}

std::vector<std::string> TestSite::errors() const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _errors;
}

bool TestSite::isIdleFor(std::chrono::milliseconds quiet) const {
  std::lock_guard<std::mutex> lock(_mutex);
  return _answering == 0 && std::chrono::steady_clock::now() - _lastAnswered >= quiet;
}

HTTPResponse TestSite::answer(const HTTPRequest& request) {
  if (request.path() == CONSOLE_PATH || request.path() == ERROR_PATH) {
    return answerTheTest(request);
  }
  std::shared_ptr<Route> route;
  {
    std::lock_guard<std::mutex> lock(_mutex);
    _requests.push_back(request.target().substr(0, request.target().find('?')));
    _answering++;
    route = routeOf(request);
  }
  const HTTPResponse response = (route == nullptr ? serve(request) : route->respond(request, [this](const HTTPRequest& served) { return serve(served); }, _gate)).isolated();
  std::lock_guard<std::mutex> lock(_mutex);
  _answering--;
  _lastAnswered = std::chrono::steady_clock::now();
  return response;
}

HTTPResponse TestSite::answerTheTest(const HTTPRequest& request) {
  const JSON                  posted = JSON::parse(request.body());
  std::lock_guard<std::mutex> lock(_mutex);
  if (request.path() == CONSOLE_PATH) {
    _console.push_back(posted);
  }
  else {
    _errors.push_back(posted["message"].asString());
  }
  return HTTPResponse(204, "", "");
}

std::shared_ptr<Route> TestSite::routeOf(const HTTPRequest& request) const {
  const std::string url = origin() + request.target();
  for (auto route = _routes.rbegin(); route != _routes.rend(); ++route) {
    if (route->first.matches(url)) {
      return route->second;
    }
  }
  return nullptr;
}

HTTPResponse TestSite::serve(const HTTPRequest& request) const {
  const std::string path = request.path();
  if (path == WEBKIT_ROOM_PAGE) {
    return HTTPResponse(200, "text/html", webKitPage("room.html"));
  }
  if (!startsWith(path, "/app/") && endsWith(path, ".html")) {
    const std::string name = std::filesystem::path(path).stem().string();
    return HTTPResponse(200, "text/html", programPage(name));
  }
  const std::string file = fileFor(path);
  if (path == SAVED_SNAPSHOTS || !std::filesystem::is_regular_file(file)) {
    return HTTPResponse(404, "", "");
  }
  return HTTPResponse(200, contentTypeOf(file), readFile(file));
}

std::string TestSite::fileFor(const std::string& path) const {
  if (startsWith(path, "/app/restricted/")) {
    return _resources + "/restricted/" + path.substr(std::string("/app/restricted/").size());
  }
  if (startsWith(path, "/resources/")) {
    return _resources + "/" + path.substr(std::string("/resources/").size());
  }
  if (startsWith(path, "/app/")) {
    return _build + "/app/" + (endsWith(path, "/") ? "index.html" : path.substr(std::string("/app/").size()));
  }
  return _build + "/test/" + std::filesystem::path(path).filename().string();
}

std::string TestSite::webKitPage(const std::string& name) const {
  std::string  page = readFile(_build + "/app/" + name);
  const size_t head = page.find("<head>");
  if (head == std::string::npos) {
    throw std::runtime_error("no <head> in " + name + " for the script that records what the page throws and compiles");
  }
  page.replace(head, std::string("<head>").size(), "<head>\n    <script>(" + RECORD_WHAT_THE_PAGE_THROWS_AND_COMPILES + ")();</script>");
  return page;
}

std::string TestSite::programPage(const std::string& name) {
  return "<!doctype html><html><head><meta charset=\"utf-8\"></head><body><script src=\"" + name + ".js\"></script></body></html>";
}

std::string TestSite::contentTypeOf(const std::string& file) {
  const std::string extension = std::filesystem::path(file).extension().string();
  if (extension == ".html") {
    return "text/html";
  }
  if (extension == ".js") {
    return "text/javascript";
  }
  if (extension == ".wasm") {
    return "application/wasm";
  }
  if (extension == ".css") {
    return "text/css";
  }
  return "application/octet-stream";
}

std::string TestSite::readFile(const std::string& file) {
  std::ifstream input(file, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

bool TestSite::startsWith(const std::string& text, const std::string& start) {
  return text.compare(0, start.size(), start) == 0;
}

bool TestSite::endsWith(const std::string& text, const std::string& end) {
  return text.size() >= end.size() && text.compare(text.size() - end.size(), end.size(), end) == 0;
}
