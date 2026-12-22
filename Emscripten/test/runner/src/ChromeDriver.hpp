#ifndef ChromeDriver_hpp
#define ChromeDriver_hpp

#include "BrowserDriver.hpp"
#include "JSON.hpp"
#include "WebDriverServer.hpp"

#include <memory>
#include <string>
#include <vector>


class ChromeDriver : public BrowserDriver {
private:
  static const std::vector<std::string> SWITCHES;

  const std::string                _driver;
  const std::string                _browser;
  std::unique_ptr<WebDriverServer> _server;

public:
  ChromeDriver(const std::string& driver, const std::string& browser);

  static std::unique_ptr<ChromeDriver> fromTheEnvironment();

  JSON capabilities(const SessionOptions& options) const;

  std::string missing() const override;

  void start() override;

  std::unique_ptr<WebDriverSession> openSession(const SessionOptions& options) const override;

};


#endif
