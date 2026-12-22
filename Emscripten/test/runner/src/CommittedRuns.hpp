#ifndef CommittedRuns_hpp
#define CommittedRuns_hpp

#include "JSON.hpp"

#include <string>
#include <vector>


class CommittedRuns {
public:
  struct Run {
    std::string file;
    std::string text;
    JSON        run;
  };

private:
  const std::string _folder;

public:
  explicit CommittedRuns(const std::string& folder);

  std::vector<Run> all() const;

  JSON named(const std::string& file) const;

};


#endif
