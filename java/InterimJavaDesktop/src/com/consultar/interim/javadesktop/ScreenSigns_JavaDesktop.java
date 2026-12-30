package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import com.consultar.interim.host.panels.*;

public class ScreenSigns_JavaDesktop implements LayoutManager {

   private static final String PAUSED   = "Paused";
   private static final String RESUME   = "Resume";
   private static final String POWER_ON = "Power on";
   private static final int    GAP      = 12;
   private static final int    PADDING  = 16;

   private final JPanel          _pausedSign     = new PausedSignPanel_JavaDesktop();
   private final List<JButton>   _powerOnButtons = new ArrayList<>();
   private final List<Boolean>   _isOn           = new ArrayList<>();
   private RoomPanel_JavaDesktop _panel          = null;

   public ScreenSigns_JavaDesktop(final RoomControls_JavaDesktop controls, final int machines) {
      final JLabel  paused = new JLabel(PAUSED, SwingConstants.CENTER);
      final JButton resume = new JButton(RESUME);
      paused.setForeground(Color.WHITE);
      paused.setAlignmentX(Component.CENTER_ALIGNMENT);
      resume.setAlignmentX(Component.CENTER_ALIGNMENT);
      resume.addActionListener(event -> controls.pauseOrResume());
      _pausedSign.setLayout(new BoxLayout(_pausedSign, BoxLayout.Y_AXIS));
      _pausedSign.setBorder(BorderFactory.createEmptyBorder(PADDING, PADDING, PADDING, PADDING));
      _pausedSign.add(paused);
      _pausedSign.add(Box.createVerticalStrut(GAP));
      _pausedSign.add(resume);
      _pausedSign.setVisible(false);
      for (int machine = 0; machine < machines; machine++) {
         _powerOnButtons.add(powerOnButtonOf(controls, machine));
         _isOn.add(true);
      }
   }

   private static JButton powerOnButtonOf(final RoomControls_JavaDesktop controls, final int machine) {
      final JButton button = new JButton(POWER_ON);
      button.addActionListener(event -> controls.askForPower(true, machine));
      button.setVisible(false);
      return button;
   }

   private static PageSize sizeOf(final Dimension size) {
      return new PageSize(size.width, size.height);
   }

   public void placeOn(final RoomPanel_JavaDesktop panel) {
      _panel = panel;
      panel.setLayout(this);
      panel.add(_pausedSign);
      for (final JButton button : _powerOnButtons) {
         panel.add(button);
      }
   }

   public JPanel pausedSign() {
      return _pausedSign;
   }

   public JButton powerOnButton(final int machine) {
      return _powerOnButtons.get(machine);
   }

   public void showPaused(final boolean isPaused) {
      _pausedSign.setVisible(isPaused);
   }

   public void showPower(final int machine, final boolean on) {
      _isOn.set(machine, on);
      _panel.revalidate();
   }

   private PageRect uncovered() {
      final Integer focused = _panel.stage().focused();
      return focused != null ? _panel.screenFrameOf(focused) : new PageRect(0, 0, _panel.getWidth(), _panel.getHeight());
   }

   @Override
   public void addLayoutComponent(final String name, final Component component) {
   }

   @Override
   public void removeLayoutComponent(final Component component) {
   }

   @Override
   public Dimension preferredLayoutSize(final Container parent) {
      return parent.getPreferredSize();
   }

   @Override
   public Dimension minimumLayoutSize(final Container parent) {
      return parent.getPreferredSize();
   }

   @Override
   public void layoutContainer(final Container parent) {
      for (int machine = 0; machine < _powerOnButtons.size(); machine++) {
         placePowerOnButton(machine);
      }
      _pausedSign.setBounds(RoomPanel_JavaDesktop.rectangleOf(pausedSignFrame()));
   }

   private PageRect pausedSignFrame() {
      final PageSize sign      = sizeOf(_pausedSign.getPreferredSize());
      PageRect       uncovered = uncovered();
      for (final JButton button : _powerOnButtons) {
         final PageRect powerOn = frameOf(button);
         if (button.isVisible() && new PausedSignLayout(uncovered, sign).frame().meets(powerOn)) {
            uncovered = under(powerOn, uncovered);
         }
      }
      return new PausedSignLayout(uncovered, sign).frame();
   }

   private static PageRect frameOf(final Component component) {
      final Rectangle bounds = component.getBounds();
      return new PageRect(bounds.x, bounds.y, bounds.width, bounds.height);
   }

   private static PageRect under(final PageRect powerOn, final PageRect uncovered) {
      return new PageRect(uncovered.minX(), powerOn.maxY(), uncovered.width(), uncovered.maxY() - powerOn.maxY());
   }

   private void placePowerOnButton(final int machine) {
      final JButton button = _powerOnButtons.get(machine);
      final boolean shown  = !_isOn.get(machine) && _panel.shows(machine);
      button.setVisible(shown);
      if (shown) {
         button.setBounds(RoomPanel_JavaDesktop.rectangleOf(PowerOnButtonLayout.frameIn(_panel.screenFrameOf(machine))));
      }
   }

}
