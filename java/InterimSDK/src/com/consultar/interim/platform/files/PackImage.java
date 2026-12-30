package com.consultar.interim.platform.files;

import com.consultar.interim.disk.DiskPack;
import java.util.List;

public interface PackImage extends DiskPack {

   List<Byte> imageOf(int sector);

   void replace(int sector, final List<Byte> image);

   void dispose();

}
