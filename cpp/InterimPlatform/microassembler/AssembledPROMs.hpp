#ifndef AssembledPROMs_hpp
#define AssembledPROMs_hpp

#include "cpu/PROMImages.hpp"
#include "microassembler/AssembledMicrocode.hpp"

#include <map>
#include <string>
#include <vector>


class AssembledPROMs : public PROMImages {
private:
  std::map<std::string, std::vector<unsigned char>> _images;

  void burnMicroInstructions(const AssembledMicrocode& microcode);

  void burnConstants(const AssembledMicrocode& microcode);

  void burnEmptyDispatch();

  static int constantPROMAddress(int address);

public:
  explicit AssembledPROMs(const AssembledMicrocode& microcode);

  std::vector<std::string> names() const;

  int size(const std::string& prom) const override;

  unsigned int read(const std::string& prom, int address) const override;

};


#endif
