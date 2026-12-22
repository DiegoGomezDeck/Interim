#ifndef SRegisterFunctions_hpp
#define SRegisterFunctions_hpp

#include "cpu/BusSource.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Registers.hpp"
#include "microcode/Task.hpp"
#include "microcode/Tasks.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class SRegisterFunctions {
private:
  static const int LREG = 0;

  const ControlMemoryConfiguration* const _configuration;
  int                                     _banks[Tasks::COUNT];

public:
  static const BusSource READ_SLOCATION = BusSource::TASK_SPECIFIC_3;
  static const BusSource LOAD_SLOCATION = BusSource::TASK_SPECIFIC_4;

  explicit SRegisterFunctions(const ControlMemoryConfiguration* configuration);

  unsigned short executeBS(Task task, const MicroInstruction& instruction, Registers* loadableRegisters) const;

  void selectBank(Task task, unsigned short bus);

  void reset();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
