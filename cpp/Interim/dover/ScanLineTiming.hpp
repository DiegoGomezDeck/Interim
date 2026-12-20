#ifndef ScanLineTiming_hpp
#define ScanLineTiming_hpp


class ScanLineTiming {
public:
  virtual ~ScanLineTiming() {
  }

  virtual long long scanLineNanoseconds() const = 0;

};


#endif
