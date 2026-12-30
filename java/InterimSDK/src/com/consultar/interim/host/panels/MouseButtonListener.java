package com.consultar.interim.host.panels;

import com.consultar.interim.input.MouseButton;

public interface MouseButtonListener {

   void dispose();

   void mouseButtonDown(MouseButton button);

   void mouseButtonUp(MouseButton button);

}
