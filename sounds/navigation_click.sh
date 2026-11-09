#!/usr/bin/env bash
# Plays the Win2K "Start Navigation" click when Thunar changes folder.
# Thunar has no hook for this, so we watch the active window's title: a
# title change on the *same* Thunar window means it navigated. A different
# window (new window, dialog, focus change) only resets the state, so
# opening or switching windows stays silent. Switching Thunar tabs also
# changes the title, so it clicks too. X11 only (xdotool/xprop).
set -euo pipefail

# Single instance. Logging out doesn't stop us (Fedora's
# KillUserProcesses=no) and the next login reuses DISPLAY=:0, so every
# login's autostart would add another copy and each navigation would click
# once per copy, slightly out of step. Run as our own process group and
# replace whatever older instance is recorded in the pidfile.
[[ $(ps -o pgid= -p $$) -eq $$ ]] || exec setsid "$0" "$@"
PIDFILE="${XDG_RUNTIME_DIR:-/tmp}/redmond2k-navigation-click.pid"
if old=$(cat "$PIDFILE" 2>/dev/null) && [[ $old != "$$" ]] \
    && [[ $(ps -o args= -p "$old" 2>/dev/null) == "$(ps -o args= -p $$)" ]]; then
    kill -- "-$old" 2>/dev/null || true
fi
echo $$ > "$PIDFILE"

SOUND="$HOME/.local/share/sounds/Redmond2K/stereo/menu-click.wav"
prev_win=""
prev_title=""
while sleep 0.1; do
    # Either call can fail if the window closes mid-poll; treat as no window.
    win=$(xdotool getactivewindow 2>/dev/null) \
        && class=$(xprop -id "$win" WM_CLASS 2>/dev/null) \
        && [[ $class == *[Tt]hunar* ]] \
        && title=$(xdotool getwindowname "$win" 2>/dev/null) \
        || { prev_win=""; prev_title=""; continue; }
    if [[ $win == "$prev_win" && $title != "$prev_title" ]]; then
        paplay "$SOUND" &
    fi
    prev_win=$win
    prev_title=$title
done
