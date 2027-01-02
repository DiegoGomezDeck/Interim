package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import java.util.function.*;
import javax.swing.*;
import com.consultar.interim.shared.*;

public final class RoomSidePanel_JavaDesktop extends JPanel implements Scrollable {

   private static final long   serialVersionUID = 1L;
   private static final String CLOSE            = "×";
   private static final String CLOSE_TIP        = "Close";
   private static final String DESCRIPTION      = "Description";
   private static final String HELP             = "Help";
   private static final String USING_INTERIM    = "Using Interim";
   private static final Color  GROUND           = new Color(0x1B1E23);
   private static final float  NAME_SIZE        = 17;
   private static final int    INSET            = 8;
   private static final int    CLOSE_SIZE       = 44;
   private static final int    SCROLL_STEP      = 16;

   private final JButton                                   _closeButton = new JButton(CLOSE);
   private final JLabel                                    _nameLabel;
   private final transient List<AltoCardPanel_JavaDesktop> _cards       = new ArrayList<>();
   private final transient List<PanelPart_JavaDesktop>     _roomParts   = new ArrayList<>();
   private transient Consumer<Boolean>                     _opening     = isOpen -> {};
   private Integer                                         _cardShown   = null;
   private boolean                                         _isOpen      = false;

   public RoomSidePanel_JavaDesktop(final Room room, final RoomHelp_JavaDesktop help, final AltoCardControls_JavaDesktop controls, final HelpListener_JavaDesktop listener) {
      _nameLabel = new JLabel(room.name());
      for (int machine = 0; machine < room.size(); machine++) {
         final AltoCardPanel_JavaDesktop card = new AltoCardPanel_JavaDesktop(room, machine, help.guide(), controls, listener);
         card.setVisible(false);
         _cards.add(card);
      }
      _roomParts.add(new PanelPart_JavaDesktop(DESCRIPTION, paneOf(help.description(), listener), true));
      _roomParts.add(new PanelPart_JavaDesktop(HELP, paneOf(help.ofTheRoom(), listener), true));
      _roomParts.add(new PanelPart_JavaDesktop(USING_INTERIM, paneOf(help.usingInterim(), listener), false));
      _closeButton.setToolTipText(CLOSE_TIP);
      _closeButton.setPreferredSize(new Dimension(CLOSE_SIZE, CLOSE_SIZE));
      _closeButton.addActionListener(event -> open(false));
      layOut();
   }

   private static HelpPane_JavaDesktop paneOf(final String html, final HelpListener_JavaDesktop listener) {
      final HelpPane_JavaDesktop pane = new HelpPane_JavaDesktop(listener);
      pane.show(html);
      return pane;
   }

   private void layOut() {
      final JPanel header = new JPanel(new BorderLayout(INSET, 0));
      header.setOpaque(false);
      header.add(_closeButton, BorderLayout.WEST);
      header.add(_nameLabel, BorderLayout.CENTER);
      _nameLabel.setFont(_nameLabel.getFont().deriveFont(Font.BOLD, NAME_SIZE));
      _nameLabel.setForeground(Color.WHITE);
      final JPanel           column = new JPanel();
      final List<JComponent> pieces = new ArrayList<>();
      column.setOpaque(false);
      column.setLayout(new BoxLayout(column, BoxLayout.Y_AXIS));
      pieces.add(header);
      pieces.addAll(_cards);
      pieces.addAll(_roomParts);
      for (final JComponent piece : pieces) {
         piece.setAlignmentX(Component.LEFT_ALIGNMENT);
         column.add(piece);
      }
      setBackground(GROUND);
      setLayout(new BorderLayout());
      setBorder(BorderFactory.createEmptyBorder(INSET, INSET, INSET, INSET));
      add(column, BorderLayout.NORTH);
   }

   @Override
   public Dimension getPreferredScrollableViewportSize() {
      return getPreferredSize();
   }

   @Override
   public int getScrollableUnitIncrement(final Rectangle visible, final int orientation, final int direction) {
      return SCROLL_STEP;
   }

   @Override
   public int getScrollableBlockIncrement(final Rectangle visible, final int orientation, final int direction) {
      return visible.height;
   }

   @Override
   public boolean getScrollableTracksViewportWidth() {
      return true;
   }

   @Override
   public boolean getScrollableTracksViewportHeight() {
      return false;
   }

   public JButton closeButton() {
      return _closeButton;
   }

   public JLabel nameLabel() {
      return _nameLabel;
   }

   public AltoCardPanel_JavaDesktop card(final int machine) {
      return _cards.get(machine);
   }

   public Integer cardShown() {
      return _cardShown;
   }

   public void whenOpenedOrClosed(final Consumer<Boolean> opening) {
      _opening = opening;
   }

   public boolean isOpen() {
      return _isOpen;
   }

   private void open(final boolean isOpen) {
      if (_isOpen != isOpen) {
         _isOpen = isOpen;
         _opening.accept(isOpen);
      }
   }

   public void toggleThePanel(final Integer focused) {
      if (!_isOpen && (focused != null)) {
         showCardOf(focused);
      }
      open(!_isOpen);
   }

   public void toggleCard(final int machine) {
      if (_isOpen && Objects.equals(_cardShown, machine)) {
         open(false);
         return;
      }
      openOnTheCardOf(machine);
   }

   public void openOnTheCardOf(final int machine) {
      showCardOf(machine);
      open(true);
   }

   public void followTheFocus(final Integer focused) {
      if ((focused != null) && (_cardShown != null) && !focused.equals(_cardShown)) {
         showCardOf(focused);
      }
   }

   public void showCardOf(final int machine) {
      _cardShown = machine;
      for (int card = 0; card < _cards.size(); card++) {
         _cards.get(card).setVisible(card == machine);
      }
      _cards.get(machine).showTheTurn();
      revalidate();
      repaint();
   }

   public List<String> roomParts() {
      final List<String> names = new ArrayList<>();
      for (final PanelPart_JavaDesktop part : _roomParts) {
         names.add(part.header().getText());
      }
      return names;
   }

}
