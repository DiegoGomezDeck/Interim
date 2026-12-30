package com.consultar.interim.host.session;

import com.consultar.interim.shared.HostAddress;
import com.consultar.interim.shared.Run;
import com.consultar.interim.system.AltoHardware;
import com.consultar.interim.words.Octal;

public class HostAddressProposal {

   public static String of(final Run run, RandomSource random) {
      if (run.hostAddress() != AltoHardware.DEFAULT_HOST_ADDRESS) {
         return Octal.text(run.hostAddress());
      }
      return Octal.text(HostAddress.FIRST + random.below(HostAddress.LAST - HostAddress.FIRST + 1));
   }

   public void dispose() {
   }

}
