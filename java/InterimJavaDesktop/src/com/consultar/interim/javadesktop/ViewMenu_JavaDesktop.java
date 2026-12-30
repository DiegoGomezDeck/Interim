package com.consultar.interim.javadesktop;

import javax.swing.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

public class ViewMenu_JavaDesktop {

   private static final String VIEW          = "View";
   private static final String OVERVIEW      = "Overview";
   private static final String SCREEN        = "Screen";
   private static final String WITH_KEYBOARD = "With keyboard";
   private static final String WHOLE         = "Whole Alto";
   private static final String TITLE_BARS    = "Title bars";
   private static final int    ONE_ALTO      = 1;

   private final JMenu     _menu     = new JMenu(VIEW);
   private final JMenuItem _overview = new JMenuItem(OVERVIEW);
   private final JMenuItem _alone    = new JMenuItem(AloneText.offeredWhen(false));

   public ViewMenu_JavaDesktop(final RoomLook_JavaDesktop look, final int machines) {
      if (machines > ONE_ALTO) {
         _overview.addActionListener(event -> look.showOverview());
         _menu.add(_overview);
      }
      _alone.addActionListener(event -> look.toggleAlone());
      _menu.add(_alone);
      _menu.addSeparator();
      final ButtonGroup portraits = new ButtonGroup();
      addPortrait(look, portraits, SCREEN, AltoPortrait.SCREEN).setSelected(true);
      addPortrait(look, portraits, WITH_KEYBOARD, AltoPortrait.WITH_KEYBOARD);
      addPortrait(look, portraits, WHOLE, AltoPortrait.WHOLE);
      _menu.addSeparator();
      final JCheckBoxMenuItem titleBars = new JCheckBoxMenuItem(TITLE_BARS, true);
      titleBars.addActionListener(event -> look.showTitleBars(titleBars.isSelected()));
      _menu.add(titleBars);
   }

   private JRadioButtonMenuItem addPortrait(final RoomLook_JavaDesktop look, final ButtonGroup portraits, final String name, final AltoPortrait portrait) {
      final JRadioButtonMenuItem item = new JRadioButtonMenuItem(name);
      item.addActionListener(event -> look.choosePortrait(portrait));
      portraits.add(item);
      _menu.add(item);
      return item;
   }

   public JMenu menu() {
      return _menu;
   }

   public void showFocused(final boolean isFocused) {
      _overview.setEnabled(isFocused);
      _alone.setEnabled(isFocused);
   }

   public void showAlone(final boolean isAlone) {
      _alone.setText(AloneText.offeredWhen(isAlone));
   }

}
