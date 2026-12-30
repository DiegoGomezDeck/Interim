package com.consultar.interim.javadesktop;

import java.awt.*;
import javax.swing.*;
import javax.swing.event.*;
import javax.swing.text.html.*;

public final class HelpPane_JavaDesktop extends JEditorPane {

   private static final long   serialVersionUID = 1L;
   private static final Color  GROUND           = new Color(0x1B1E23);
   private static final String LOOK             = "body { color: #e6e8eb; font-family: sans-serif; font-size: 13pt; margin: 0 } h3, h4 { color: #ffffff } code, kbd, samp { font-family: monospace; color: #ffffff } a { color: #8ab4ff }";

   public HelpPane_JavaDesktop(final HelpListener_JavaDesktop listener) {
      final HTMLEditorKit kit = new HTMLEditorKit();
      kit.getStyleSheet().addRule(LOOK);
      setEditorKit(kit);
      setEditable(false);
      setBackground(GROUND);
      addHyperlinkListener(event -> {
         if (event.getEventType() == HyperlinkEvent.EventType.ACTIVATED) {
            HelpLinks_JavaDesktop.follow(event.getDescription(), listener);
         }
      });
   }

   public void show(final String html) {
      setText(html);
      setCaretPosition(0);
   }

}
