package com.consultar.interim.host.session;

import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.PackGeometry;

public interface PackOpener {

   void dispose();

   DiskPack diabloPack(final String path);

   DiskPack tridentPack(final String path, final PackGeometry geometry);

   DiskPack blankTridentPack(final PackGeometry geometry);

}
