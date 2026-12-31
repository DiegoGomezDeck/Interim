package com.consultar.interim.host.activity;

public class CableActivity {

   private boolean _isSending;
   private boolean _isReceiving;
   private boolean _hasCollided;

   public CableActivity() {
      _isSending   = false;
      _isReceiving = false;
      _hasCollided = false;
   }

   public final void wordSent() {
      _isSending = true;
   }

   public final void wordReceived() {
      _isReceiving = true;
   }

   public final void collided() {
      _hasCollided = true;
   }

   public final void startFrame() {
      _isSending   = false;
      _isReceiving = false;
      _hasCollided = false;
   }

   public final boolean isSending() {
      return _isSending;
   }

   public final boolean isReceiving() {
      return _isReceiving;
   }

   public final boolean hasCollided() {
      return _hasCollided;
   }

   public void dispose() {
   }

}
