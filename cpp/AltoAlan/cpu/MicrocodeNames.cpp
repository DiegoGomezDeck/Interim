#include "MicrocodeNames.hpp"

#include "words/Octal.hpp"


std::string MicrocodeNames::task(Task task) {
  switch (task) {
    case Task::EMULATOR:
      return "emulator";
    case Task::KSEC:
      return "KSEC";
    case Task::ETHER:
      return "ETHER";
    case Task::MRT:
      return "MRT";
    case Task::DWT:
      return "DWT";
    case Task::CURT:
      return "CURT";
    case Task::DHT:
      return "DHT";
    case Task::DVT:
      return "DVT";
    case Task::PART:
      return "PART";
    case Task::KWD:
      return "KWD";
    default:
      return "unused";
  }
}

std::string MicrocodeNames::f1(Task task, SpecialFunction1 f1) {
  if (f1 == SpecialFunction1::BLOCK) {
    return "BLOCK";
  }
  if (task == Task::EMULATOR) {
    return emulatorF1(f1);
  }
  if (isDisk(task)) {
    return diskF1(f1);
  }
  if (task == Task::ETHER) {
    return etherF1(f1);
  }
  return Octal::text((int) f1);
}

bool MicrocodeNames::isDisk(Task task) {
  return task == Task::KSEC || task == Task::KWD;
}

std::string MicrocodeNames::emulatorF1(SpecialFunction1 f1) {
  switch (f1) {
    case SpecialFunction1::TASK_SPECIFIC_10:
      return "SWMODE";
    case SpecialFunction1::TASK_SPECIFIC_11:
      return "WRTRAM";
    case SpecialFunction1::TASK_SPECIFIC_12:
      return "RDRAM";
    case SpecialFunction1::TASK_SPECIFIC_13:
      return "RMR<-";
    case SpecialFunction1::TASK_SPECIFIC_15:
      return "ESRB<-";
    case SpecialFunction1::TASK_SPECIFIC_16:
      return "RSNF";
    case SpecialFunction1::TASK_SPECIFIC_17:
      return "STARTF";
    default:
      return Octal::text((int) f1);
  }
}

std::string MicrocodeNames::diskF1(SpecialFunction1 f1) {
  switch (f1) {
    case SpecialFunction1::TASK_SPECIFIC_11:
      return "STROBE";
    case SpecialFunction1::TASK_SPECIFIC_12:
      return "KSTAT<-";
    case SpecialFunction1::TASK_SPECIFIC_13:
      return "INCRECNO";
    case SpecialFunction1::TASK_SPECIFIC_14:
      return "CLRSTAT";
    case SpecialFunction1::TASK_SPECIFIC_15:
      return "KCOMM<-";
    case SpecialFunction1::TASK_SPECIFIC_16:
      return "KADR<-";
    case SpecialFunction1::TASK_SPECIFIC_17:
      return "KDATA<-";
    default:
      return Octal::text((int) f1);
  }
}

std::string MicrocodeNames::etherF1(SpecialFunction1 f1) {
  switch (f1) {
    case SpecialFunction1::TASK_SPECIFIC_13:
      return "EILFCT";
    case SpecialFunction1::TASK_SPECIFIC_14:
      return "EPFCT";
    case SpecialFunction1::TASK_SPECIFIC_15:
      return "EWFCT";
    default:
      return Octal::text((int) f1);
  }
}
