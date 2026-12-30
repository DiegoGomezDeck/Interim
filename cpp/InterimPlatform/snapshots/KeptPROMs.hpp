#ifndef KeptPROMs_hpp
#define KeptPROMs_hpp

#include "cpu/PROMImages.hpp"
#include "snapshots/NamedBlocks.hpp"
#include "system/AltoSystem.hpp"

#include <string>
#include <vector>


class KeptPROMs : public PROMImages {
private:
  NamedBlocks _images;

  void keep(const std::string& prom, const PROMImages& images);

public:
  KeptPROMs(const AltoSystem& system, const PROMImages& images);

  KeptPROMs(const KeptPROMs& that);

  explicit KeptPROMs(const std::vector<unsigned char>& bytes);

  int size(const std::string& prom) const override;

  unsigned int read(const std::string& prom, int address) const override;

  std::vector<unsigned char> bytes() const;

};


#endif
