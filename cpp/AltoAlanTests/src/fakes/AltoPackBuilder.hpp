#ifndef AltoPackBuilder_hpp
#define AltoPackBuilder_hpp

#include "disk/DiskRecord.hpp"
#include "fakes/DiskPackFake.hpp"

#include <string>
#include <vector>


class AltoPackBuilder {
private:
  static const int PAGE_BYTES    = 512;
  static const int HEADS         = 2;
  static const int TRACK_SECTORS = 12;
  static const int NEXT_RDA      = 0;
  static const int NBYTES        = 3;
  static const int CREATED_HIGH  = 0;
  static const int CREATED_LOW   = 1;
  static const int WRITTEN_HIGH  = 2;
  static const int WRITTEN_LOW   = 3;
  static const int NAME          = 6;
  static const int SYSDIR_VDA    = 1;
  static const int FILE_ENTRY    = 1 << 10;
  static const int ENTRY_WORDS   = 6;
  static const int LEADER_WORD   = 5;

  DiskPackFake& _pack;

  static int cylinderOf(int vda) {
    return vda / (HEADS * TRACK_SECTORS);
  }

  static int headOf(int vda) {
    return vda / TRACK_SECTORS % HEADS;
  }

  static int sectorOf(int vda) {
    return vda % TRACK_SECTORS;
  }

  void writeLabel(int vda, int word, unsigned short value) {
    _pack.write(cylinderOf(vda), headOf(vda), sectorOf(vda), DiskRecord::LABEL, word, value);
  }

public:
  explicit AltoPackBuilder(DiskPackFake& pack) :
  _pack(pack)
  {
  }

  static unsigned short rdaOf(int vda) {
    return (unsigned short) (sectorOf(vda) << 12 | cylinderOf(vda) << 3 | headOf(vda) << 2);
  }

  void writeData(int vda, int word, unsigned short value) {
    _pack.write(cylinderOf(vda), headOf(vda), sectorOf(vda), DiskRecord::DATA, word, value);
  }

  void link(int vda, int nextVDA) {
    writeLabel(vda, NEXT_RDA, rdaOf(nextVDA));
  }

  void writeByteCount(int vda, int nbytes) {
    writeLabel(vda, NBYTES, (unsigned short) nbytes);
  }

  void chainPages(const std::vector<int>& vdas, int lastPageBytes) {
    for (size_t index = 0; index < vdas.size(); index++) {
      const bool isLast = index + 1 == vdas.size();
      writeLabel(vdas[index], NEXT_RDA, isLast ? 0 : rdaOf(vdas[index + 1]));
      writeByteCount(vdas[index], isLast ? lastPageBytes : PAGE_BYTES);
    }
  }

  void writeSysDir(int dataVDA, const std::vector<int>& leaderVDAs) {
    chainPages({SYSDIR_VDA, dataVDA}, (int) leaderVDAs.size() * ENTRY_WORDS * 2);
    for (size_t index = 0; index < leaderVDAs.size(); index++) {
      const int entry = (int) index * ENTRY_WORDS;
      writeData(dataVDA, entry, FILE_ENTRY | ENTRY_WORDS);
      writeData(dataVDA, entry + LEADER_WORD, (unsigned short) leaderVDAs[index]);
    }
  }

  void writeCreated(int vda, unsigned short createdHigh, unsigned short createdLow) {
    writeData(vda, CREATED_HIGH, createdHigh);
    writeData(vda, CREATED_LOW, createdLow);
  }

  void writeLeader(int vda, const std::string& name, unsigned short writtenHigh, unsigned short writtenLow) {
    const std::string bcplBytes = std::string(1, (char) (name.size() + 1)) + name + ".";
    writeData(vda, WRITTEN_HIGH, writtenHigh);
    writeData(vda, WRITTEN_LOW, writtenLow);
    for (size_t index = 0; index < bcplBytes.size(); index += 2) {
      const int high = (unsigned char) bcplBytes[index];
      const int low  = index + 1 < bcplBytes.size() ? (unsigned char) bcplBytes[index + 1] : 0;
      writeData(vda, NAME + (int) index / 2, (unsigned short) (high << 8 | low));
    }
  }

};


#endif
