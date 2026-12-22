#ifndef CheckConcurrency_hpp
#define CheckConcurrency_hpp


class CheckConcurrency {
public:
  static const int CHECKS_PER_CORE         = 2;
  static const int CHECKS_WITHOUT_ANY_CORE = 4;

  static int fromTheEnvironment();

  static int of(const char* setting, unsigned cores);

};


#endif
