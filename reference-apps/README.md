# Reference apps

These four galleries display comparable controls and startup states using each
toolkit's native widgets. They share the labels, row order, and requested
640 × 540 client size, but do not override the theme's colours, fonts, or
control dimensions. Differences in natural widget sizes are part of what
you're comparing. The GTK 3 and GTK 4 galleries also include switches, initially
on, off, and disabled. GTK 2 and Qt Widgets have no native switch widget.

## Build and run

From this directory on Fedora:

```sh
sudo dnf install make gcc gcc-c++ pkgconf-pkg-config gtk2-devel gtk3-devel gtk4-devel qt6-qtbase-devel kvantum
make
```

To build only one gallery, use `make gtk2`, `make gtk3`, `make gtk4`, or
`make qt6`. Each target only needs its own toolkit's development package.

Install the GTK theme as described in the [main README](../README.md#gtk--xfwm4-theme).
Run each gallery in its own terminal, keeping the terminal output available
to catch theme-loading warnings:

```sh
GTK2_RC_FILES="$PWD/../theme/Redmond2K/gtk-2.0/gtkrc" ./build/gtk2
GTK_THEME=Redmond2K ./build/gtk3
GTK_THEME=Redmond2K ./build/gtk4
```

For Qt, copy the [Kvantum theme](../theme/Redmond2K/Kvantum/) into your user
configuration:

```sh
kvantum_dir="${XDG_CONFIG_HOME:-$HOME/.config}/Kvantum/Redmond2K"
mkdir -p "$kvantum_dir"
cp ../theme/Redmond2K/Kvantum/Redmond2K.{kvconfig,svg} "$kvantum_dir/"
```

Select **Redmond2K** in Kvantum Manager, then run:

```sh
QT_STYLE_OVERRIDE=kvantum ./build/qt6
```

Reopen the galleries after editing a theme. On a copied GTK install, update
the installed theme first; a symlink to the repo picks up edits on restart.
For Kvantum, repeat the copy above to refresh both the config and SVG.

### Match the Qt font on XFCE

Kvantum styles the widgets; it doesn't set the application font. For Qt 6,
install `qt6ct` if needed, then set **Fonts → General** to the same family and
size as XFCE's **Appearance → Fonts**. The Qt font picker uses whole points.
To match the [recommended Tahoma 8.25 pt](../README.md#gtk--xfwm4-theme),
save Tahoma in the picker, close `qt6ct`, then change the second comma-separated
value on the `[Fonts]` section's `general=` line in
`${XDG_CONFIG_HOME:-$HOME/.config}/qt6ct/qt6ct.conf` to `8.25`.

Launch the gallery with the Qt 6 platform theme explicitly, especially if
your session exports `QT_QPA_PLATFORMTHEME=qt5ct`:

```sh
QT_QPA_PLATFORMTHEME=qt6ct QT_STYLE_OVERRIDE=kvantum ./build/qt6
```

Match the font and scale before comparing text. Qt and GTK can still differ
in glyph positioning and antialiasing.

## Compare

1. Use the same display, DPI, scale, and effective UI font. Record the
   settings for each capture: the legacy GTK 2 theme sets its own font and
   uses larger artwork, so identical desktop settings alone may not match.
2. Match the client sizes if a toolkit's minimum size pushes it past the
   requested size. Capture the active window at native resolution, with the
   pointer off the controls. Crop to the client area for widget comparisons;
   include the frame only when checking window decorations. Don't rescale
   the images.
3. Capture the initial state first: enabled and disabled controls, check and
   radio indicators, 60% progress, and `Item 02` selected. In GTK 3 and 4,
   check the on, off, and disabled switches too. Then compare individual
   states: hover or hold **Enabled**, focus the editable field, toggle the
   enabled switches, open the drop-down, scroll the list, and switch tabs.
4. Compare like states at actual pixel size. Measure bevels, padding,
   indicator dimensions, and selection colours on individual controls.
   The closest native control can have a different layout or popup
   implementation, so a whole-window diff is not a pass/fail test.

In the GTK galleries, the unfilled progress track should match the dialog
face grey, with a sunken bevel and navy fill.
In GTK 3 and 4, check that the switch symbols remain crisp at both 1× and 2×
window scaling, including when hovered or disabled. The off ring and on bar
should have the same stroke thickness.

For GTK 3, check that checkbox and radio artwork has hard pixel edges
at both 1× and 2× window scaling, including on disabled indicators. Check
that raised text, image, and dialog action buttons have square bevel joins
and that flat buttons have square corners on hover. Text fields, including
disabled ones, and both parts of the drop-down should have square corner
joins at both scales. Check that spin-box and submenu arrows, scrollbar
troughs, and notebook tab borders also stay crisp at both scales.

With Kvantum, hold **Enabled** to check for a sunken bevel: dark top/left
edges and light bottom/right edges. In a Qt dialog, the default action should
show the same bevel without an extra black outline. Tab to a button to check
that its dotted keyboard-focus outline is visible and the dots don't merge
at the corners.

**Known Kvantum difference:** GTK 3 draws a white highlight 1 px down and
right of the disabled checkbox text. Stock Kvantum skips text shadows on
disabled checkbox labels. Enabling `text.shadow` would change the enabled
labels instead, so Redmond2K leaves it off.

Wine/Win32 and browser-specific UI aren't covered by these galleries.
