package com.consultar.interim.host.hardwaresound;

public class BandPass {

   private final double _width;
   private final double _input;
   private final double _output1Part;
   private final double _output2Part;
   private double       _input1;
   private double       _input2;
   private double       _output1;
   private double       _output2;

   private static double omega(double low, double high, int framesPerSecond) {
      return SoundMath.TURN * Math.sqrt(low * high) / framesPerSecond;
   }

   private static double widthOf(double low, double high, int framesPerSecond) {
      return Math.sin(BandPass.omega(low, high, framesPerSecond)) * (high - low) / (2 * Math.sqrt(low * high));
   }

   public BandPass(double low, double high, int framesPerSecond) {
      _width       = BandPass.widthOf(low, high, framesPerSecond);
      _input       = _width / (1 + _width);
      _output1Part = 2 * Math.cos(BandPass.omega(low, high, framesPerSecond)) / (1 + _width);
      _output2Part = (1 - _width) / (1 + _width);
      _input1      = 0;
      _input2      = 0;
      _output1     = 0;
      _output2     = 0;
   }

   public final double next(double input) {
      final double output = _input * (input - _input2) + _output1Part * _output1 - _output2Part * _output2;
      _input2  = _input1;
      _input1  = input;
      _output2 = _output1;
      _output1 = output;
      return output;
   }

   public void dispose() {
   }

}
