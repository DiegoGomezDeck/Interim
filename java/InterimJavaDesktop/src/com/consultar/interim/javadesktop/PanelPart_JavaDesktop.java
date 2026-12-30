package com.consultar.interim.javadesktop;

import java.awt.*;
import javax.swing.*;

public final class PanelPart_JavaDesktop extends JPanel {

   private static final long   serialVersionUID = 1L;
   private static final String OPEN             = "▾ ";
   private static final String FOLDED           = "▸ ";
   private static final String BESIDE           = " · ";
   private static final String NO_DETAIL        = "";
   private static final Color  MUTED            = new Color(0xD0D4DA);

   private final JButton    _header = new JButton();
   private final JComponent _body;
   private String           _name;
   private String           _detail = NO_DETAIL;

   public PanelPart_JavaDesktop(final String name, final JComponent body, final boolean isOpen) {
      super(new BorderLayout());
      _name = name;
      _body = body;
      _header.setHorizontalAlignment(SwingConstants.LEADING);
      _header.setBorderPainted(false);
      _header.setContentAreaFilled(false);
      _header.setFocusPainted(false);
      _header.setForeground(MUTED);
      _header.addActionListener(event -> open(!isOpen()));
      setOpaque(false);
      add(_header, BorderLayout.NORTH);
      add(body, BorderLayout.CENTER);
      open(isOpen);
   }

   public JButton header() {
      return _header;
   }

   public boolean isOpen() {
      return _body.isVisible();
   }

   public void open(final boolean isOpen) {
      _body.setVisible(isOpen);
      showTheName();
      revalidate();
   }

   public void rename(final String name) {
      _name = name;
      showTheName();
   }

   public void showDetail(final String detail) {
      _detail = detail;
      showTheName();
   }

   private void showTheName() {
      _header.setText((isOpen() ? OPEN : FOLDED) + _name + (_detail.isEmpty() ? NO_DETAIL : BESIDE + _detail));
   }

}
