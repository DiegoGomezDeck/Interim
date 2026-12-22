#ifndef NoFreeDescriptors_hpp
#define NoFreeDescriptors_hpp

#include <sys/resource.h>


class NoFreeDescriptors {
private:
  rlimit _before;

public:
  NoFreeDescriptors() :
  _before()
  {
    getrlimit(RLIMIT_NOFILE, &_before);
    rlimit none   = _before;
    none.rlim_cur = 0;
    setrlimit(RLIMIT_NOFILE, &none);
  }

  ~NoFreeDescriptors() {
    setrlimit(RLIMIT_NOFILE, &_before);
  }

  NoFreeDescriptors(const NoFreeDescriptors&) = delete;

  NoFreeDescriptors& operator=(const NoFreeDescriptors&) = delete;

};


#endif
