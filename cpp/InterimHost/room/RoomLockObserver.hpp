#ifndef RoomLockObserver_hpp
#define RoomLockObserver_hpp


class RoomLockObserver {
public:
  virtual ~RoomLockObserver() {
  }

  virtual void hostWaited(double millis) = 0;

};


#endif
