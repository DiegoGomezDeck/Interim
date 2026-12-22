#include "WebDriverSession.hpp"

#include "Interruption.hpp"

#include <exception>
#include <stdexcept>


WebDriverSession::WebDriverSession(const HTTPClient& server, const JSON& capabilities) :
  _server(server)
{
  const JSON body = JSON::object({ { "capabilities", JSON::object({ { "alwaysMatch", capabilities } }) } });
  _id = valueOfAsking(HTTPRequest("POST", "/session", "application/json", body.stringify()))["sessionId"].asString();
}

WebDriverSession::~WebDriverSession() {
  try {
    _server.request(HTTPRequest("DELETE", "/session/" + _id, "", ""));
  }
  catch (const std::exception&) {
  }
}

const std::string& WebDriverSession::id() const {
  return _id;
}

JSON WebDriverSession::command(const std::string& method, const std::string& path, const JSON& body) const {
  const std::string text = body.isNull() ? "" : body.stringify();
  return valueOfAsking(HTTPRequest(method, "/session/" + _id + path, text.empty() ? "" : "application/json", text));
}

JSON WebDriverSession::valueOfAsking(const HTTPRequest& request) const {
  if (Interruption::came()) {
    throw std::runtime_error("interrupted");
  }
  return valueOf(_server.request(request));
}

JSON WebDriverSession::valueOf(const HTTPResponse& response) {
  const JSON value = JSON::parse(response.body())["value"];
  if (response.status() != 200) {
    throw std::runtime_error(value["error"].asString() + ": " + value["message"].asString());
  }
  return value;
}
