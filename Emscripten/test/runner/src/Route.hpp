#ifndef Route_hpp
#define Route_hpp

#include "HTTPRequest.hpp"
#include "HTTPResponse.hpp"
#include "RouteGate.hpp"

#include <functional>
#include <memory>
#include <string>


class Route {
public:
  using Serve = std::function<HTTPResponse(const HTTPRequest& request)>;

  virtual ~Route() = default;

  virtual HTTPResponse respond(const HTTPRequest& request, const Serve& serve, const RouteGate& gate) const = 0;

  static std::shared_ptr<Route> fulfill(int status, const std::string& contentType, const std::string& body);

  static std::shared_ptr<Route> notFound();

  static std::shared_ptr<Route> withoutIsolation();

  static std::shared_ptr<Route> withoutIsolation(const std::shared_ptr<Route>& route);

  static std::shared_ptr<Route> held();

  static std::shared_ptr<Route> neverAnswered();

};


#endif
