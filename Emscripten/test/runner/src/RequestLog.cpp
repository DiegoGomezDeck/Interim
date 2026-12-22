#include "RequestLog.hpp"

#include <algorithm>


const std::string RequestLog::HOOKS_PATH = "/__interim";

std::string RequestLog::pathOf(const std::string& url) {
  const size_t host = url.find("://");
  const size_t path = url.find('/', host + 3);
  if (path == std::string::npos) {
    return "/";
  }
  return url.substr(path, url.find_first_of("?#", path) - path);
}

void RequestLog::add(const JSON& performanceEntries) {
  for (const JSON& entry : performanceEntries.items()) {
    const JSON message = JSON::parse(entry["message"].asString())["message"];
    if (message["method"] != JSON("Network.requestWillBeSent")) {
      continue;
    }
    const std::string url = message["params"]["request"]["url"].asString();
    if (url.rfind("http://", 0) != 0 && url.rfind("https://", 0) != 0) {
      continue;
    }
    const std::string path = pathOf(url);
    if (path.rfind(HOOKS_PATH, 0) != 0) {
      _sent.push_back(path);
    }
  }
}

std::vector<std::string> RequestLog::paths(const std::vector<std::string>& served) const {
  std::vector<std::string> paths     = _sent;
  std::vector<std::string> unmatched = _sent;
  for (const std::string& path : served) {
    const auto sent = std::find(unmatched.begin(), unmatched.end(), path);
    if (sent == unmatched.end()) {
      paths.push_back(path);
    }
    else {
      unmatched.erase(sent);
    }
  }
  return paths;
}
