#include "Route.hpp"


namespace {
  class FulfilledRoute : public Route {
  private:
    const HTTPResponse _response;

  public:
    explicit FulfilledRoute(const HTTPResponse& response) :
      _response(response)
    {
    }

    HTTPResponse respond(const HTTPRequest&, const Serve&, const RouteGate&) const override {
      return _response;
    }

  };

  class ServedRoute : public Route {
  public:
    HTTPResponse respond(const HTTPRequest& request, const Serve& serve, const RouteGate&) const override {
      return serve(request);
    }

  };

  class NotIsolatedRoute : public Route {
  private:
    const std::shared_ptr<Route> _route;

  public:
    explicit NotIsolatedRoute(const std::shared_ptr<Route>& route) :
      _route(route)
    {
    }

    HTTPResponse respond(const HTTPRequest& request, const Serve& serve, const RouteGate& gate) const override {
      return _route->respond(request, serve, gate).embedding("unsafe-none");
    }

  };

  class HeldRoute : public Route {
  public:
    HTTPResponse respond(const HTTPRequest& request, const Serve& serve, const RouteGate& gate) const override {
      gate.waitUntilReleased();
      return serve(request);
    }

  };

  class NeverAnsweredRoute : public Route {
  public:
    HTTPResponse respond(const HTTPRequest&, const Serve&, const RouteGate& gate) const override {
      gate.waitUntilClosed();
      return HTTPResponse(404, "", "");
    }

  };
}

std::shared_ptr<Route> Route::fulfill(int status, const std::string& contentType, const std::string& body) {
  return std::make_shared<FulfilledRoute>(HTTPResponse(status, contentType, body));
}

std::shared_ptr<Route> Route::notFound() {
  return fulfill(404, "", "");
}

std::shared_ptr<Route> Route::withoutIsolation() {
  return withoutIsolation(std::make_shared<ServedRoute>());
}

std::shared_ptr<Route> Route::withoutIsolation(const std::shared_ptr<Route>& route) {
  return std::make_shared<NotIsolatedRoute>(route);
}

std::shared_ptr<Route> Route::held() {
  return std::make_shared<HeldRoute>();
}

std::shared_ptr<Route> Route::neverAnswered() {
  return std::make_shared<NeverAnsweredRoute>();
}
