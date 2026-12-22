#ifndef BrowserTests_hpp
#define BrowserTests_hpp

#include "BrowserDriver.hpp"
#include "Device.hpp"
#include "Page.hpp"
#include "TestBuild.hpp"

#include <memory>
#include <string>
#include <vector>


class BrowserTests {
private:
  const TestBuild      _build;
  const BrowserDriver& _chrome;
  BrowserDriver&       _webKit;

public:
  BrowserTests(const TestBuild& build, const BrowserDriver& chrome, BrowserDriver& webKit);

  const TestBuild& build() const;

  BrowserDriver& webKit() const;

  std::unique_ptr<Page> newPage(const Device& device = Device::window(1280, 720), const std::string& pageLoadStrategy = "normal") const;

  static std::string json(const std::vector<std::string>& texts);

};


#endif
