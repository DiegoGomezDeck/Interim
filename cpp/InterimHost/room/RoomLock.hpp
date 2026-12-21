#ifndef RoomLock_hpp
#define RoomLock_hpp


class RoomLock {
public:
  virtual ~RoomLock() {
  }

  virtual void lock() = 0;

  virtual void unlock() = 0;

};


#endif
