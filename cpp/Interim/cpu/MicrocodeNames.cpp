#include "MicrocodeNames.hpp"

#include "words/Octal.hpp"


std::string MicrocodeNames::task(Task task) {
  switch (task) {
    case Task::EMULATOR:
      return "emulator";
    case Task::ORBIT:
      return "ORBIT";
    case Task::TRIDENT_OUTPUT:
      return "TRIDENT OUT";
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
    case Task::TRIDENT_INPUT:
      return "TRIDENT IN";
    default:
      return "unused";
  }
}

std::string MicrocodeNames::location(Task task, int mpc) {
  return "task " + Octal::text((int) task) + " (" + MicrocodeNames::task(task) + ") mpc " + Octal::text(mpc);
}

std::string MicrocodeNames::bs(Task task, BusSource bs) {
  if (task == Task::EMULATOR) {
    return emulatorBS(bs);
  }
  if (isDisk(task)) {
    return diskBS(bs);
  }
  if (task == Task::ETHER) {
    return etherBS(bs);
  }
  return Octal::text((int) bs);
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

std::string MicrocodeNames::f2(Task task, SpecialFunction2 f2) {
  if (task == Task::EMULATOR) {
    return emulatorF2(f2);
  }
  if (isDisk(task)) {
    return diskF2(f2);
  }
  if (task == Task::ETHER) {
    return etherF2(f2);
  }
  if (task == Task::DWT) {
    return dwtF2(f2);
  }
  if (task == Task::CURT) {
    return curtF2(f2);
  }
  if (task == Task::DHT) {
    return dhtF2(f2);
  }
  if (task == Task::DVT) {
    return dvtF2(f2);
  }
  if (isTrident(task)) {
    return tridentF2(f2);
  }
  return Octal::text((int) f2);
}

bool MicrocodeNames::isDisk(Task task) {
  return task == Task::KSEC || task == Task::KWD;
}

bool MicrocodeNames::isTrident(Task task) {
  return task == Task::TRIDENT_OUTPUT || task == Task::TRIDENT_INPUT;
}

std::string MicrocodeNames::emulatorBS(BusSource bs) {
  switch (bs) {
    case BusSource::TASK_SPECIFIC_3:
      return "<-SLOCATION";
    case BusSource::TASK_SPECIFIC_4:
      return "SLOCATION<-";
    default:
      return Octal::text((int) bs);
  }
}

std::string MicrocodeNames::diskBS(BusSource bs) {
  switch (bs) {
    case BusSource::TASK_SPECIFIC_3:
      return "<-KSTAT";
    case BusSource::TASK_SPECIFIC_4:
      return "<-KDATA";
    default:
      return Octal::text((int) bs);
  }
}

std::string MicrocodeNames::etherBS(BusSource bs) {
  switch (bs) {
    case BusSource::TASK_SPECIFIC_4:
      return "EIDFCT";
    default:
      return Octal::text((int) bs);
  }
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

std::string MicrocodeNames::emulatorF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "BUSODD";
    case SpecialFunction2::TASK_SPECIFIC_11:
      return "MAGIC";
    case SpecialFunction2::TASK_SPECIFIC_12:
      return "DNS<-";
    case SpecialFunction2::TASK_SPECIFIC_13:
      return "ACDEST";
    case SpecialFunction2::TASK_SPECIFIC_14:
      return "IR<-";
    case SpecialFunction2::TASK_SPECIFIC_15:
      return "IDISP";
    case SpecialFunction2::TASK_SPECIFIC_16:
      return "ACSOURCE";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::diskF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "INIT";
    case SpecialFunction2::TASK_SPECIFIC_11:
      return "RWC";
    case SpecialFunction2::TASK_SPECIFIC_12:
      return "RECNO";
    case SpecialFunction2::TASK_SPECIFIC_13:
      return "XFRDAT";
    case SpecialFunction2::TASK_SPECIFIC_14:
      return "SWRNRDY";
    case SpecialFunction2::TASK_SPECIFIC_15:
      return "NFER";
    case SpecialFunction2::TASK_SPECIFIC_16:
      return "STROBON";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::etherF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "EODFCT";
    case SpecialFunction2::TASK_SPECIFIC_11:
      return "EOSFCT";
    case SpecialFunction2::TASK_SPECIFIC_12:
      return "ERBFCT";
    case SpecialFunction2::TASK_SPECIFIC_13:
      return "EEFCT";
    case SpecialFunction2::TASK_SPECIFIC_14:
      return "EBFCT";
    case SpecialFunction2::TASK_SPECIFIC_15:
      return "ECBFCT";
    case SpecialFunction2::TASK_SPECIFIC_16:
      return "EISFCT";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::dwtF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "DDR<-";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::curtF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "XPREG<-";
    case SpecialFunction2::TASK_SPECIFIC_11:
      return "CSR<-";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::dhtF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "EVENFIELD";
    case SpecialFunction2::TASK_SPECIFIC_11:
      return "SETMODE";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::dvtF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "EVENFIELD";
    default:
      return Octal::text((int) f2);
  }
}

std::string MicrocodeNames::tridentF2(SpecialFunction2 f2) {
  switch (f2) {
    case SpecialFunction2::TASK_SPECIFIC_10:
      return "STATUS";
    case SpecialFunction2::TASK_SPECIFIC_12:
      return "KTAG<-";
    case SpecialFunction2::TASK_SPECIFIC_13:
      return "KDTA<-";
    case SpecialFunction2::TASK_SPECIFIC_14:
      return "WAIT";
    case SpecialFunction2::TASK_SPECIFIC_15:
      return "WAIT";
    case SpecialFunction2::TASK_SPECIFIC_16:
      return "RESET";
    case SpecialFunction2::TASK_SPECIFIC_17:
      return "EMPTY";
    default:
      return Octal::text((int) f2);
  }
}
