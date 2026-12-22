#ifndef TridentPackFiles_hpp
#define TridentPackFiles_hpp

#include "files/TridentPackFile.hpp"

#include <memory>
#include <string>
#include <vector>


class TridentPackFiles {
private:
  std::vector<std::unique_ptr<TridentPackFile>> _packs;

  static std::unique_ptr<TridentPackFile> packOf(const std::string& source);

public:
  explicit TridentPackFiles(const std::vector<std::string>& sources);

  explicit TridentPackFiles(std::vector<std::unique_ptr<TridentPackFile>> packs);

  static PackGeometry geometryOf(const std::string& source);

  int drives() const;

  TridentPackFile* pack(int drive) const;

};


#endif
