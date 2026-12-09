# vikraman's corne

Port of the moonlander/kyria layout to a crkbd rev1 PCB with an RP2040 drop-in
controller (`CONVERT_TO = rp2040_ce`), 64x128 portrait OLEDs and per-key RGB.

Design goals:

- The left thumb never holds Cmd or Opt; they're home-row mods, plus Cmd on
  the right outer thumb. This spares the injured left thumb.
- Hyper and Meh sit where Karabiner puts them on the MacBook: hold Space for
  Hyper, hold Tab for Meh.
- The outer left thumb key, which needs the thumb to curl inward, is a plain
  Esc and is never held. Nav and Cmd are held with the right thumb.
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
- Hold the top outer key while plugging in. This also wipes the saved settings
  (EEPROM).
- Press `QK_BOOT` on the mouse layer.

The USB half is always the left one; there's no `EE_HANDS`.

## Layers

`^` marks the hold action. ⌘ ⌥ ⌃ ⇧ are home-row mods, ✦ is Hyper and ◇ is Meh.

### QWERTY (default)

```
Tab^◇  Q    W    E    R    T          Y    U    I    O    P    \
OS⌃    A    S^⌃  D^⌥  F^⌘  G          H    J^⌘  K^⌥  L^⌃  ;    '
OS⇧    Z    X    C    V^⇧  B          N    M^⇧  ,    .    /    OS⌘
              Esc  Tab^Num  Spc^✦      Bspc^Nav  Ent^Sym  Magic^⌘
```

- The two inner 1.5u thumb keys are Space (left) and Bspc (right).
- Tap Bspc then hold it to auto-repeat. Word-delete (⌥⌫) is on NAV.
- Hold Magic for Cmd. That's the MacBook's right-Cmd spot, and in Doom
  Emacs it's also Meta.
- Magic completes words and falls back to repeat (see `magic.c`).
- Double-tap OS⌃ to toggle Caps Word. Emacs prefixes like `C-c C-c` don't
  trigger it.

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
                                       0 on Bspc
```

### SYM (hold Ent)

```
       $    !    "    &    #          =    }    {    ^    ;
`      |    <    -    >    =          <    )    (    ~    _
       ^    ;    .    ,    ~          >    ]    [    !    ?
                       \ on Spc
```

### NAV (hold Bspc)

```
⌘Tab   PgU  Back Up   Fwd  Lock       Ldr  SelW Rep  ARep SentCase Rec
Del    PgD  Lt   Dn   Rt   ⌥⌫         ⇧    ⌘    ⌥    ⌃    Play
⌘`     ←w   Home Word End  w→         Prev Vol- Mute Vol+ Next Play
              Esc  Tab  Spc^✦
```

- ⌘Tab keeps Cmd held, so tapping it again cycles through apps. Arrows and
  ⇧ work while it's open. Cmd is released when you let go of the Bspc thumb
  (even if NAV is locked) or press any other key.
- ←w and w→ send Ctrl+Opt+B/F (backward/forward word).
- SelW selects the word under the cursor; press it again to extend by a word.
  Word (bottom row) selects just the current word.
- For rift's Hyper/Meh+arrow bindings, hold Space (Hyper) or Tab (Meh)
  first, then hold Bspc for NAV.
- Dynamic macro: tap Rec, type the sequence, tap Rec again to stop; Play
  replays it. It's lost on unplug. While recording, the underglow pulses red,
  Rec pulses on NAV and the right OLED shows `REC`.
- Keep a right-hand mod held while the left hand navigates: ⌥+arrows jumps by
  word, ⇧ selects.

### MOUSE (hold Num and Sym, in either order)

```
Lock   W↑   Btn  M↑   Dbl  Fast       RGB  F7   F8   F9   F10  Boot
       W↓   M←   M↓   M→   Slow       Fx   F4   F5   F6   F11  →Graphite
       Rel  Hold Sel1 Sel2 Sel3       Pal  F1   F2   F3   F12  →Qwerty
              Right  .  Left          AutoCorrect . Reboot
```

Lock the layer (top-left) to free the thumbs for clicking.

## OLED

Each half draws its own hand of the current layer:

- Header: the layer name, then the mod line (⌃ ⌥ ⌘ ⇧, plus ✦ or ◇ for
  Hyper/Meh). Each mod lights while it's held or one-shot.
- Grid: on QWERTY/Graphite, keys with a hold action show the mod glyph in
  place of their letter; other keys show the letter. Keys you're holding are
  inverted.
- Thumb row: the tap glyph, with the hold layer or mod underneath. Magic is
  the wand.
- Footer:
  - Left half: Caps Word, layer lock, autocorrect and sentence case, shown
    only while they're on.
  - Right half: WPM.
  - Both halves: short hints for the current layer.

## RGB

**Base layer:** the PaletteFx Reactive animation runs under a fixed mod map.
- **Keys with a hold** show their mod colour: Ctrl red, Opt green, Cmd blue,
  Shift yellow, Hyper/Meh purple.
  - 40% normally.
  - Full brightness on the key you're holding once it has turned into the mod;
    a key pressed only briefly stays dim.
  - 60% on the other keys bound to an active mod.
- **Num, Sym and Nav thumbs** show their layer's colour.
- **One-shot mods** (pinky Ctrl/Shift, the corner Cmd key) pulse while armed.
- **Shift keys** pulse when sentence case is about to capitalise.
- **Caps Word** lights the letters white.
- **The Magic thumb** turns white when Magic has a completion for what you
  just typed, and stays blue when it would only repeat.

**Other layers:** only the keys bound on the layer light up, in its colour (NUM
orange, SYM magenta, NAV white, MOUSE cyan). Plain mods on NAV use their mod
colours. Boot and reboot keys are red, and the lock key pulses white while the
layer is locked.

**Leader:** after Leader, only the keys that continue a valid sequence light up
(white). The sequence times out after 2 seconds.

**Underglow**, in priority order:
1. A break reminder. After 25 minutes of typing without a 2-minute pause, it
   breathes amber and turns red over the next 10 minutes. The right OLED shows
   `TAKE BREAK`.
2. White while Caps Word is on.
3. The layer colour, breathing while the layer is locked.
4. On the base layer, the animation.

**Controls on MOUSE:** RGB on/off, next PaletteFx effect, next palette.

## Changes from the moonlander

- Meh and Hyper moved from G/H and B/N to Tab and Space, so G, H, B and N
  are plain letters.
- Cmd moved off the Space thumb onto the right outer thumb (Magic hold),
  plus F/J (QWERTY) or S/H (Graphite).
- NAV moved to the right Bspc thumb. The arrows stay under the left hand.
- Once Hyper or Meh is active, a home-row key held long enough to become a mod
  types its letter instead, so a slow `✦+F` never picks up an extra Cmd.
- Leader, select word, Rep, Alt-Rep and the sentence-case toggle moved to the
  right hand of NAV. The number row moved to NUM, and F-keys to MOUSE.
- Karabiner's Space/Tab rules only apply to the built-in keyboard, so they
  don't act on the Corne's keys a second time.
