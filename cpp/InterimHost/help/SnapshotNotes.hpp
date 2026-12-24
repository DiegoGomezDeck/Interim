#ifndef SnapshotNotes_hpp
#define SnapshotNotes_hpp

#include <string>


class SnapshotNotes {
private:
  std::string _description;
  std::string _author;

  static std::string trimmed(const std::string& text);

public:
  SnapshotNotes();

  SnapshotNotes(const std::string& description, const std::string& author);

  const std::string& description() const;

  const std::string& author() const;

  bool isEmpty() const;

  std::string text() const;

};


#endif
