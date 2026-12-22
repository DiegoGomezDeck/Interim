#include "GatewayOperator.hpp"


GatewayOperator::GatewayOperator(CabledRoomRun* roomRun, CabledStation* gateway) :
  _roomRun(roomRun),
  _gateway(gateway)
{
}

void GatewayOperator::installTheOS() {
  _roomRun->runFor(BOOT_CYCLES);
  _gateway->type("Install\r");
  _roomRun->runFor(LONG_DIALOG_CYCLES);
  _gateway->type("n");
  _roomRun->runFor(USER_NAME_CYCLES);
  _gateway->type("museum\r");
  _roomRun->runFor(DISK_NAME_CYCLES);
  _gateway->type("Gateway\r");
  _roomRun->runFor(PASSWORD_CYCLES);
  _gateway->type("n");
  _roomRun->runFor(BOOT_AGAIN_CYCLES);
}

void GatewayOperator::runTheGateway() {
  _gateway->type("RunMesa Gateway\r");
  _roomRun->runFor(IN_OPERATION_CYCLES);
}
