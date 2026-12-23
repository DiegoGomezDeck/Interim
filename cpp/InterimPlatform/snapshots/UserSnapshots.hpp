#ifndef UserSnapshots_hpp
#define UserSnapshots_hpp

#include "NamedSnapshot.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <string>
#include <vector>


class UserSnapshots {
private:
  static const std::string EXTENSION;
  static const std::string UNNAMED;

  const std::string _folder;

  static std::string asFileName(const std::string& label);

  static std::string trimmed(const std::string& text);

  std::string newFileFor(const std::string& name) const;

public:
  UserSnapshots(const std::string& folder, const std::string& demo);

  const std::string& folder() const;

  std::vector<NamedSnapshot> all() const;

  void save(const std::string& label, const RoomSnapshot& snapshot) const;

  void remove(const NamedSnapshot& snapshot) const;

};


#endif
