#ifndef WebKitDriver_hpp
#define WebKitDriver_hpp

#include "BrowserDriver.hpp"
#include "ChildProcess.hpp"
#include "JSON.hpp"
#include "WebDriverServer.hpp"

#include <memory>
#include <string>
#include <vector>


class WebKitDriver : public BrowserDriver {
private:
  static const std::vector<std::string> MINIBROWSERS;
  static const std::string              XVFB;

  const std::string                _driver;
  const std::string                _miniBrowser;
  std::unique_ptr<ChildProcess>    _xvfb;
  std::unique_ptr<WebDriverServer> _server;

  static std::string installedMiniBrowser();

  static std::string display();

public:
  WebKitDriver(const std::string& driver, const std::string& miniBrowser);

  static std::unique_ptr<WebKitDriver> fromTheEnvironment();

  JSON capabilities() const;

  std::string missing() const override;

  void start() override;

  std::unique_ptr<WebDriverSession> openSession(const SessionOptions& options) const override;

};


#endif
