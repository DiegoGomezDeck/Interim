#ifndef NewDispatchPROMFile_hpp
#define NewDispatchPROMFile_hpp

#include "cpu/DispatchMemory.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/NewDispatchPROMChip.hpp"
#include "files/PROMImageFiles.hpp"


class NewDispatchPROMFile {
private:
  const PROMImageFiles      _proms;
  const NewDispatchPROMChip _chip;
  const DispatchPROM        _prom;

public:
  NewDispatchPROMFile();

  const DispatchMemory* prom() const;

};


#endif
