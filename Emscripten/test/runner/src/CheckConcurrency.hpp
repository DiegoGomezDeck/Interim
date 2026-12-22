#ifndef CheckConcurrency_hpp
#define CheckConcurrency_hpp


class CheckConcurrency {
public:
  static const int DEFAULT_CHECKS = 4;

  static int fromTheEnvironment();

  static int of(const char* setting);

};


#endif
