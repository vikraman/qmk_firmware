# vikraman's Kyria rev1

Port of my ZSA Moonlander layout (same layer numbers, home row mods, thumbs
and tap dances), squeezed onto the stock Elite-C (ATmega32U4, 28KB).

Each OLED draws a live map of its own half for the active layer. On
QWERTY the keycaps already carry the letters, so plain keys are blank and
only holds show: Ctl Alt Cmd Meh on the home row, Sft Hyp below, the
thumb holds (Nav, Num, Sym, Mse, Cmd) under each thumb's tap. Other
layers show every key they define (Graphite shows its letters, since the
caps are QWERTY); shortcuts are named (App = Cmd-Tab, Bck/Fwd = Cmd-[/],
Win = Cmd-`, ->Gr / ->Qw switch layout). Keys that do something are
checkerboarded, blank keys stay dark, and held keys invert, so you see
where your fingers landed. The left header is the layer name, the right
header is Ctl Alt Cmd Sft, each inverted while held (home row mods and
one-shots included). Line 5 on the master half has caps word, layer lock
and bsp NN%, the backspace share of the last ~250-500 presses.
On QWERTY and Graphite the right half also shows how to reach each
layer: Nav=Esc Num=Tab above the grid, Sym=Ent Mse=ARp below it.

    qmk config user.keyboard=splitkb/kyria/rev1 user.keymap=vikraman
    qmk flash

Flash each half on its own (TRRS out): plug it in while holding its top
outer key (Tab on the left, \ on the right) to enter the bootloader, or
press the PCB reset button. With the left half plugged in, Mouse +
top-right key is QK_BOOT. The USB half is always treated as the left, so
use the left half for typing.

## Layers

```
0 QWERTY (default; ->Graphite on the Mouse layer)
Tab/Sym   Q    W    E    R    T                      Y    U    I    O    P    \
1shCtl    A   S^c  D^a  F^g  G^m                    H^m  J^g  K^a  L^c   ;    '
1shSft    Z    X    C   V^s  B^h                     N^h  M^s   ,    .    /  1shSft
     Click  Esc/Nav  Spc/Cmd [Tab/Num][Magic]   [SelW][Bspc] Ent/Sym ARep/Ms  RgtClk
     (encoder)                \_ 2u thumbs, fused with the inner row _/       (encoder)

1 GRAPHITE
     Q L D W B / N R T S G / Z X M C V        J F O U ; / Y H E I A / K P , . /

2 NUM      % - + $ &   = 7 8 9 ^      thumbs: \ on Spc, 0 on Bspc, 1 on Ent
           ! : . , |   £ 1 2 3 _
           ^ / * # ~   @ 4 5 6 ?

3 SYM      $ ! " & #   = } { ^ ;      ` on outer home, \ and / on left thumbs
           | < - > =   < ) ( ~ _
           ^ ; . , ~   > ] [ ! ?

4 NAV      G-Tab PgU G-[ Up  G-] Lock
           C-Alt PgD Lft Dn  Rgt Del
           G-`    .  Hom Wrd End Ent   encoder clicks: mute / play,
                                         0 on Bspc, 1 on Ent as moonlander

5 MOUSE    orbital mouse on the left, media + F1-F12 on the right,
           ->Graphite / ->Qwerty on the right outer column,
           eeclr / reboot on left thumbs, encoders scroll
```

## Dropped vs moonlander (flash)

autocorrect, sentence case, select word (thumb is Alt-Shift-Right),
super leader, RGB. Magic rules live in flash (`magic.c`) since ram is
2.5KB.

Thumbs: the inner bottom-row keys and the two inner thumb keys are fused
into two vertical 2u keys per hand; both matrix positions get the same
keycode. Encoders sit in the outermost thumb slot; clicks are left click
(orbital selected button) and right click (two-finger click). Rep is gone (Magic falls back
to repeat), caps word is double-tap Ctrl. Turning moves the cursor: left
encoder horizontally, right vertically, 2 px per detent ramping to 64 px
when spun fast. Hold the left click while turning to drag. With Mouse held
they scroll; with Nav held, left is volume and right is page up/down, and
the clicks are mute and play/pause.
