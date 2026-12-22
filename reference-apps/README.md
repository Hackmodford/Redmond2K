# Reference apps

These four galleries display the same controls and startup states using each
toolkit's native widgets. They share the labels, row order, and requested
640 × 540 client size, but do not override the theme's colours, fonts, or
control dimensions. Differences in natural widget sizes are part of what
you're comparing.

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
   radio indicators, 60% progress, and `Item 02` selected. Then compare
   individual states: hover or hold **Enabled**, focus the editable field,
   open the drop-down, scroll the list, and switch tabs.
4. Compare like states at actual pixel size. Measure bevels, padding,
   indicator dimensions, and selection colours on individual controls.
   The closest native control can have a different layout or popup
   implementation, so a whole-window diff is not a pass/fail test.

Wine/Win32 and browser-specific UI aren't covered by these galleries.
