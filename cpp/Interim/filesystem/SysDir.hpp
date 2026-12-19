#ifndef SysDir_hpp
#define SysDir_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/AltoFile.hpp"
#include "filesystem/FileWords.hpp"
#include "words/Word16Field.hpp"


class SysDir {
private:
  static const int LEADER_VDA      = 1;
  static const int FILE_TYPE       = 1;
  static const int LEADER_VDA_WORD = 5;

  static const Word16Field TYPE;
  static const Word16Field LENGTH;

  const DiskPack* _pack;
  FileWords       _words;
  bool            _hasNext;
  bool            _isAtEnd;
  int             _nextLeaderVDA;

  void findNextFile();

  void readEntry();

public:
  explicit SysDir(const DiskPack* pack);

  bool hasNext() const;

  AltoFile next();

};


#endif
