#ifndef SystemClockStop_hpp
#define SystemClockStop_hpp


enum class SystemClockStop {
  NONE                 = 0,
  PENDING              = 1,
  SPENT_IN_MEMORY_WAIT = 2
};


#endif
