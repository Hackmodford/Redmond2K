# Redmond2K Dark for VS Code

VS Code's built-in **2026 Dark** theme, unchanged except for the outer chrome:
the title/menu bar and status bar use the Win2K window face (`#D4D0C8`) with
black text and `#7F7F7F` borders. The panel cards (sidebars, editor, activity
bar, bottom panel) get a flat `#7F7F7F` border so they read as sunken panes
in the grey window; a true two-tone bevel would need patching VS Code's CSS.

`themes/redmond2k-dark.json` is a copy of upstream `2026-dark.json` with those
overrides; `dark_modern.json`, `dark_plus.json` and `dark_vs.json` are the
upstream files it inherits from. All come from
[microsoft/vscode](https://github.com/microsoft/vscode) (`extensions/theme-defaults`, MIT, see `LICENSE`).

## Install

```bash
./install-icons.sh
ln -s "$PWD" ~/.vscode/extensions/hackmodford.redmond2k-theme-1.0.0
```

Restart VS Code, then *Preferences: Color Theme* → **Redmond2K Dark** and
*Preferences: File Icon Theme* → **Redmond2K SE98**.

## File icons

`fileicons/se98.json` maps file extensions, file names, languages and a few
folder names to [SE98](https://github.com/nestoris/Win98SE) icon names.
`install-icons.sh` copies those icons from the installed SE98 theme into
`fileicons/images/` (not committed). It takes the 32px size because VS Code
draws icons at 16px and the desktop runs at 2x; override with `SIZE=16` or
point at another copy with `SE98_DIR=...`. Re-run it after adding icons to
the mapping.

For the menu bar to be drawn by VS Code (and therefore themed), keep
`"window.titleBarStyle": "custom"`.

Colour themes can't change shapes. For square panel corners (sidebars, editor
area, activity bar, bottom panel), add this to `settings.json`; it applies
whatever theme is selected:

```json
"workbench.sizeCustomizations": {
    "panels.cornerRadius": 0
}
```

`panels.spacing` (0–16) in the same block sets the gap between panels.
Smaller radii such as buttons and inputs (`cornerRadius.small` etc.) aren't
customisable.
