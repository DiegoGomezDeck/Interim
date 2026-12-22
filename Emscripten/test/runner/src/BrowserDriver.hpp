#ifndef BrowserDriver_hpp
#define BrowserDriver_hpp

#include "SessionOptions.hpp"
#include "WebDriverSession.hpp"

#include <memory>
#include <string>


class BrowserDriver {
public:
  virtual ~BrowserDriver() = default;

  virtual std::string missing() const = 0;

  virtual void start() = 0;

  virtual std::unique_ptr<WebDriverSession> openSession(const SessionOptions& options) const = 0;

};


#endif
