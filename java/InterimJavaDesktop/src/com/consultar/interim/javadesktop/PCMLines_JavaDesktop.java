package com.consultar.interim.javadesktop;

import javax.sound.sampled.*;

public interface PCMLines_JavaDesktop {

   PCMLine_JavaDesktop open(AudioFormat format) throws LineUnavailableException;

}
