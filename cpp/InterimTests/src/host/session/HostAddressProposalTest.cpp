#include "doctest.h"

#include "Background.hpp"
#include "Run.hpp"
#include "fakes/RandomSourceFake.hpp"
#include "session/HostAddressProposal.hpp"

#include <string>


static Run cabledOn(int hostAddress) {
  return Run("cable-diag.json", "Ethernet cable (diag)", "", "", "", "Alto II XM", "1K", hostAddress, "udp", "contralto2/Disks/diag.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
}

TEST_CASE("HostAddressProposal proposes for a run on the default host address, 42B, one drawn from every address the backplane can wire, 1 to 375B") {
  RandomSourceFake first(0);
  RandomSourceFake last(0374);
  RandomSourceFake between(0100);
  CHECK(HostAddressProposal::of(cabledOn(042), &first) == "1");
  CHECK(HostAddressProposal::of(cabledOn(042), &last) == "375");
  CHECK(HostAddressProposal::of(cabledOn(042), &between) == "101");
  CHECK(between.bound() == 0375);
}

TEST_CASE("HostAddressProposal proposes the host address a run names, and draws nothing") {
  RandomSourceFake random(0100);
  CHECK(HostAddressProposal::of(cabledOn(0123), &random) == "123");
  CHECK(random.bound() == 0);
}
