#include "RoomWithOwnROMs.hpp"

#include "Resources.hpp"
#include "Route.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>


const std::string RoomWithOwnROMs::QUERY        = "?room=rooms/own-roms.json";
const std::string RoomWithOwnROMs::ROOM_FILE    = "rooms/own-roms.json";
const std::string RoomWithOwnROMs::ONE_FOLDER   = "roms/one";
const std::string RoomWithOwnROMs::OTHER_FOLDER = "roms/other";
const std::string RoomWithOwnROMs::ROOM         = R"json({"name":"Own ROMs","machines":[{"label":"One","hostAddress":"101","roms":"roms/one","drive0":null},
  {"label":"Other","hostAddress":"102","roms":"roms/other","drive0":null},{"label":"Alone","roms":"roms/one","drive0":null}]})json";

App::Routes RoomWithOwnROMs::room() {
  return { { "**/rooms/own-roms.json", Route::fulfill(200, "application/json", ROOM) }, { "**/restricted/**", Route::notFound() } };
}

App::Routes RoomWithOwnROMs::servedROMs() {
  App::Routes routes;
  addROMs(&routes, ONE_FOLDER);
  addROMs(&routes, OTHER_FOLDER);
  return routes;
}

App::Routes RoomWithOwnROMs::served() {
  App::Routes       routes = room();
  const App::Routes roms   = servedROMs();
  routes.insert(routes.end(), roms.begin(), roms.end());
  return routes;
}

App::Routes RoomWithOwnROMs::servedAsTheOnlyDemo(const TestBuild& build) {
  const std::string opening = "<html ";
  std::ifstream     file(build.app("room.html"));
  std::string       page((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  page.replace(page.find(opening), opening.size(), opening + "data-demo=\"" + ROOM_FILE + "\" ");
  App::Routes routes = served();
  routes.push_back({ "**/room.html", Route::fulfill(200, "text/html", page) });
  return routes;
}

App::Routes RoomWithOwnROMs::withATruncatedOtherROM() {
  App::Routes routes = room();
  addROMs(&routes, ONE_FOLDER);
  routes.push_back({ "**/" + OTHER_FOLDER + "/*", Route::fulfill(200, "application/octet-stream", std::string(1, '\0')) });
  return routes;
}

App::Routes RoomWithOwnROMs::withoutTheOtherROMs() {
  App::Routes routes = room();
  addROMs(&routes, ONE_FOLDER);
  routes.push_back({ "**/" + OTHER_FOLDER + "/*", Route::notFound() });
  return routes;
}

void RoomWithOwnROMs::addROMs(App::Routes* routes, const std::string& folder) {
  for (const std::string& file : filesOf(folder)) {
    routes->push_back({ "**/" + file, Route::fulfill(200, "application/octet-stream", std::string(static_cast<size_t>(bytesOf(file)), '\0')) });
  }
}

std::vector<std::string> RoomWithOwnROMs::filesOf(const std::string& folder) {
  std::vector<std::string> files;
  for (const std::string& prom : Resources::ALTO_II_PROMS) {
    files.push_back(folder + "/" + prom);
  }
  files.push_back(folder + "/ACSOURCE.OLD");
  return files;
}

int RoomWithOwnROMs::bytesOf(const std::string& prom) {
  return prom.find("/U") == std::string::npos ? OTHER_PROM_BYTES : MICROCODE_PROM_BYTES;
}

std::vector<std::string> RoomWithOwnROMs::files() {
  std::vector<std::string>       files = filesOf(ONE_FOLDER);
  const std::vector<std::string> other = filesOf(OTHER_FOLDER);
  files.insert(files.end(), other.begin(), other.end());
  std::sort(files.begin(), files.end());
  return files;
}

std::vector<std::string> RoomWithOwnROMs::romsFetchedBy(const Page& page) {
  const std::string        app = "/app/";
  std::vector<std::string> fetched;
  for (const std::string& request : page.requests()) {
    if (request.rfind(app + "roms/", 0) == 0 || request.find("/ROM/") != std::string::npos) {
      fetched.push_back(request.substr(app.size()));
    }
  }
  std::sort(fetched.begin(), fetched.end());
  return fetched;
}
