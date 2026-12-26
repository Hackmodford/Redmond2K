# Redmond2K

A Windows 2000 desktop for XFCE on Linux, assembled piece by piece: the widget
theme, the window borders, the login screen, the taskbar, the event sounds, and
even the browser chrome.

Built and tested on Fedora 44 + XFCE. Most of it is portable; the parts that
aren't are called out below.

## What's in here

| Directory | What it is |
| --- | --- |
| [theme/](theme/) | The GTK 2/3/4 + xfwm4 theme, Kvantum theme, and Wine colour scheme |
| [reference-apps/](reference-apps/) | Matched native widget galleries for comparing GTK 2/3/4 and Qt 6/Kvantum |
| [Lightdm/](Lightdm/) | A `lightdm-webkit2-greeter` theme styled after the Win2K logon dialog |
| [sounds/](sounds/) | A freedesktop sound theme built from the Windows ME sounds, with a session-end daemon |
| [xfce4-panel/](xfce4-panel/) | A saved panel profile (Start button, quick launch, tasklist, tray, clock) and the Grab Handle plugin |
| [waterfox/](waterfox/) | A `userChrome.css` that makes Waterfox look period-correct |
| [firefox/](firefox/) | The same `userChrome.css`, kept separately for Firefox fixes |
| [brave/](brave/) | An unpacked Brave theme with a Win2K grey tab strip and toolbar |
| [brave-bevel/](brave-bevel/) | An optional Brave extension that draws a sunken edge and Win2K scrollbars on web pages |
| [vscode/](vscode/) | VS Code's 2026 Dark theme with a Win2K grey title/menu bar and status bar, plus SE98 file icons ([install](vscode/readme.md)) |
| [vicinae/](vicinae/) | A Vicinae launcher theme with Win2K grey and navy selections |
| [discord/](discord/) | A BetterDiscord theme with a Win2K grey title bar and server list, and a sunken chat area |
| [ulauncher/](ulauncher/) | A Ulauncher theme with Win2K bevels and navy selections |
| [screensaver/](screensaver/) | Wine Saver: a Win2K-style Screen Saver dialog that previews and runs `.scr` files through Wine |

Each directory with anything non-obvious has its own readme. This page is the
tour and the install order.

## Install order

The pieces are independent, but this order avoids looking at a half-themed
desktop:

1. [Fonts](#fonts) — everything else references them
2. [GTK + xfwm4 theme](#gtk--xfwm4-theme)
3. [Icons and cursors](#icons-and-cursors)
4. [Panel](#panel)
5. [Sounds](#sounds)
6. [LightDM greeter](#lightdm-greeter)
7. [Waterfox / Firefox](#waterfox--firefox) or [Brave](#brave)
8. [Vicinae](#vicinae)
9. [Ulauncher](#ulauncher)
10. [Discord](#discord)
11. [Wine Saver](#wine-saver)

## Fonts

The look depends on **Tahoma** (the Windows 2000 UI font) and **Lucida Sans
Unicode** (the panel clock's date line).

**You have to source both fonts yourself.** They are proprietary Microsoft
fonts, so they aren't bundled in this repo and aren't redistributable. Take
them from a licensed Windows installation, where they live in
`C:\Windows\Fonts`:

| File | Font |
| --- | --- |
| `tahoma.ttf` | Tahoma Regular |
| `tahomabd.ttf` | Tahoma Bold |
| `l_10646.ttf` | Lucida Sans Unicode |

**Install them system-wide, not per-user.** The LightDM greeter runs as the
`lightdm` user before you log in, so anything under your `~/.local/share/fonts`
is invisible to it and the login screen falls back to a generic sans-serif.

```
sudo mkdir -p /usr/local/share/fonts/win2k
sudo cp tahoma.ttf tahomabd.ttf l_10646.ttf /usr/local/share/fonts/win2k/
sudo chmod 644 /usr/local/share/fonts/win2k/*.ttf
sudo fc-cache -f
```

Check it took:

```
fc-list | grep -i tahoma
```

Without Tahoma, everything falls back to `MS Sans Serif` or your default
sans-serif. It still works; it just isn't right.

The Whisker Menu Start label requests Tahoma Bold even if you choose a
different desktop font. It uses 109% of the GTK font size to match the
original Start label's glyph height.

## GTK + xfwm4 theme

`theme/Redmond2K` covers GTK 2, GTK 3, GTK 4, xfwm4 window decorations, and a
Wine registry file. Install it for your user:

```
mkdir -p ~/.local/share/themes
cp -r theme/Redmond2K ~/.local/share/themes/
```

Then select it. Via the GUI that's Settings → Appearance → Style for the widget
theme and Settings → Window Manager → Style for the borders. Via `xfconf`:

```
xfconf-query -c xsettings    -p /Net/ThemeName    -s Redmond2K
xfconf-query -c xfwm4        -p /general/theme    -s Redmond2K
xfconf-query -c xsettings    -p /Gtk/FontName     -s "Tahoma 8.25"
xfconf-query -c xfwm4        -p /general/title_font -s "Tahoma Bold 8.25"
```

Windows 2000 used Tahoma 8pt at 96 DPI, which Windows rounds to 11px. At 96
DPI Pango renders 8pt as 10.67px, so 8.25pt is used to land on exactly 11px.

With display scaling (Settings → Appearance → Settings → Window Scaling),
check that GTK's unscaled DPI is 96. It is stored in 1/1024ths, so the value
should be 98304:

```
xfconf-query -c xsettings    -p /Gdk/UnscaledDPI  -s 98304
```

A wrong value (`96000`, i.e. 93.75 DPI, has been seen) shrinks every GTK
app's text and makes Waterfox render at a fractional scale such as 1.94,
which puts the theme's 1px bevels between device pixels.

A few settings that matter for the illusion, all under Settings → Window
Manager → Advanced or `xfwm4` xfconf:

- Window animations off (the theme's `settings.ini` already disables GTK
  animations)
- Title button layout `O|HMC` — the theme's `themerc` sets this

The titlebar buttons ship in two styles. `smooth` is the default and draws the
close button's X one pixel per row, which reads as a clean diagonal at 2x;
`classic` is the original artwork, doubled 2x2 throughout so it downscales
without artefacts. Switch with:

```
./theme/set-button-style.sh           # list styles, mark the active one
./theme/set-button-style.sh classic
```

See [theme/Redmond2K/xfwm4/button-styles/](theme/Redmond2K/xfwm4/button-styles/).

Keep the active and inactive titlebar gradient strips 4096 pixels wide. On
wide windows, a narrower source lets stock xfwm4 wrap the light end of the
gradient into a seam beside the app icon. The width does not affect layout.

For Wine applications, apply the matching colour scheme:

```
wine regedit "theme/Redmond2K/wine/Redmond97 SE Millennium.reg"
```

### Apps that draw their own title bar (Lutris, Disks, …)

Some GTK apps replace the window title bar with their own "header bar"
(client-side decorations, CSD): Lutris, GNOME Disks, Passwords and Keys,
Catfish, Problem Reporting. They skip xfwm4's Win2K title bar and draw a big
blue bar with oversized buttons instead.

The fix needs one extra dependency, **[GTK-NoCSD](https://codeberg.org/MorsMortium/gtk-nocsd)**,
an `LD_PRELOAD` library that gives these apps back the real xfwm4 title bar
and moves their header bar into the window. The theme then styles that bar as
a flat grey toolbar. It covers GTK 3, GTK 4, libhandy and libadwaita apps.

On Fedora it is in a third-party COPR:

```
sudo dnf copr enable hazel-bunny/ricing
sudo dnf install gtk-nocsd
```

Try it on one app first:

```
LD_PRELOAD=/usr/lib64/libgtk-nocsd.so lutris
```

To use it everywhere, load it at login. Add this to **`~/.zprofile`** (zsh)
or **`~/.bash_profile`** (bash), then log out and back in:

```
if [ -r /usr/lib64/libgtk-nocsd.so ]; then
    export LD_PRELOAD="/usr/lib64/libgtk-nocsd.so${LD_PRELOAD:+:$LD_PRELOAD}"
fi
```

It has to be a login file. Fedora starts the XFCE session through a
non-interactive login shell, which never reads `~/.zshrc` or `~/.bashrc`, so
putting it there only affects apps started from a terminal. The upstream
example script uses `/usr/lib/`; on Fedora the library is in `/usr/lib64/`.
Check it reached the session with:

```
tr '\0' '\n' < /proc/$(pgrep -u $USER -x xfce4-session)/environ | grep LD_PRELOAD
```

Flatpaks don't inherit the session's `LD_PRELOAD`, and they can't see
`/usr`. The COPR package also installs a copy in `/opt` for this:

```
flatpak override --user --filesystem=/opt/gtk-nocsd:ro --env=LD_PRELOAD=/opt/gtk-nocsd/libgtk-nocsd.so
```

Undo with `flatpak override --user --nofilesystem=/opt/gtk-nocsd --unset-env=LD_PRELOAD`
rather than `--reset`, which also drops any other global overrides.
libadwaita apps get the Win2K title bar but keep their GNOME-style insides,
because libadwaita mostly ignores GTK themes.

**libhandy apps** (Disks, Passwords and Keys) leave no trace in CSS that
GTK-NoCSD is running, so the theme always styles their header bars as grey
toolbars. Without GTK-NoCSD loaded, that grey bar becomes their only title
bar.

**Lutris** has two extras:

- In Lutris, set Preferences → Interface → Theme to **Light**. Its "Default"
  means dark unless the desktop reports a light colour scheme, which XFCE
  doesn't.
- The theme ships a Lutris-only variant, `gtk-3.0/gtk-lutris.css`, that gives
  the game grid the same sunken border as the sidebar. GTK 3 loads it when
  Lutris runs with `GTK_THEME=Redmond2K:lutris`. Copy the system launcher and
  change its `Exec=` line:

  ```
  sed 's|^Exec=lutris %U$|Exec=env GTK_THEME=Redmond2K:lutris lutris %U|' \
      /usr/share/applications/net.lutris.Lutris.desktop \
      > ~/.local/share/applications/net.lutris.Lutris.desktop
  ```

## Icons and cursors

Neither is bundled here — both are separate projects, and
`theme/Redmond2K/index.theme` just names the icon theme it expects (`SE98`).

**Icons: [SE98](https://github.com/nestoris/Win98SE)**, a Win98 SE icon theme.
Install it, then switch it to the Windows 2000 icon variants — the theme ships
both sets, and the awk script hardlinks the `*_win2k.png` files over the
defaults and refreshes the icon cache:

Install it to `/usr/share/icons`, not `~/.local/share/icons`, for the same
reason as the fonts — the greeter and any other user's session need to resolve
it too.

```
git clone https://github.com/nestoris/Win98SE.git
sudo cp -r Win98SE/SE98 /usr/share/icons/
cd /usr/share/icons/SE98
sudo ./win2k_icons.awk
```

`./win98_icons.awk` in the same directory puts the Win98 icons back.

Then select it:

```
xfconf-query -c xsettings -p /Net/IconThemeName -s SE98
```

**Cursors: [ModernXP](https://github.com/na0miluv/modernXP-cursor-theme)**.

## Panel

`xfce4-panel/redmond2k-panel.md.tar.bz2` is an
[xfce4-panel-profiles](https://docs.xfce.org/apps/xfce4-panel-profiles/start)
backup: a single 28px bottom panel with a Whisker Menu titled ` Start `, three
quick-launch buttons, a tasklist with labels, the system tray, a PulseAudio
plugin, a show-desktop button, and a clock set to `%-I:%M %p` over `%m/%d/%Y`.

```
sudo dnf install xfce4-panel-profiles xfce4-whiskermenu-plugin
xfce4-panel-profiles load xfce4-panel/redmond2k-panel.md.tar.bz2
```

**This replaces your current panel layout.** Save your own first
(`xfce4-panel-profiles save mine`) if you want it back.

The three launchers point at applications from the machine this was captured
on, so expect to re-point them at your own. The tray's `known-items` list is
likewise a snapshot and is harmless if the applications aren't installed.

### Grab handles

The tasklist draws an inset Win2K divider and a short grab handle on its left
edge. To put the same pair anywhere else (e.g. left of the quick-launch icons),
install the small **Grab Handle** panel plugin in `xfce4-panel/handle/`. It goes
into `~/.local`, so only the build headers need sudo:

```
sudo dnf install xfce4-panel-devel
xfce4-panel/handle/install.sh   # "uninstall" to remove
xfce4-panel -r
```

Then add **Grab Handle** from Panel → Add New Items, as many as you like. It
draws nothing itself; its look comes from `.redmond2k-handle` in
`gtk-3.0/gtk-xfce4.css`. The panel's own Separator plugin can't be themed this
way: it draws its line and dots directly and ignores CSS.

## Sounds

A freedesktop sound theme built from the Windows ME sound set, plus a small
root daemon that plays the shutdown sound at session end — which is harder than
it sounds, because the audio device is revoked with the session.

```
cd sounds
./install.sh                    # theme, for the current user
sudo ./install-session-sound.sh # session-end sound (logout/shutdown/restart)
./test.sh                       # play everything in order
```

[sounds/readme.md](sounds/readme.md) explains why the daemon runs as root, how
each of logout/shutdown/restart is detected, and how to uninstall it.

## LightDM greeter

A Win2K logon dialog for `lightdm-webkit2-greeter`, forked from
[Chicago95](https://github.com/grassmunk/Chicago95)'s greeter.

```
cd Lightdm
./install.sh                    # into /usr/share/lightdm-webkit/themes
```

You also need `lightdm-webkit2-greeter` itself, and `/etc/lightdm/lightdm.conf`
pointed at it:

```
[Seat:*]
greeter-session=lightdm-webkit2-greeter
```

...plus `webkit_theme = Redmond2K` under `[greeter]` in
`/etc/lightdm/lightdm-webkit2-greeter.conf`.

On Fedora 44 the greeter has to be built from source — the COPR packages were
built against the older `webkit2gtk-4.0`/libsoup2 stack, which Fedora 44
doesn't ship. Upstream's `meson.build` hard-requires 4.0, so it needs a patch
to try 4.1 first:

```diff
 gtk3            = dependency('gtk+-3.0',                     version: '>=3.18')
-webkit2         = dependency('webkit2gtk-4.0',               version: '>=2.12')
-webkit2_webext  = dependency('webkit2gtk-web-extension-4.0', version: '>=2.12')
+webkit2         = dependency('webkit2gtk-4.1',               version: '>=2.12', required: false)
+if webkit2.found()
+  webkit2_webext = dependency('webkit2gtk-web-extension-4.1', version: '>=2.12')
+else
+  webkit2        = dependency('webkit2gtk-4.0',               version: '>=2.12')
+  webkit2_webext = dependency('webkit2gtk-web-extension-4.0', version: '>=2.12')
+endif
```

Full build steps, dependencies and credits are in
[Lightdm/Redmond2K/README.md](Lightdm/Redmond2K/README.md).

## Waterfox / Firefox

`waterfox/userChrome.css` restyles the browser chrome: bitmap navigation icons,
Win2K bevels around the toolbars, flat square tabs, a recessed content frame,
and the status bar. `firefox/` is a copy of it for Firefox; use that folder
in place of `waterfox/` below.

Find your profile directory (`about:profiles` → Root Directory), then:

```
mkdir -p <profile>/chrome
cp -r waterfox/userChrome.css waterfox/icons waterfox/assets <profile>/chrome/
```

Custom stylesheets are off by default. In `about:config`, set:

```
toolkit.legacyUserProfileCustomizations.stylesheets = true
```

The bevels are drawn in whole pixels, so the browser needs a whole-number
scale. Waterfox takes it from the desktop; if it renders slightly small or
lines look blended, check `Gdk/UnscaledDPI` (see the GTK theme section).

Restart the browser.

## Brave

1. Open `brave://extensions` and enable **Developer mode**.
2. Click **Load unpacked** and select the [brave/](brave/) directory.
3. In `brave://settings/appearance`, enable **Use system title bar and borders**
   to keep the xfwm4 window decorations.

The theme gives the tab strip and toolbar the Win2K window grey (`#D4D0C8`),
the active tab `#EDECE8`, and the toolbar button icons black (`#000000`).
Brave shares a colour setting between the active tab and toolbar, so the
theme uses a two-colour image aligned to the horizontal tab layout. Other
layouts may not align the same way.

This replaces Brave's GTK theme without changing the desktop GTK theme.
Select **GTK** again in Appearance to switch back.

Choosing **GTK**, **QT**, **Classic** or a colour in Appearance disables the
theme. Themes aren't listed in `brave://extensions`, so bring it back by
clicking **Load unpacked** and selecting [brave/](brave/) again.

### Page bevel and scrollbars (optional)

Themes can't draw a border around the page, so [brave-bevel/](brave-bevel/)
is a separate extension that adds the Win2K sunken edge as a click-through
overlay on every page, and gives page scrollbars the Win2K look. The page's
main scrollbar sits inside the sunken edge, as in Win2K. Load it the same
way: **Load unpacked** → [brave-bevel/](brave-bevel/). After pulling changes,
click its reload button in `brave://extensions`.

It needs access to all sites. Brave doesn't run extensions on `brave://`
pages, the New Tab page, the Chrome Web Store or the PDF viewer, so those have
no bevel and keep Brave's scrollbars. The overlay covers the outer 2px of the
page. Pages that style their own scrollbars get the Win2K ones instead. A
page that hides a scrollbar by setting its width to 0, instead of the usual
`display: none` or `scrollbar-width: none`, will show it again.

## Vicinae

Install the [Redmond2K theme](vicinae/redmond2k.toml) for your user:

```sh
themes_dir="${XDG_DATA_HOME:-$HOME/.local/share}/vicinae/themes"
install -Dm644 vicinae/redmond2k.toml "$themes_dir/redmond2k.toml"
```

In the launcher, run **Set Theme** and choose **Redmond2K**, or run
`vicinae theme set redmond2k`. Use **Set Theme** again to switch back.

The theme sets the grey window face, navy selections with white text, and a
two-line frame. For square outer corners and an opaque window, merge these
settings into your existing Vicinae config (usually
`~/.config/vicinae/settings.json`):

```json
{
  "launcher_window": {
    "rounding": 0,
    "opacity": 1.0,
    "material": "none"
  }
}
```

If you already installed Tahoma, you can also set `font.normal.family` to
`"Tahoma"`. These settings affect all Vicinae themes. The TOML theme can't
change the shape of result rows or draw GTK's directional bevels.

## Ulauncher

Install the [Redmond2K theme](ulauncher/redmond2k/) for your user:

```sh
theme_dir="${XDG_CONFIG_HOME:-$HOME/.config}/ulauncher/user-themes/redmond2k"
install -Dm644 ulauncher/redmond2k/manifest.json "$theme_dir/manifest.json"
install -Dm644 ulauncher/redmond2k/theme.css "$theme_dir/theme.css"
install -Dm644 ulauncher/redmond2k/theme-gtk-3.20.css "$theme_dir/theme-gtk-3.20.css"
```

In Ulauncher Preferences → Appearance, choose **Redmond2K**. The theme adds
square corners, a grey raised window frame, a white recessed search field, and
navy result selections. It also hides the launcher's settings gear (GTK3 CSS
can't remove it, so it's transparent and moved outside the frame), so open
Preferences from Ulauncher's tray icon (keep the indicator icon enabled).
Ulauncher reloads the theme when you select it.
Press **Ctrl+Space** to open the launcher (change its shortcut in Preferences
if it conflicts with another application).

### Darker tray icon

The Fedora Ulauncher package ships a charcoal tray icon for light panels.
Install it as a per-user override without changing your icon theme:

```sh
icon=/usr/share/icons/ubuntu-mono-light/scalable/apps/ulauncher-indicator.svg
icon_theme="${XDG_DATA_HOME:-$HOME/.local/share}/icons/hicolor"
for size in scalable 48x48; do
  install -Dm644 "$icon" "$icon_theme/$size/apps/ulauncher-indicator.svg"
done
gtk-update-icon-cache --force --ignore-theme-index "$icon_theme"
xfce4-panel -r
```

The cache refresh makes GTK pick up the new files. To revert, remove the two
user copies, refresh the cache again, and restart the panel.

## Discord

With [BetterDiscord](https://betterdiscord.app/) installed, link the
[theme](discord/redmond2k.theme.css) into its themes folder:

```sh
ln -s "$PWD/discord/redmond2k.theme.css" ~/.config/BetterDiscord/themes/
```

Enable **Redmond2K** in User Settings → BetterDiscord → Themes. Like the
VS Code theme, it only changes the outer edges. The title bar and server list
use the grey window colour, with navy server indicators and Win2K flat
toolbar buttons, and the channel list
and chat get a sunken Win2K edge. Everything inside the sunken area keeps Discord's own theme. Discord changes its class
names between builds, so the theme matches only the stable part of each name.
If a Discord update breaks the layout, check those selectors first.

## Wine Saver

Wine Saver (`screensaver/redmond2k-screensaver.py`) is the Win2K "Display Properties →
Screen Saver" tab: pick a `.scr`, watch it in the little monitor, open its
Settings, or Preview it full screen. Everything runs through Wine, and
[XScreenSaver](https://www.jwz.org/xscreensaver/) runs the chosen one when
you're idle.

No screen savers ship with Redmond2K (they're copyrighted). Copy your own
`.scr` files into any folder and point the dialog at it with **Browse...**, or
pass the folder on the command line:

```
redmond2k-screensaver ~/screensavers
```

Install it for the current user (adds a "Wine Saver" menu entry):

```
sudo dnf install wine xdotool mingw32-gcc gamescope xscreensaver
screensaver/install.sh
```

- `mingw32-gcc` builds `preview-host.exe`, a tiny Wine program that gives the
  saver a window to draw its preview into (`/p <HWND>`, as on Windows).
  Without it everything else works, but the monitor stays blue.
- `gamescope` runs Preview at a period resolution (640×480, 800×600 or
  1024×768, chosen in the dialog), scaled up to full screen with black bars
  like a 4:3 monitor. Without it, savers run at your real resolution.
  It also drives the "Monitor effect" option: a CRT shader (shadow mask,
  scanlines or soft scanlines) drawn over full screen. The shaders and their
  credits are in [screensaver/crt/](screensaver/crt/).
- "Timing" slows savers back to their original speed. They step their
  animation once per Windows timer tick, and Wine's timers are far more
  precise than Windows 2000's (15.6 ms) or Windows 98's (55 ms), so 3D Maze
  runs about twice as fast as it did. A small DLL, also built with
  `mingw32-gcc`, rounds the saver's timers up to the old tick.
- The installer creates a separate Wine prefix for savers
  (`~/.local/share/redmond2k-screensaver/prefix`, about 1.6 GB) and keeps it at
  96 DPI. A high-DPI `~/.wine` would make Wine draw them at a fraction of the
  resolution and scale them up. Saver settings are stored in that prefix, and
  their dialogs open at 96 DPI too, so they're small on a HiDPI screen (at a
  raised DPI, some savers' fixed-size dialogs cut off options). It uses
  Wine's GLX backend rather than EGL, which leaves 3D Pipes black. The prefix
  also gets the Wine colour
  scheme from the [GTK + xfwm4 theme](#gtk--xfwm4-theme) section.

The choices are saved to `~/.config/redmond2k/screensaver.ini`.

**Running as your screen saver.** OK/Apply also writes the folder's savers
into `~/.xscreensaver`'s program list and selects the chosen one (`mode: one`),
or disables the screen saver for "(None)". Your original file is backed up
once to `~/.xscreensaver.redmond2k-backup`, and xscreensaver-settings must
have created `~/.xscreensaver` first. The idle time, locking and power
saving stay in xscreensaver-settings; the savers also show up in its list.

XScreenSaver runs `redmond2k-screensaver --hack SAVER.scr`, which plays the
saver in gamescope (at the dialog's resolution) inside XScreenSaver's own
window, so XScreenSaver keeps the mouse and keyboard and stops it when you
come back.

## Credits

- The GTK/xfwm4 theme is a fork of **Redmond97 SE — Millennium**, itself a port
  of the original Redmond97 "windows" theme
- The greeter is forked from [Chicago95](https://github.com/grassmunk/Chicago95)
  by [grassmunk](https://github.com/grassmunk) — see
  [its readme](Lightdm/Redmond2K/README.md#credits) for the full chain
- Icons are [SE98](https://github.com/nestoris/Win98SE) by
  [nestoris](https://github.com/nestoris), switched to its Win2K variants
- Sounds are the Windows ME set, included here for personal-use theming

## License

The theme carries the GPLv3 ([theme/Redmond2K/LICENSE](theme/Redmond2K/LICENSE)).
The greeter is MIT ([Lightdm/Redmond2K/LICENSE](Lightdm/Redmond2K/LICENSE)).
The VS Code theme is derived from Microsoft's built-in themes, MIT
([vscode/LICENSE](vscode/LICENSE)).
Microsoft fonts and sounds are not covered by either and are not redistributed
by this repo.
