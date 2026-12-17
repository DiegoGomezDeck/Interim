#ifndef TestReport_hpp
#define TestReport_hpp

#include <cstdio>
#include <string>


class TestReport {
private:
  static int _passed;
  static int _total;

public:
  static void check(const std::string& name, bool ok, const std::string& got) {
    _total++;
    if (ok) {
      _passed++;
    }
    printf("%s %s (got %s)\n", ok ? "PASS" : "FAIL", name.c_str(), got.c_str());
  }

  static void done() {
    printf("DONE %d/%d\n", _passed, _total);
    fflush(stdout);
  }

};

int TestReport::_passed = 0;
int TestReport::_total  = 0;


#endif
