#ifndef TridentDrive_hpp
#define TridentDrive_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentSeekEnd.hpp"


class TridentDrive {
public:
  static const int HEADER_WORDS = 2;
  static const int LABEL_WORDS  = 10;
  static const int DATA_WORDS   = 1024;

private:
  static const long long TRACK_SEEK_NANOSECONDS       = 6000000;
  static const long long FULL_STROKE_SEEK_NANOSECONDS = 55000000;
  static const int       FULL_STROKE_TRACKS           = 814;

  Scheduler*     _scheduler;
  TridentSeekEnd _seekEnd;
  DiskPack*      _pack;
  int            _cylinder;
  int            _destinationCylinder;
  bool           _seeking;
  int            _head;
  bool           _deviceCheck;
  bool           _headOverflow;

  void seek(int cylinder);

public:
  explicit TridentDrive(Scheduler* scheduler);

  static long long seekNanoseconds(int tracks);

  static int wordsOf(DiskRecord record);

  void loadPack(DiskPack* pack);

  bool isLoaded() const;

  bool isNotOnline() const;

  bool isNotReady() const;

  bool hasDeviceCheck() const;

  bool hasHeadOverflow() const;

  int cylinder() const;

  int head() const;

  void setCylinder(int cylinder);

  void endSeek();

  void setHead(int head);

  void advanceHead();

  void rezero();

  void resetDeviceCheck();

  void selectHead();

  void resetHeadRegister();

  void resetErrors();

  bool startTransfer();

  unsigned short read(int sector, DiskRecord record, int word) const;

  void write(int sector, DiskRecord record, int word, unsigned short value);

  void addEventsTo(ScheduledEvents* events, int drive);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
