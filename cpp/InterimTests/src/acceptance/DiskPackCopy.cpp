#include "DiskPackCopy.hpp"

#include "disk/DiabloDrive.hpp"
#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"


void DiskPackCopy::copy(const DiskPack& from, DiskPack* to) {
  const DiskRecord records[] = {DiskRecord::HEADER, DiskRecord::LABEL, DiskRecord::DATA};
  for (int cylinder = 0; cylinder < from.geometry().cylinders(); cylinder++) {
    for (int head = 0; head < DiskAddress::HEADS; head++) {
      for (int sector = 0; sector < DiskAddress::TRACK_SECTORS; sector++) {
        for (const DiskRecord record : records) {
          for (int word = 0; word < DiabloDrive::wordsOf(record); word++) {
            to->write(cylinder, head, sector, record, word, from.read(cylinder, head, sector, record, word));
          }
        }
      }
    }
  }
}
