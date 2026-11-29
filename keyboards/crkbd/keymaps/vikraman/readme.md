# vikraman's corne

Port of the moonlander/kyria layout to a crkbd rev1 PCB with an RP2040 drop-in
controller (`CONVERT_TO = rp2040_ce`), 64x128 portrait OLEDs and per-key RGB.

Design goals:

- No thumb ever holds Cmd or Opt. They stay as home-row mods, to spare the left
  thumb.
- Hyper and Meh sit where Karabiner puts them on the MacBook: hold Space for
  Hyper, hold Tab for Meh.
- The outer left thumb key, which needs the thumb to curl inward, only gets
  light use (Esc/Nav).
- The OLEDs and RGB act as a live map of the current layer while you learn it.

## Build and flash

```
qmk compile -kb crkbd/rev1 -km vikraman
```

Put each half into the bootloader, then copy `crkbd_rev1_vikraman.uf2` onto
the `RPI-RP2` drive. Do the left (USB) half first, then plug the right half in
on its own.

Three ways to reach the bootloader:

- Double-tap the reset button.
- Hold the top outer key while plugging in.
- Press `QK_BOOT` on the mouse layer.

The USB half is always the left one; there's no `EE_HANDS`.

## Layers

`^` marks the hold action. ⌘ ⌥ ⌃ ⇧ are home-row mods, ✦ is Hyper and ◇ is Meh.

### QWERTY (default)

```
Tab^◇  Q    W    E    R    T          Y    U    I    O    P    \
OS⌃    A    S^⌃  D^⌥  F^⌘  G          H    J^⌘  K^⌥  L^⌃  ;    '
OS⇧    Z    X    C    V^⇧  B          N    M^⇧  ,    .    /    OS⇧
              Esc^Nav Tab^Num Spc^✦    Bspc  Ent^Sym  Magic^Mouse
```

- The two inner 1.5u thumb keys are Space (left) and Bspc (right).
- Bspc is a tap dance: double-tap deletes a word, three or more taps repeat it.
- Magic completes words and falls back to repeat (see `magic.c`).
- Double-tap OS⌃ to toggle Caps Word.

### GRAPHITE (`TO` from the mouse layer)

```
       Q    L    D    W    B          J    F    O    U    ;
       N    R^⌃  T^⌥  S^⌘  G          Y    H^⌘  E^⌥  I^⌃  A
       Z    X    M    C^⇧  V          K    P^⇧  ,    .    /
```

### NUM (hold the left Tab thumb)

```
       %    -    +    $    &          =    7    8    9    ^
       !    :    .    ,    |          £    1    2    3    _
       ^    /    *    #    ~          @    4    5    6    ?
                       \ on Spc        0 on Bspc, 1 on Ent
```

### SYM (hold Ent)

```
       $    !    "    &    #          =    }    {    ^    ;
`      |    <    -    >    =          <    )    (    ~    _
       ^    ;    .    ,    ~          >    ]    [    !    ?
                  / on Tab, \ on Spc
```

### NAV (hold Esc)

```
App    PgU  Back Up   Fwd  Lock       Ldr  SelW Rep  ARep SentCase
C-A    PgD  Lt   Dn   Rt   Del        ⇧    ⌘    ⌥    ⌃
Win         Home Word End  Ent        Prev Vol- Mute Vol+ Next Play
                                       0 on Bspc, 1 on Ent
```

Keep a right-hand mod held while the left hand navigates: ⌥+arrows jumps by
word, ⇧ selects, ⌘ goes to line ends.

### MOUSE (hold Magic)

```
Lock   W↑   Btn  M↑   Dbl  Fast       RGB  F7   F8   F9   F10  Boot
       W↓   M←   M↓   M→   Slow       Mode F4   F5   F6   F11  →Graphite
       Rel  Hold Sel1 Sel2 Sel3       Lum  F1   F2   F3   F12  →Qwerty
                 Mid Right Left       AutoCorrect Reboot
```

The left thumbs click while the right thumb holds the layer.

## OLED

Each half draws its own hand of the current layer:

- Header: the layer name, then the mod line (⌃ ⌥ ⌘ ⇧, plus ✦ or ◇ for
  Hyper/Meh). Each mod lights while it's held or one-shot.
- Grid: on QWERTY/Graphite, each key's hold action (mod glyph) appears under
  its letter. Keys you're holding are inverted.
- Thumb row: the tap glyph, with the hold layer or mod underneath.
- Footer:
  - Left half: Caps Word, layer lock, autocorrect and sentence case.
  - Right half: WPM.
  - Both halves: two hint lines for the current layer.

## RGB

- QWERTY/Graphite: PaletteFx reactive.
- Other layers: only the keys bound on that layer light up, coloured by kind:
  digits green, arrows blue, brackets yellow, media green, boot red, and so on.
- Underglow:
  - The layer colour.
  - Mod colours while a mod is held: Hyper white, Meh gold.
  - White while Caps Word is on.

## Changes from the moonlander

- Meh and Hyper moved from G/H and B/N to Tab and Space, so G, H, B and N
  are plain letters.
- Cmd moved off the Space thumb; it's on F/J (QWERTY) or S/H (Graphite) only.
- While Hyper or Meh is held, the other home-row mods type their letter, so
  slow `✦+F`-style hotkeys never pick up an extra Cmd.
- Leader, select word, Rep, Alt-Rep and the sentence-case toggle moved to the
  right hand of NAV. The number row moved to NUM, and F-keys to MOUSE.
