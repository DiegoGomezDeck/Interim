#ifndef ControlRAM_hpp
#define ControlRAM_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/Word16Field.hpp"


class ControlRAM : public MicroInstructionMemory {
private:
  static const int         BANK_WORDS    = 1024;
  static const int         BANKS         = 3;
  static const int         WORDS         = BANKS * BANK_WORDS;
  static const int         HALFWORDS     = 2;
  static const int         HALFWORD_BITS = 16;
  static const int         BANKSEL_3     = 3;
  static const int         RAM2          = 2;
  static const Word16Field RAM_OR_ROM;
  static const Word16Field HALFSEL;
  static const Word16Field WORD_ADDRESS;

  const ControlMemoryConfiguration* const _configuration;
  unsigned int                            _words[WORDS];
  const MicroInstruction*                 _instructions[WORDS];
  bool                                    _selectsROM;
  int                                     _bank;
  int                                     _address;
  bool                                    _readsHighHalf;

  int selectedAddress() const;

  void store(int address, unsigned int word);

public:
  explicit ControlRAM(const ControlMemoryConfiguration* configuration);

  ~ControlRAM();

  void loadAddress(unsigned short aluOutput);

  unsigned short readHalfword(const MicroInstructionMemory* rom0, int mpc) const;

  void write(unsigned short high, unsigned short low);

  const MicroInstruction& read(int address) const;

  const MicroInstruction& read(MicroInstructionBank bank, int address) const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
