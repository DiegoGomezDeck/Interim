#ifndef SnapshotProposal_hpp
#define SnapshotProposal_hpp

#include <ctime>
#include <string>


class SnapshotProposal {
private:
  static const size_t DATE_SIZE = 32;

public:
  static std::string of(const std::string& demo, std::time_t at);

};


#endif
