# vikraman's nuphy air60 v2

The corne layout (`keyboards/crkbd/keymaps/vikraman`) placed inside the Air60
V2, as on the anne pro 2 (`keyboards/annepro2/keymaps/vikraman`). The
corne-shaped keys behave exactly as on the corne: same alphas, home-row mods,
thumbs, layers, combos, magic and leader. The keys a corne lacks are "extras".

The board code (`keyboards/nuphy/air60_v2/ansi`) is nuphy-src's, moved onto
current qmk with the API fixes from qmk PR #25994. Its wireless code is older
than stock v2.1.5, so Bluetooth may be less stable than stock.

## Build and flash

```
qmk compile -kb nuphy/air60_v2/ansi -km vikraman
qmk flash -kb nuphy/air60_v2/ansi -km vikraman
```

Put the dial on USB, hold Esc while plugging in (stm32 dfu), then flash. Clear
EEPROM afterwards (`Fn`+`C`).

## Layout

```
Esc  1    2    3    4    5    6    7    8    9    0    -    =    Bspc
Tab^◇ Q   W    E    R    T    Y    U    I    O    P    \    [    ]
OS⌃   A   S^⌃  D^⌥  F^⌘  G    H    J^⌘  K^⌥  L^⌃  ;    '         Ent
OS⇧   Z   X    C    V^⇧  B    N    M^⇧  ,    .    /    OS⌘  ↑    Del
Lead Esc  Tab^Num        Spc^✦          Bspc^Nav Ent^Sym Magic^⌘ Fn  →
```

- Corne footprint: Tab to `\` (the key right of P), Caps to `'`, both
  Shifts, and the bottom row from Opt to ↓.
- Thumbs, in corne order: Opt is Esc, Cmd is Tab^Num, right Cmd is Bspc^Nav,
  Fn is Ent^Sym, ← is Magic^⌘. ↓ holds the hardware layer.
- Extras: the number row, `[` `]`, Enter, ↑, Del, → and Ctrl (leader).
- NUM, SYM, NAV, MOUSE (NUM+SYM), MATH (Tab+Spc) and GREEK (Bspc+Ent) are the
  corne's; see the corne readme.

## Strict mode

The Mac/Win switch sets strict mode: Win is on. `Fn`+`B` flips it until the
switch next moves.

- In strict mode the extras do nothing on the base layers, and their LEDs go
  dark.
- Pressing an extra flashes it red and lights the corne key that types the
  same thing, plus the thumb for that key's layer.

The switch no longer changes the base layer or NKRO.

## Side bars

The side bars stand in for the corne's oled. With nothing to show they keep
nuphy's effect (Fn side keys). Nuphy's battery, pairing and Mac/Win cues still
win.

- Left: leader (white), macro recording (red pulse), strict change (1 s red
  on, green off), held layer colour (breathing when locked), caps word
  (white), armed one-shot mods (pulse), break due (amber to red).
- Right: wpm, one led per 20 wpm from the front; the whole bar turns blue,
  cyan, green, amber, red as it fills.

Both bars run at half the side brightness (Fn side keys).

The number row no longer shows the recording and break cues.

## FN layer (hold ↓)

- Number row: boot, brightness, mission control, spotlight, dictation, dnd,
  media, volume (stock).
- Top row: BLE 1–3 and 2.4G on Q–R; `[` resets the wireless pairings (long
  press), `]` toggles sleep, `\` shows the battery on the side lights (stock).
- Home row: RGB on/off, next effect, hue, saturation, brightness, speed.
- Bottom row: brightness down, sentence case, EEPROM clear, reboot, strict;
  `,` `.` side light speed, ↑ Del side brightness, ← → side mode and hue.

## KeyCoach

The `vikraman/keycoach` module streams layer, mods and key events over Raw HID
to the KeyCoach daemon (`~/devel/keyboards/keycoach`). USB only.
