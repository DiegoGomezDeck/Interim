package com.consultar.interim.shared;

public class Background {

   private final String _color;
   private final String _image;
   private final String _fit;
   private final String _credit;

   private String colorWhenNoneIsSaid() {
      return hasImage() ? BackgroundColor.BLACK : BackgroundColor.GRAY;
   }

   public static final String FILL     = "fill";
   public static final String FIT      = "fit";
   public static final String TILE     = "tile";
   public static final String NO_COLOR = "";

   public static Background none() {
      return new Background(Background.NO_COLOR);
   }

   public Background(final String color) {
      _color  = color;
      _image  = "";
      _fit    = Background.FILL;
      _credit = "";
   }

   public Background(final String color, final String image, final String fit, final String credit) {
      _color  = color;
      _image  = image;
      _fit    = fit;
      _credit = credit;
   }

   public Background(final Background other) {
      _color  = other._color;
      _image  = other._image;
      _fit    = other._fit;
      _credit = other._credit;
   }

   public final String color() {
      return hasColor() ? _color : colorWhenNoneIsSaid();
   }

   public final boolean hasColor() {
      return !_color.isEmpty();
   }

   public final String image() {
      return _image;
   }

   public final boolean hasImage() {
      return !_image.isEmpty();
   }

   public final String fit() {
      return _fit;
   }

   public final String credit() {
      return _credit;
   }

   public void dispose() {
   }

}
