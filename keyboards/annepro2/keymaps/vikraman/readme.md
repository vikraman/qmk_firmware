# vikraman's anne pro 2

The corne layout (`keyboards/crkbd/keymaps/vikraman`) placed inside a 60%, for
building corne muscle memory on the board used most. The corne-shaped keys
behave exactly as on the corne: same alphas, home-row mods, thumbs, layers,
combos, magic and leader. The keys a corne lacks are "extras".

Targets the C18 (`annepro2/c18`); the C15 has too little RAM.

## Build and flash

```
qmk compile -kb annepro2/c18 -km vikraman
qmk flash -kb annepro2/c18 -km vikraman
```

Flashing needs `annepro2_tools`. Hold Esc while plugging in to enter IAP mode.
The LED firmware (shine) doesn't change.

## Layout

```
Esc  1    2    3    4    5    6    7    8    9    0    -    =    Bspc
Tab^◇ Q   W    E    R    T    Y    U    I    O    P    \    [    ]
OS⌃   A   S^⌃  D^⌥  F^⌘  G    H    J^⌘  K^⌥  L^⌃  ;    '    Ent
OS⇧       Z    X    C    V^⇧  B    N    M^⇧  ,    .    /    OS⌘
Lead Esc  Tab^Num        Spc^✦          Bspc^Nav Ent^Sym Magic^⌘ Fn
```

- Corne footprint: Tab to `\` (the key right of P), Caps to `'`, both
  Shifts, and the whole bottom row except LCtrl.
- Thumbs, in corne order: left of space is Esc then Tab^Num, right of space is
  Bspc^Nav, Ent^Sym, Magic^⌘. RCtrl holds the hardware layer.
- Extras: the number row, the old `[` `]` `\` keys (now `\` `[` `]`), Enter
  and LCtrl (leader).
- NUM, SYM, NAV, MOUSE (NUM+SYM), MATH (Tab+Spc) and GREEK (Bspc+Ent) are the
  corne's; see the corne readme.

Dynamic macro (as on the corne): Nav+`\` (right of P) records and stops,
Nav+`;` plays. The number row pulses red while recording.

## Strict mode

`Fn`+`B` toggles strict mode, which is saved in EEPROM.

- In strict mode the extras do nothing on the base layers, and their LEDs go
  dark, so only the corne's shape lights up.
- Pressing an extra flashes it red and lights the corne key that types the
  same thing, plus the thumb for that key's layer. For example, `1` lights the
  Num thumb and the `1` on NUM, and Bspc lights the Bspc^Nav thumb.

Start with strict mode off, and leave it on once the hints stop showing up.

## Meta in Emacs

Cmd and left Opt are both Meta, so the emacs config stays as is.

- Hold the Magic^⌘ thumb for Meta with a left-hand letter (`M-x`, `M-w`,
  `M-f`, `M-b`, `M-v`). It takes effect at once.
- Hold `D` or `F` for Meta with a right-hand letter (`M-y`, `M-.`). Home-row
  mods only act after the tapping term.

## FN layer (hold RCtrl)

- Number row: boot, BT1–4, USB, unpair.
- Top row: RGB speed, saturation and hue up, next effect, brightness up.
- Home row: the same, down, plus RGB on/off.
- Bottom row: brightness down, sentence case, EEPROM clear, reboot, strict.

## Responsiveness

- The LED chip is fed over a 57600-baud UART. A frame takes ~54 ms, and with
  ChibiOS's 16-byte serial buffer every flush used to block key scanning. Now
  `halconf.h` makes the buffer big enough for a whole frame, and
  `RGB_MATRIX_LED_FLUSH_LIMIT` is 60 ms, so the queue drains between frames.
- No tap dances, and G/H/B/N are plain letters.
- The tapping term is 200 ms (the corne uses 180) for the heavier box whites.
  Flow tap still makes hrm letters type immediately mid-word.

## Flash budget

48 KB of firmware space; this build uses ~48.8 KB (156 bytes free). To fit,
it drops autocorrect, lumino (Fn has built-in brightness keys instead), NKRO
and palettefx; the base effect is QMK's solid reactive, and `hue+` sets its
colour. Those last two made room for the keycoach module.

## KeyCoach

The `vikraman/keycoach` module (`modules/vikraman/keycoach`) streams layer, mods and
key events over Raw HID to the KeyCoach daemon (`~/devel/keyboards/keycoach`),
which drives the sketchybar layer display and nudges. It only sends while the
daemon pings it.
