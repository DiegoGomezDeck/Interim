#include "BrowserTests.hpp"

#include "JSON.hpp"


BrowserTests::BrowserTests(const TestBuild& build, const BrowserDriver& chrome, BrowserDriver& webKit) :
  _build(build),
  _chrome(chrome),
  _webKit(webKit)
{
}

const TestBuild& BrowserTests::build() const {
  return _build;
}

BrowserDriver& BrowserTests::webKit() const {
  return _webKit;
}

std::unique_ptr<Page> BrowserTests::newPage(const Device& device, const std::string& pageLoadStrategy) const {
  return std::make_unique<Page>(_chrome, _build, device, pageLoadStrategy);
}

std::string BrowserTests::json(const std::vector<std::string>& texts) {
  JSON list = JSON::array({});
  for (const std::string& text : texts) {
    list.add(text);
  }
  return list.stringify();
}
