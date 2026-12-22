#ifndef TestBuild_hpp
#define TestBuild_hpp

#include <string>


class TestBuild {
private:
  std::string _build;
  std::string _resources;

public:
  TestBuild(const std::string& build, const std::string& resources);

  const std::string& build() const;

  const std::string& resources() const;

  std::string app(const std::string& relative) const;

  std::string test(const std::string& relative) const;

  std::string restricted(const std::string& relative) const;

  std::string output(const std::string& name) const;

  bool isDebug() const;

};


#endif
