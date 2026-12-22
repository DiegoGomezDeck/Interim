#ifndef GatewayOperator_hpp
#define GatewayOperator_hpp

#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"


class GatewayOperator {
private:
  static const long long BOOT_CYCLES         = 60000000;
  static const long long LONG_DIALOG_CYCLES  = 30000000;
  static const long long USER_NAME_CYCLES    = 70000000;
  static const long long DISK_NAME_CYCLES    = 50000000;
  static const long long PASSWORD_CYCLES     = 50000000;
  static const long long BOOT_AGAIN_CYCLES   = 120000000;
  static const long long IN_OPERATION_CYCLES = 680000000;

  CabledRoomRun* const _roomRun;
  CabledStation* const _gateway;

public:
  GatewayOperator(CabledRoomRun* roomRun, CabledStation* gateway);

  GatewayOperator(const GatewayOperator&) = delete;

  GatewayOperator& operator=(const GatewayOperator&) = delete;

  void installTheOS();

  void runTheGateway();

};


#endif
