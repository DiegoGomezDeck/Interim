#include "MarkedPage.hpp"

#include <fstream>
#include <iterator>


std::shared_ptr<Route> MarkedPage::with(const TestBuild& build, const std::string& name, const std::string& attribute) {
  const std::string opening = "<html ";
  std::ifstream     file(build.app(name));
  std::string       page((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  page.replace(page.find(opening), opening.size(), opening + attribute + " ");
  return Route::fulfill(200, "text/html", page);
}
