#ifndef PROMImageFiles_hpp
#define PROMImageFiles_hpp

#include "cpu/PROMImages.hpp"

#include <map>
#include <string>
#include <vector>


class PROMImageFiles : public PROMImages {
private:
  const std::string                                         _folder;
  mutable std::map<std::string, std::vector<unsigned char>> _images;

  const std::vector<unsigned char>& image(const std::string& prom) const;

public:
  explicit PROMImageFiles(const std::string& folder);

  int size(const std::string& prom) const override;

  unsigned int read(const std::string& prom, int address) const override;

};


#endif
