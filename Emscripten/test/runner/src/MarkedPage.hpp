#ifndef MarkedPage_hpp
#define MarkedPage_hpp

#include "Route.hpp"
#include "TestBuild.hpp"

#include <memory>
#include <string>


class MarkedPage {
public:
  static std::shared_ptr<Route> with(const TestBuild& build, const std::string& name, const std::string& attribute);

};


#endif
