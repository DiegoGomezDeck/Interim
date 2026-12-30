package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.panels.*;

public final class PrintTray_JavaDesktop extends JPanel implements LayoutManager {

   private static final long   serialVersionUID = 1L;
   private static final String OPEN_PDF         = "Open PDF";
   private static final String NO_SHEETS        = "No sheets yet";
   private static final String ONE_SHEET        = "1 sheet";
   private static final String MANY_SHEETS      = "%d sheets";
   private static final int    FIRST            = 0;

   private final boolean                        _isLastOnTop;
   private final transient Runnable             _openThePDF;
   private final JPanel                         _pages      = new JPanel(null);
   private final JButton                        _openButton = new JButton(OPEN_PDF);
   private final transient List<AbstractButton> _thumbnails = new ArrayList<>();

   public PrintTray_JavaDesktop(final boolean isLastOnTop, final Runnable openThePDF) {
      _isLastOnTop = isLastOnTop;
      _openThePDF  = openThePDF;
      setLayout(this);
      setOpaque(false);
      _pages.setOpaque(false);
      _openButton.setEnabled(false);
      _openButton.addActionListener(event -> openThePDF.run());
      add(_pages);
      add(_openButton);
   }

   public JButton openButton() {
      return _openButton;
   }

   public List<AbstractButton> thumbnails() {
      return Collections.unmodifiableList(_thumbnails);
   }

   public String countText() {
      final int sheets = _thumbnails.size();
      return sheets == 0 ? NO_SHEETS : sheets == 1 ? ONE_SHEET : MANY_SHEETS.formatted(sheets);
   }

   public void showSheets(final List<PrintedPage> sheets) {
      for (int sheet = _thumbnails.size(); sheet < sheets.size(); sheet++) {
         addThumbnailOf(sheets.get(sheet));
      }
      _openButton.setEnabled(!_thumbnails.isEmpty());
      revalidate();
      repaint();
   }

   private void addThumbnailOf(final PrintedPage sheet) {
      final JButton thumbnail = new JButton(new ImageIcon(SheetThumbnail_JavaDesktop.of(sheet, (int) new PrintTrayLayout(0).sheetsFrame().height())));
      thumbnail.setBorder(BorderFactory.createEmptyBorder());
      thumbnail.addActionListener(event -> _openThePDF.run());
      _thumbnails.add(_isLastOnTop ? FIRST : _thumbnails.size(), thumbnail);
      _pages.add(thumbnail);
   }

   @Override
   public void addLayoutComponent(final String name, final Component component) {
   }

   @Override
   public void removeLayoutComponent(final Component component) {
   }

   @Override
   public Dimension preferredLayoutSize(final Container parent) {
      return new Dimension(parent.getWidth(), (int) PrintTrayLayout.height());
   }

   @Override
   public Dimension minimumLayoutSize(final Container parent) {
      return preferredLayoutSize(parent);
   }

   @Override
   public void layoutContainer(final Container parent) {
      final PrintTrayLayout layout = new PrintTrayLayout(parent.getWidth());
      _pages.setBounds(RoomPanel_JavaDesktop.rectangleOf(layout.sheetsFrame()));
      _openButton.setBounds(RoomPanel_JavaDesktop.rectangleOf(layout.shareFrame(_openButton.getPreferredSize().width)));
      for (int sheet = 0; sheet < _thumbnails.size(); sheet++) {
         final Icon icon = _thumbnails.get(sheet).getIcon();
         _thumbnails.get(sheet).setBounds(RoomPanel_JavaDesktop.rectangleOf(layout.sheetFrame(sheet, (double) icon.getIconWidth() / icon.getIconHeight())));
      }
   }

}
