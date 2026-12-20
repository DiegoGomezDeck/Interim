#ifndef AltoIMemoryInterface_hpp
#define AltoIMemoryInterface_hpp

#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class AltoIMemoryInterface : public MemoryInterface {
private:
  static const unsigned short ODD_WORD           = 1;
  static const unsigned short UNSTROBED          = 0;
  static const unsigned short UNSTROBED_ODD_WORD = 0177777;
  static const int            FIRST_IO_ADDRESS   = 0177000;
  static const int            MAR_CYCLE          = 1;
  static const int            FIRST_WORD_FETCHED = 4;
  static const int            ODD_WORD_FETCHED   = 5;
  static const int            FIRST_WORD_MD      = 5;
  static const int            ODD_WORD_MD        = 6;
  static const int            NEXT_REFERENCE     = 6;
  static const int            REFERENCE_ENDED    = 7;

  MainMemory* const _mainMemory;
  unsigned short    _mar;
  Task              _task;
  bool              _extended;
  bool              _referencing;
  int               _cycle;
  unsigned short    _firstWord;
  unsigned short    _oddWord;

  unsigned short oddAddress() const;

  bool isIOReference() const;

  bool isOddMAR() const;

  unsigned short unstrobedMD() const;

  bool isReadyForMD() const;

public:
  explicit AltoIMemoryInterface(MainMemory* mainMemory);

  unsigned short mar() const;

  bool isReadyForMAR() const;

  bool isReadyForReadMD() const;

  bool isReadyForLoadMD() const;

  void loadMAR(unsigned short address, Task task, bool extended, bool refresh);

  void cycle();

  unsigned short readMD();

  void loadMD(unsigned short word);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
