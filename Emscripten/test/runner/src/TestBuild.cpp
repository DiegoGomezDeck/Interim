#include "TestBuild.hpp"


static std::string withoutTrailingSlash(const std::string& path) {
  return path.size() > 1 && path.back() == '/' ? path.substr(0, path.size() - 1) : path;
}

TestBuild::TestBuild(const std::string& build, const std::string& resources) :
  _build(withoutTrailingSlash(build)),
  _resources(withoutTrailingSlash(resources))
{
}

const std::string& TestBuild::build() const {
  return _build;
}

const std::string& TestBuild::resources() const {
  return _resources;
}

std::string TestBuild::app(const std::string& relative) const {
  return _build + "/app/" + relative;
}

std::string TestBuild::test(const std::string& relative) const {
  return _build + "/test/" + relative;
}

std::string TestBuild::restricted(const std::string& relative) const {
  return _resources + "/restricted/" + relative;
}

std::string TestBuild::output(const std::string& name) const {
  return _build + "/" + name;
}

bool TestBuild::isDebug() const {
  return _build.size() >= 6 && _build.compare(_build.size() - 6, 6, "/debug") == 0;
}
