#ifndef TestSite_hpp
#define TestSite_hpp

#include "Glob.hpp"
#include "HTTPServer.hpp"
#include "JSON.hpp"
#include "Route.hpp"
#include "RouteGate.hpp"

#include <chrono>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>


class TestSite {
public:
  static const std::string WEBKIT_ROOM_PAGE;
  static const std::string SAVED_SNAPSHOTS;

private:
  static const std::string CONSOLE_PATH;
  static const std::string ERROR_PATH;
  static const std::string RECORD_WHAT_THE_PAGE_THROWS_AND_COMPILES;

  const std::string                                     _build;
  const std::string                                     _resources;
  mutable std::mutex                                    _mutex;
  std::vector<std::pair<Glob, std::shared_ptr<Route>>> _routes;
  std::vector<std::string>                              _requests;
  std::vector<JSON>                                     _console;
  std::vector<std::string>                              _errors;
  int                                                   _answering;
  std::chrono::steady_clock::time_point                 _lastAnswered;
  RouteGate                                             _gate;
  HTTPServer                                            _server;

  HTTPResponse answer(const HTTPRequest& request);

  HTTPResponse answerTheTest(const HTTPRequest& request);

  std::shared_ptr<Route> routeOf(const HTTPRequest& request) const;

  HTTPResponse serve(const HTTPRequest& request) const;

  std::string fileFor(const std::string& path) const;

  std::string webKitPage(const std::string& name) const;

  static std::string programPage(const std::string& name);

  static std::string contentTypeOf(const std::string& file);

  static bool startsWith(const std::string& text, const std::string& start);

  static bool endsWith(const std::string& text, const std::string& end);

public:
  TestSite(const std::string& build, const std::string& resources);

  TestSite(const TestSite&) = delete;

  TestSite& operator=(const TestSite&) = delete;

  ~TestSite();

  int port() const;

  std::string origin() const;

  void route(const std::string& glob, const std::shared_ptr<Route>& route);

  void release();

  std::vector<std::string> requests() const;

  std::vector<JSON> console() const;

  std::vector<std::string> errors() const;

  bool isIdleFor(std::chrono::milliseconds quiet) const;

  static std::string readFile(const std::string& file);

};


#endif
