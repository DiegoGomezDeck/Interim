#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "ethernet/EthernetController.hpp"


static const int HOST_ADDRESS = 042;

TEST_CASE("EthernetController drives its host address, wired on the backplane, onto BUS[8-15] for RSNF, leaving BUS[0-7] ones (manual 3.4)") {
  const unsigned short bus = 0177442;
  PriorityEncoder      wakeups;
  EthernetController   controller(&wakeups, HOST_ADDRESS);
  CHECK(controller.rsnf() == bus);
}

TEST_CASE("EthernetController STARTF loads the I/O command flip flops ICMD and OCMD from BUS[14-15] and wakes the Ethernet task (manual 3.4, Ethernet microcode)") {
  const unsigned short bus = 0000003;
  PriorityEncoder      wakeups;
  EthernetController   controller(&wakeups, HOST_ADDRESS);
  CHECK(controller.iocmd() == 0);
  controller.startf(bus);
  CHECK(controller.iocmd() == 3);
  CHECK(wakeups.highestPriorityTask() == Task::ETHER);
}
