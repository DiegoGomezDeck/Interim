#ifndef TridentPackFiles_hpp
#define TridentPackFiles_hpp

#include "files/TridentPackFile.hpp"

#include <string>
#include <vector>


class TridentPackFiles {
private:
  std::vector<TridentPackFile*> _packs;

  static TridentPackFile* createPackOf(const std::string& source);

public:
  TridentPackFiles();

  explicit TridentPackFiles(const std::vector<std::string>& sources);

  ~TridentPackFiles();

  TridentPackFiles(const TridentPackFiles&) = delete;

  TridentPackFiles& operator=(const TridentPackFiles&) = delete;

  void add(TridentPackFile* pack);

  int drives() const;

  TridentPackFile* pack(int drive) const;

};


#endif
