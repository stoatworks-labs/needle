# Needle user guide

Needle is four audio meters for [Resolume](https://resolume.com) Arena and Avenue, as an FFGL
source: a VU, a BBC-style peak programme meter, an LED bargraph and a magic eye, drawn live at the
output's own raster and moving with the ballistics their standards actually specify. From v0.2.0
there's a fifth Type, a 1980s VFD spectrum analyser.

You don't get to choose how the needle moves. A VU's damping and natural frequency are solved in
code from the two figures ANSI C16.5 gives, a PPM's time constants from IEC 60268-10's, and
nothing was tuned until it looked right.

![A stereo pair of VU meters, needles just into the red](hero.png)

*A stereo pair just past 0 VU, rendered by the plugin's own offline harness (`ndtest`) rather
than captured from Resolume.*

> **Photosensitivity warning:** on the VFD, a **Shutter** above 0 makes a dark band roll through
> the display, measured at up to **30 flashes a second** in part of the frame. Shutter 0, the
> default, measured 2 a second or under. See [Shutter and flashing](#shutter-and-flashing).
>
> **Before you rely on this:** it's at **v0.2.1**, and still early days. The ballistics are
> measured rather than taken on trust, against the engine itself rather than pixels: a step to
> 0 VU reaches 99 % in **300.000 ms** and overshoots by **1.2500 %** (the standard allows
> 300 ± 5 ms and 1.0–1.5 %); a PPM falls 20 dB in **2.800000 s**; the bargraph's ten thresholds,
> recovered by bisecting on the input, are **3.000000 dB** apart; and the same half second of
> signal reads identically at 24, 30, 50, 60 and 144 fps. All 35 controls are confirmed to change
> the picture.
>
> Those figures come from the offline harness driving the real plugin class. In Resolume, v0.2.1
> has been in Arena 7.29 on a Mac, driven over Arena's REST API: its six presets are listed in
> Resolume's preset menu and recall exactly. Its fixes to the clock, transparency and drawing
> state are checked in the harness, not yet with Resolume's audio driving the meters. v0.2.0
> had one session in Arena 7.29.0 on a Mac, also over REST. It loaded, and the
> meters moved to Resolume's own demo loop, but low: the VU reached about −20 VU at the default
> settings. The VFD stayed dark, as designed, because no device was chosen. Before that, the only
> real audio it had in a host was on a user's Resolume rig running v0.1.1 (needle#1). Resolume hands a
> plugin a 64-bin spectrum. It has since been measured (Arena 7.29): the bins are magnitudes, a
> full-scale tone reads about 30 dB low on the meters, and noise reads about 6 dB higher than a tone
> of the same level, so on Resolume's spectrum the calibration is nominal and depends on the
> programme. **From v0.3.0 the four meters can read an audio input
> directly instead** (**Audio Input**), which is a real level; that path has passed the offline
> checks and one session in Resolume Arena 7.29 on macOS on a loopback device (2026-12-04); it has not been run on an audio interface, a microphone or Windows. In Resolume Arena 7.27.1 on software rendering, v0.2.1 passes the fleet's Arena gate: it loads, draws and stays up, 21 controls change the picture (3 once the control they depend on is set: the back colour needs Background above 0), and all 6 presets are listed and recall exactly. Its five audio controls need a sound input the virtual machine doesn't have.
> Before that, on Windows, the v0.2.0 release
> loaded, registered as a source and drew its meters in Resolume Arena 7.27.1, with every control
> Arena lists matching what the plugin declares. That was on software rendering, on a machine
> with no sound device, so the audio path hasn't been heard there either. The VFD ran there too,
> dark with its amber lamp because there was no device to choose, and none of its controls upset
> Arena. Try it on a spare layer before you
> put it in a show.
>
> This codebase was created with AI assistance, directed and reviewed by a human author.

---

## Installing

Drop the plugin into Resolume's FFGL folder and restart Resolume. Sources go in the same folder as
effects:

```
macOS    ~/Documents/Resolume Arena/Extra Effects/
Windows  %USERPROFILE%\Documents\Resolume Arena\Extra Effects\
```

Avenue uses the same layout under its own folder name. **SW Needle** then shows up among the
**Sources** rather than the effects.

The download is a universal macOS `.dmg` or `.zip` (Apple Silicon and Intel) and a Windows x64
installer or `.zip`. The macOS build is Developer ID-signed and notarised, so it just loads.
The Windows build isn't code-signed; plugin files aren't gated the way `.exe` files are, so only
the installer trips SmartScreen, once: **More info** → **Run anyway**.

---

## Start here

Needle reads one thing from Resolume, and only one: the **Audio** input at the bottom of its panel,
a spectrum of 64 bins that the host fills once per frame. There's no other way for audio to reach
an FFGL plugin: no level, no peak, no samples. In the other Stoatworks plugins that declare the
same input, Resolume draws it as its own audio-source picker (Local, Composition or External);
I haven't seen needle's panel in Resolume yet, so check it shows up the same way. Point it at whatever
Resolume is hearing: the composition's audio, or an external input from the desk.

Needle's level is the **RMS over all 64 bins**: the square root of the mean of the squared bins,
which is what the FFGL SDK's own audio helper calls the volume. By Parseval's theorem that
follows the signal's power however the bins happen to be laid out in frequency, so the meter
doesn't depend on Resolume's bins being linear, logarithmic or anything else.

At the defaults you get **one VU meter** on a cream face, 62 % of the short side of the frame tall,
in the middle, over transparency. With nothing arriving the pointer rests at the left stop, and the
log says `no audio on this layer -- every FFT bin is zero`. Play something and it swings up.

**Then calibrate it.** Play programme at the level you want to call zero, or a line-up tone, and
move **Reference Level** until the pointer sits on 0 VU. That one step matters more than any other,
because Resolume's spectrum reads a tone about 30 dB low and music somewhere above that (see
[Known limits](#known-limits)). Or choose a device in
**Audio Input**: then a tone at Reference Level reads 0 with nothing to calibrate.

> **Changed in v0.1.2 ([needle#1](https://github.com/stoatworks-labs/needle/issues/1)).** Up to
> v0.1.1 the level was the square root of the *sum* of the bins, which reads **18 dB higher** than
> the RMS it is now, and on a real Resolume rig the needle sat off the end of the scale until
> Reference Level was at its 0 dBFS stop. If you saved a composition with Reference Level or
> Sensitivity moved to stop that, it'll now read about 18 dB low: put Reference Level back towards −18 dBFS (or
> Sensitivity back up by 18 dB) and recalibrate.

---

## Presets

From v0.2.1, **Resolume's own preset menu** for the source, the dropdown at the top of its panel,
carries six presets:

- **Studio VU**: a cream VU face with a warm lamp.
- **Broadcast PPM**: a black BBC-style PPM with a white pointer.
- **LED Bargraph**: a stereo pair of LED bars.
- **Magic Eye**: a 6U5 tuning eye on black.
- **VFD Display**: the fluorescent spectrum display on black. It listens to an audio device, so
  pick one in **Audio Input** before it shows anything (see
  [The VFD spectrum analyser](#the-vfd-spectrum-analyser-new-in-v020)).
- **Worn VU**: an aged, yellowed face with heavy **Wear**, which also stiffens the pointer's pivot.

Needle writes these into `Documents/Resolume Arena/Presets/Sources/SW Needle/` the first time
Resolume loads it, before Resolume reads that folder, so they're there on the first launch with no
installer. They're ordinary Resolume presets. Needle only ever replaces one it wrote and you
haven't touched: edit one and your version stays, delete one and it stays gone. Delete the whole
`SW Needle` folder to get them all back. To stop Needle writing anything there, set the
environment variable `STOATWORKS_ARENA_PRESETS=off`.

What a preset leaves alone:

- **Your calibration and your layout**: Reference Level, Sensitivity and Bin Law, Size, Position X
  and Y, Rotation, Mix, and the Audio input.
- **What a VU at its defaults hides.** Resolume only lists the controls the meter in use shows, so
  the presets were made from a VU and can't set Rise, Fall, Overshoot, Peak Hold, Hold Decay,
  Persistence, or the VFD's Bands, Multiplex Rate, Shutter, Audio Input and Status Lamp. Those stay
  as you set them. Every meter preset turns **Standard** on, so Rise, Fall and Overshoot don't act
  anyway; Peak Hold and Hold Decay still do on LED Bargraph, and Persistence on Magic Eye.
- **VFD Display** sets only Type and the black background, and leaves the meters' Look controls
  as they were.

The VU and PPM presets are Mono because a Stereo Pair of dials at the default Size is wider than a
16:9 frame; make the Size smaller before you switch Count to Stereo Pair.

---

## The Meter group

**Type** — which instrument: **VU**, **PPM**, **Bargraph** or **Magic Eye**. Each is described in
[The four instruments](#the-four-instruments). About a third of the controls below only act on one
or two of them; each says which.

**Count** — **Mono** or **Stereo Pair**. A pair is two identical instruments side by side that move
together as one panel when you rotate or move them. On Resolume's spectrum (**Audio Input** on
None) **both read the same audio**: FFGL gives a plugin one spectrum, of the programme, so left
and right always agree. With a device chosen in **Audio Input** they are the device's left and
right channels (its first two; a one-channel device shows on both).

**Reference Level** — the digital level the meter calls zero, from −40 dBFS to 0 dBFS. The default
is **−18 dBFS**, EBU R68's alignment level, and close enough to SMPTE's −20 that you can find
either. Zero means 0 VU on the VU, mark 4 on the PPM, the top LED on the bargraph and the point the
magic eye shuts. Lower the reference and the meter reads higher. On an audio input, dBFS is the usual
one: a sine that just reaches full scale is 0 dBFS. On Resolume's spectrum it is the FFGL SDK's
footing: every bin at 1.0 is 0 dBFS, so at the default the needle sits on 0 VU when the SDK's
volume is −18 dB. With Sensitivity as well, 0 VU can be put anywhere from −52 dB to +12 dB.

**Sensitivity** — a trim of ±12 dB on the input, 0 dB at the middle. It's there because
Resolume's spectrum has no fixed calibration: Reference Level says what zero means, Sensitivity
puts the programme where it should sit against it. On an audio input, leave it at the middle.

**Bin Law** — how Resolume's spectrum is read: **Magnitude** (the default) or **Power**. Resolume
sends magnitudes (measured on Arena 7.29), so leave it on Magnitude there; Power is for a host that
sends power. Magnitude takes the square root of the mean of the squared bins; Power takes the
square root of the plain mean. **To tell which is right on another host**, change a tone by exactly
10 dB at the source and watch the meter: with the right law it moves 10 dB; with the wrong one it
moves 5 dB or 20 dB. Don't reach for Power to cure a needle that pins: on bins below 1.0 it reads
*higher* than Magnitude. Bin Law is hidden while **Audio Input** names a device, which has no bins.

**Audio Input** and **Rescan Inputs** (the Input group, at the bottom of the panel, below About) —
where the level comes from. **None (host FFT)**, the default, is Resolume's spectrum for the layer.
**System default** or a device by name makes the meter read that device's samples instead:

- the **VU** and the **magic eye** read a rectified average, as a real VU's rectifier does, set so a
  sine reads its own level. Noise and music read about 1 dB under a true-RMS meter, as on the real
  instrument;
- the **PPM** and the **bargraph** read the sample peak, and their own rise and fall-back follow;
- a tone at Reference Level reads 0 on every instrument, whatever the programme's spectrum;
- a **Stereo Pair** is the device's left and right.

On a meter the menu holds only None and System default until you press **Rescan Inputs**, which
lists your devices: until you ask, Needle never touches your audio hardware, not even to list it.
A composition remembers a device by its name. If the device isn't there, is still opening or is
refused, **the meter rests at the bottom**; it does not quietly go back to Resolume's spectrum,
whose levels are a different thing. Choose None to go back. The first time a device is opened,
macOS should ask whether Resolume may use the microphone.

This reads a device, not the layer: what a clip plays inside Resolume reaches the meter only if
you route it to an input (a loopback device, or a cable). **It has passed Needle's offline checks
and one session in Resolume Arena 7.29 on macOS, on a loopback device. It has not been run on an
audio interface or a microphone, or on Windows.**

---

## The Ballistics group

**Only the controls that can reach the picture are shown.** Rise and Fall appear when Standard is
off; Overshoot when Standard is off on the VU or the magic eye; Peak Hold and Hold Decay on the
bargraph. A hidden control keeps its value, and is used again the moment it reappears. (Before
needle#1 all five were always there, and on the default VU with Standard on not one of them did
anything.)

**Standard** — on by default. **On**, every ballistic constant comes from the specification, and
Rise, Fall and Overshoot aren't consulted at all. They're out of the model, not just overridden,
which is why they're hidden. **Off** ("Free"), those three are yours. The result then isn't a
movement any more, on purpose: a rise that differs from a fall is a switched system, and no mass
on a spring does that. It's there because a meter that looks good on a beat is a perfectly
reasonable thing to want. (Standard sat in the Meter group until needle#1; saved compositions keep
its value.)

**Rise** — how long a rising step takes to reach 99 % of where it is going, 20 ms to 2 s. The
default is **300 ms**, ANSI C16.5's figure, so on the VU and the eye, Free and Standard rise alike.
On the PPM and the bargraph it sets the same 99 % time for the detector, and 300 ms there is far
slower than the standard PPM, whose integration time constant is 3.16 ms.

**Fall** — how long a fall takes, measured the way each instrument's own standard measures it:
the time to 99 % of a falling step on the VU and the eye, the time to fall 20 dB on the PPM and the
bargraph. 50 ms to 20 s; the default is **2.8 s**, IEC 60268-10 type II's figure, so the PPM falls
the same on both settings. A standard VU falls as fast as it rises, so in Free the VU and the eye
fall much more slowly at this default than they do on Standard.

**Overshoot** — how far the VU and the eye swing past their target before settling back, 0.1 % to
50 %, and the default is the standard's **1.25 %**. It sets the movement's damping, and it does
nothing on the PPM or bargraph, whose detector isn't a movement. The bottom of the range isn't
zero, on purpose: zero is critical damping, and 0.1 % already looks the same. A step in the faster
of the two directions (a rise, when Rise is shorter than Fall) overshoots by exactly this; a step
in the slower direction is braked by the faster spring and overshoots by less, never more. So a
needle never coasts past its programme. (Up to v0.1.1 it did: in Free at the defaults a step to
0 VU overshot by 11.6 %, and with a long Fall the needle read well above anything in the
programme.)

**Peak Hold** — how long the bargraph's hold bar sits at a peak, 0 to 10 s; the default is 1.5 s.
**At zero there's no bar at all.** Bargraph only, and shown only there.

**Hold Decay** — how fast the hold bar comes down once its hold has run out, 0 to 48 dB a second;
the default is 12 dB/s. Bargraph only, and shown only there.

---

## The Look group

**Face Red / Green / Blue** — the instrument's face, a warm cream by default. On the magic eye it
colours the bezel the tube sits in; the tube's green is fixed, because it's the phosphor.

**Needle Red / Green / Blue** — the pointer and the scale's ink, near-black by default. On the
bargraph it tints the unlit LEDs. **It does nothing on the magic eye**, which has no needle.

**Scale Style** — how much of a dial's scale is drawn, on the VU and the PPM:

| Scale Style | Draws |
|---|---|
| **Full** | The arc, the marks, the numbers and the instrument's name. |
| **Marks Only** | The arc and the marks, no text. |
| **Plain** | The arc alone, with the VU's red band. |
| **None** | The face and the pointer only. |

**Lamp** — a warm bulb behind the face, brightest above the middle, lifting the black of the needle
the way a real one does. 0.35 by default. From v0.2.1 its glow reaches the edge of the face over a
transparent background, where it used to fade to a dark rim.

**Glass** — a single reflection streak across the top left, the way a curved cover catches a room.
0.25 by default; 0 is no glass.

**Wear** — an old meter. It's the one Look control that isn't purely cosmetic. It dirties the
face and dims the LEDs and phosphor, and **it puts dry friction in the pivot** of the VU and the
eye. Friction isn't more damping: a damped movement is slower but still arrives, while a worn one
stops dead somewhere short, inside a dead band, and at a different place depending on which way
it came. That's why people tap a tired meter. At Wear 1 the band is 3 % of full scale either side,
and the pointer is measured to stop **2.0 % of full scale** short of its target, both ways. At
Wear 0, the default, the movement is **bit-identical** to a clean one, and that's where the ANSI
figures above are measured. The PPM and bargraph aren't stuck by it, because their detector has
no pivot to stick.

**Persistence** — how long the magic eye's phosphor keeps glowing after the shadow has moved, 0 to
500 ms, 60 ms by default. It smears the shadow's edge when the level moves quickly. Magic Eye only,
and shown only there.

---

## The Layout group

**Size** — the instrument's height, from 15 % of the frame's short side up to all of it. The
default is 62 %. A VU or PPM window is 1.55 times as wide as it is tall, a bargraph a narrow column,
and a magic eye square.

**Position X** and **Position Y** — where it sits, centred at 0.5. Each reaches half the short side
of the frame either way from the centre; a higher Position Y moves it down.

**Rotation** — −180° to +180°, 0 at the middle of the slider. A stereo pair turns as one panel
rather than orbiting the centre. The scale numbers are pixel-exact only at 0°; at any other angle
they're resampled and pick up ragged edges.

**Background** — how opaque the colour behind the instrument is. The default is 0, fully
transparent, so the meter sits over whatever is below it in the composition. The instrument's own
face is always opaque.

**Back Red / Green / Blue** — that background's colour, near-black by default. It only shows with
Background above 0.

**Mix** — fades the whole output, background and all, towards transparent. 1 by default.

> **Changed in v0.2.1.** Resolume reads a source's picture as straight alpha, and up to v0.2.0
> Needle sent it premultiplied, so everything see-through came out too dark: at Mix 0.5 a meter
> showed a quarter of its light, and a part-transparent background lost its colour. Mix 0.5 now
> shows half, and a background at 0.5 is its own colour at half opacity.

---

## The four instruments

**VU** — ANSI C16.5, also published as IEC 60268-17. A d'Arsonval movement is a mass on a spring
with viscous damping, which has just two free parameters, and the standard makes just two
statements: 99 % of a step to 0 VU in 300 ms, and an overshoot of 1.0 % to 1.5 %. Needle designs to
the middle of that band and solves for the rest, giving a damping ratio of **0.812716986** and a
natural frequency of **13.5119 rad/s (2.1505 Hz)**. The scale runs from −20 to +3 VU, with a red
band from 0 up. **0 VU sits at 71 % of the arc, not in the middle**, because a VU scale is linear in
voltage: 1/10^(3/20) is 0.708. The needle overshoots a kick by 1.25 % and settles back because
that's what the standard asks for. Driven past +3 VU it rests on its **stop**, a hair past the end of
the scale, and comes off it as soon as the level drops.

![A BBC-style PPM on a black face, pointer at mark 5](ppm.png)

**PPM** — IEC 60268-10 type II, the BBC peak programme meter. Seven marks, numbered 1 to 7 and 4 dB
apart, with mark 4 at the reference, and **no red band**: a PPM says where the peak is and leaves
the judgement to you. The scale is linear in decibels, so the marks are evenly spaced. The fall-back
is 20 dB in 2.8 s, which is a time constant of **1.2160 s**, because an exponential decay in
amplitude is a straight line in decibels. The integration is set so a 5 ms burst reads 2 dB below
the same tone held, a time constant of **3.16 ms**. The ballistics are the standard's; the
detector isn't (see [Known limits](#known-limits)).

![A ten-step LED bargraph with a hold bar](bargraph.png)

**Bargraph** — the LM3915's ladder: ten LEDs, **3 dB a step**. The top LED lights at the reference
and is red, the two below it (3 and 6 dB of headroom) are amber, and the rest are green; the bottom
one lights at −27 dB. The colours are fixed by the thresholds, not by a setting. It shares the PPM's
detector, because an LED meter and a moving-coil PPM off the same rectifier differ in the display,
not the detector. The hold bar is the part nobody standardised, which is why Peak Hold and Hold
Decay are yours on both settings of Standard.

![A magic eye, shadow part closed](eye.png)

**Magic Eye** — a 6U5 tuning indicator. A green fluorescent target with a shadow that is **100°**
wide with no signal, closing as the level rises across a 40 dB range and **shutting at the
reference level**. Past that, the two wings sweep through each other and the overlap burns
brighter (15° of overlap at +6 dB), which is what anyone who has used one actually watches for.
The target warms up from cold over the first few seconds, as a heater does. Only the 100° is a
published figure; the mapping from level to angle, the warm-up, the persistence and the wear are
this plugin's own model. Nothing specifies a magic eye's movement either, so on Standard it
borrows the VU's.

---

## The VFD spectrum analyser (new in v0.2.0)

![A VFD spectrum display: 31 blue-green columns with peak dots](vfd.png)

*31 third-octave columns on programme, rendered by `ndtest`.*

The fifth **Type** is a 1980s hi-fi spectrum display: a vacuum fluorescent tube with a column of
segments per band, lit one column at a time by a multiplexed scan and seen through the filament
wires that cross the glass. It has been in Resolume (Arena 7.29.0 on a Mac) only with no device
chosen, so the description of a lit display below comes from the offline harness.

**It listens to an audio device, not to Resolume.** Resolume's 64-bin spectrum can't make a
third-octave display (nobody knows what the bins are, and a 64-bin linear spectrum has no bin
inside the low bands), so the VFD analyses audio itself, through the Stoatworks earshot library,
from the device you pick in **Audio Input**. Until you pick one the display is dark and the status
lamp is amber, even with music playing in Resolume: in Arena on a Mac, with Resolume's demo loop
reaching the layer, it stayed dark and amber, as designed. Nothing is listed or opened until you switch Type to VFD, choose a device, or press
**Rescan Inputs**: a meter on **Audio Input** = None never touches your audio hardware. The first time a device is opened, macOS should ask
whether Resolume may use the microphone (the plugin runs inside Resolume, so the prompt names
Resolume); that hasn't been tried yet.

What you see:

- **31 Thirds** (20 Hz to 20 kHz, IEC 61260 class 1 bands) or **10 Octaves** (31.5 Hz to 16 kHz,
  each the power sum of three thirds), chosen by **Bands**. At a 44.1 kHz device the 20 kHz column
  stays dark: that band doesn't fit below Nyquist.
- **12 segments, 3 dB apart.** The top one lights 3 dB under **Reference Level**, the bottom one
  36 dB under it; **Sensitivity** trims as on the meters.
- **A peak dot** per column that stays **Peak Hold** seconds after the bar drops away from it, then
  falls at **Hold Decay**. Peak Hold at zero draws no dots.
- **The phosphor** is the standard VFD blue-green, ZnO:Zn, as close as sRGB can show it.
- **Filament wires**: four horizontal lines across the lit segments, 37.5 µm thick, so they are
  faint because they are thin.
- **A status lamp** at the top right (**Status Lamp** turns it off): green while the device
  delivers, red when it's open but silent, blinking red when the chosen device is missing, amber
  when no device is chosen.

The controls the VFD adds, shown only when Type is VFD:

- **Bands**: 31 Thirds or 10 Octaves.
- **Audio Input**: None (host FFT), System default, then up to fourteen devices by name. A
  composition remembers the device by its name, so it comes back even if the machine lists its
  devices in another order. **Rescan Inputs** lists the devices again (for a device
  plugged in after you chose VFD). The four meters read the same device (above), so it stays
  open when you switch Type to one of them and closes when you choose None.
- **Multiplex Rate** (50–500 Hz, default 100 Hz) and **Shutter**: the tube lights one column at a
  time, very fast. To the eye that's invisible, so at Shutter 0 (the eye) Multiplex Rate changes
  nothing on screen, by design. Turn Shutter up and you see the display as a camera with a rolling
  shutter would, from 1/24 s to 1/8000 s: a short shutter catches diagonal slices of the scan, and a
  shutter that's a whole number of scans long shows the steady picture again. Read the next
  section before you raise Shutter.
- **Status Lamp**: Off or On.

On the VFD, Count, Bin Law, the ballistics and the Look group are hidden, because the VFD reads
none of them; Reference Level, Sensitivity, Peak Hold, Hold Decay and the Layout group still apply.
The VFD's own controls (the VFD group) and the Input group sit at the bottom of the panel, below
the About group. Bands, Multiplex Rate, Shutter and Status Lamp are shown only on the VFD.

### Shutter and flashing

**With Shutter above 0 the VFD flashes, fast.** The camera's exposure beats against the tube's
scan, so a dark band rolls through the display several times a second. Rendered at 60 fps and
measured with a flash checker (a change of a tenth of white, in each third of the frame), the worst
part of the frame flashed:

| Shutter | Multiplex Rate | Flashes a second |
| --- | --- | --- |
| 0 (the eye, the default) | any | 2 or under |
| 1/60 s | 50 Hz | 10.5 |
| 1/60 s | 100 Hz (the default), 500 Hz | 2.5, 1.5 |
| 1/125 s | 50, 70, 100 Hz | 10.5, 10.5, 19 |
| 1/250 s or 1/500 s | 100 Hz | 20 |
| 1/250 s or 1/500 s | 150 Hz | 30 |
| 1/125 s to 1/500 s | 200 Hz | under 1 |
| 1/1000 s and shorter | 50, 100, 500 Hz | 1 or under |

Those were measured at Size 1 and Sensitivity 1. At the default Size, two settings still reached
10 a second: 1/125 s at 50 Hz, and 1/250 s at 100 Hz. The whole frame never crossed three a
second; the band covers part of the display at a time.

Broadcast guidance (Ofcom, ITU-R BT.1702) treats more than three flashes a second as potentially
harmful to people with photosensitive epilepsy. **Leave Shutter at 0 for anything an audience will
see**, or check your output with a flash analyser first. The rate also depends on your
composition's frame rate, so a setting that's steady at one frame rate may flash at another.

The pattern of segment rows and filament wires peaked at 21.6 % of the frame and never covered more
than a quarter of it for any second. A quarter of the screen is where the same guidance's
striped-pattern rule starts.

---

## How it works

Once per frame Needle takes a level and applies Reference Level and Sensitivity once. On
**Audio Input** = None the level is the RMS over every bin of Resolume's 64-bin spectrum (read
through Bin Law). On a device it is taken from the samples that arrived since the last frame,
each counted exactly once: their rectified average for the VU and the eye, their peak for the PPM
and the bargraph. That level drives four instruments at once, whatever Type shows: the VU
movement, the PPM detector the bargraph shares with it, the bargraph's hold, and the eye.

Those instruments are integrated at **4800 steps a second**, not once per frame. A frame is a
twentieth to a seventh of the 300 ms the VU standard specifies, which is far too coarse to meet it
and would make the answer depend on the frame rate. 4800 divides 24, 30, 48, 60, 120 and 240
exactly, and half a second of the same signal reads **0.712908590** at 24, 30, 50, 60 and 144 fps,
with a spread of exactly zero.

**Frame one takes no steps.** A clip triggered 40 seconds into a composition is handed a clock that
reads 40; Needle adopts that as its origin rather than integrating 40 seconds before anybody has
seen a frame. Such a clip reaches 99 % in **300.24 ms**, the same to 2.5 µs as one triggered at zero.
The meters start at rest and swing up, as a meter does. A frame longer than a quarter of a second
(a stall, a seek, a scrub) is treated as a quarter of a second.

**Resolume's clock counts in milliseconds**, from a large number (88,113,550 a minute after Arena
was launched on a Mac), and Needle works out the unit for itself over its first few frames, on its
own clock until then. Up to v0.2.0 the frame where it settled the unit took a quarter of a second
in one step, so a few frames after you loaded Needle or triggered its clip the meters jumped most
of the way at once: the VU was 99 % up in 67 ms. From v0.2.1 it carries on from where its own clock
had got to, and through the same clock the VU takes its full **300.24 ms**. That's measured in the
offline harness, which plays Resolume's clock to the plugin (`ndtest --hostclock`); it hasn't yet
been watched in Resolume with audio driving the meter.

The CPU works out every position; the shader only draws.

---

## Performance

`ndtest --bench` measures **under 0.03 ms a frame at every raster from 720p to 4K** on Apple
Silicon, which is under a fifth of one per cent of a 60 fps frame. That's as precise as the measurement
gets: one pass is so cheap that the number is dominated by scheduling, and back-to-back passes at
4K have ranged from 0.020 to 0.077 ms. The VFD costs more: about **0.6 ms a frame** at 720p
and 1080p, 3.6 % of a 60 fps frame. That is almost all the audio analysis, not the drawing.
Nothing has been timed on Windows or inside Resolume.

---

## Known limits

- **Two sessions in Resolume on macOS**, both driven over REST: v0.2.0 in Arena 7.29.0, and
  v0.2.1's presets in Arena 7.29. Real audio in a host: v0.2.0's demo loop, and a user's Resolume
  rig running v0.1.1 (needle#1); Resolume's audio hasn't driven v0.2.1's meters. How the controls
  look in Resolume's inspector hasn't been looked at.
- **On Resolume's own demo loops the meters read low** at the default settings: the VU near
  −20 VU, the PPM on its stop. Raise Sensitivity or lower Reference Level.
- **On Resolume's spectrum the calibration is nominal, and it depends on the programme.**
  Measured on Arena 7.29: a full-scale tone reads about 30 dB low (one bin of 0.26), and each bin
  adds up the magnitudes inside it, so noise and music read about 6 dB higher than a tone of the
  same level (that figure is computed from the measured bins, not measured itself). Reference
  Level and Sensitivity put the needle where your programme sits; no setting is right for a tone
  and for music at once. An audio input has neither problem.
- **On Resolume's spectrum it isn't a peak meter, and can't be.** A magnitude spectrum has no
  phase, so the peak inside the block can't be got back. The PPM and bargraph are driven by a
  block RMS: on a sine that reads 3.01 dB below a real PPM, and on peakier material (drums,
  speech, anything clipped) further below by that material's crest factor. A transient shorter
  than Resolume's 43 ms block is already averaged before Needle sees it.
- **On an audio input the peak is a sample peak, held for one frame.** Not a true (inter-sample)
  peak; and because the level is taken once a frame, an isolated click a few milliseconds long is
  shown to the PPM for a whole frame and reads higher than the standard's burst table says (up to
  the click's own peak). Steady programme, and anything longer than a frame, is unaffected.
- **The audio input has been in Resolume once, on a loopback device.** In Arena 7.29 on macOS
  (2026-12-04), fed generated signals through a virtual loopback device, a 1 kHz tone at Reference
  Level sat on 0 on the VU and on 4 on the PPM, a tone 3 dB under sat on -3, noise read where a
  rectifier puts it, and a tone on the left alone moved only the left meter. The readings were
  taken by eye from Arena's monitor. An audio interface, a microphone, the microphone prompt,
  Windows, and the look of the menu on the panel after Rescan Inputs are untried.
- **A stereo pair on Resolume's spectrum is two instruments on one spectrum.** Both read the
  programme. On an audio input they are left and right.
- **Three quoted figures come from background knowledge and were not checked against a
  document**: the PPM's 2 dB for a 5 ms burst, the BBC PPM's seven marks 4 dB apart, and the 6U5's
  100° shadow. Only the first can affect a ballistic claim.
- **Free at the defaults isn't identical to Standard.** The VU's rise and overshoot and the PPM's
  fall match; the VU's and eye's fall and the PPM's rise don't, because one Rise and one Fall
  control can't match both instruments' standards at once.
- **Hiding controls works in Arena** (seen over REST on a Mac: 31 parameters listed on a VU, 26
  on the VFD). Arena keeps the parameter layout a clip had when the plugin was first put in it (seen with
  vectrix), so if the panel looks unchanged after updating, drop needle into a fresh clip.
- **The VFD has been fed a device in Resolume once**: a 1 kHz tone through a loopback device in
  Arena 7.29 on macOS (2026-12-04), which lit one band and turned the lamp green. Never an audio
  interface or a microphone. The macOS microphone prompt hasn't been seen, and the **Audio Input**
  menu on the panel hasn't been looked at after **Rescan Inputs** (Arena's own listing of it did
  hold the new devices); if a new device doesn't appear, put needle in a fresh clip. On Windows the VFD has run
  in Arena 7.27.1 only on a machine with no sound device. It drew its dark glass and amber lamp,
  listed no devices, and kept Arena up through every control, but it has never shown a spectrum
  there.
- **The VFD flashes with Shutter above 0**: see [Shutter and flashing](#shutter-and-flashing).
- **The presets can't set what a VU at its defaults hides** (the free ballistics, Peak Hold, Hold
  Decay, Persistence and the VFD's own controls): see [Presets](#presets).
- **A Stereo Pair of VUs or PPMs at the default Size is wider than a 16:9 frame.** Make Size
  smaller for a pair.
- Text is pixel-exact only at Rotation 0. No OpenFX port.
- **There's a browser demo** at [needle-demo.stoatworks-labs.com](https://needle-demo.stoatworks-labs.com).
  The four meters are the plugin's shaders in WebGL2 over a JavaScript port of its engine; the VFD
  is the plugin's own code compiled to WebAssembly, fed generated test signals rather than a
  microphone. The page lists what it doesn't reproduce.

---

## If it does nothing

**The pointer never moves.** The commonest reason is that no audio is reaching the layer. Needle
logs whether any did:

```
macOS    ~/Library/Logs/needle/needle.YYYY-MM-DD.log
Windows  %LOCALAPPDATA%\needle\logs\needle.YYYY-MM-DD.log
```

A line reading `no audio on this layer -- every FFT bin is zero` means the Audio input has nothing
on it. The log also records the build, the GL driver, the solved ballistic constants and what unit
the host's clock arrives in.

**It moves, but barely, or pins.** Move **Reference Level** (higher reads lower), then
**Sensitivity**. On Resolume's own demo loops, at the defaults, the VU sat near −20 VU and the PPM
didn't leave its stop; Sensitivity 1 lifted them to about −15 VU and mark 2. That is Resolume's
spectrum reading low (see Known limits); the other cure is a device in **Audio Input**. Leave
**Bin Law** on Magnitude in Resolume; on bins below 1.0, Power reads higher still.

**I chose a device in Audio Input and the meter sits at the bottom.** The device isn't delivering:
it isn't there (plug it in and press **Rescan Inputs**), macOS hasn't given Resolume microphone
access (System Settings > Privacy & Security > Microphone), or it is silent. The log says
`an audio input is chosen and is not delivering`. The meter doesn't fall back to Resolume's
spectrum by itself; choose None for that.

**The Ballistics group shows only Standard.** That's Standard on: switch it off for Rise, Fall and
Overshoot. Peak Hold and Hold Decay appear on the bargraph, Persistence on the magic eye.

**Needle Red/Green/Blue does nothing.** It has no needle to colour on the magic eye.

**A preset didn't change a control.** The presets leave your calibration, your layout and the
controls a VU hides at its defaults (see [Presets](#presets)). **A preset you deleted doesn't come
back**: that's on purpose. Delete the whole `SW Needle` folder and they're all back the next time
Resolume starts.

**The VFD is dark.** Look at the status lamp. Amber: no device is chosen in **Audio Input**. The
VFD never reads Resolume's own audio, so a clip playing in Resolume won't light it.
Blinking red: the chosen device isn't there (plug it in and press **Rescan Inputs**). Steady red:
the device is open but sending silence, which on macOS may also mean Resolume hasn't been given
microphone access (System Settings > Privacy & Security > Microphone). Green with nothing lit: the
level is more than 36 dB below Reference Level; lower Reference Level.

---

## About

The last group is the Stoatworks **About** block: a credit line, and buttons that open the
user guide, the project page, the source on GitHub and the support page.

Reporting something:
[github.com/stoatworks-labs/needle/issues](https://github.com/stoatworks-labs/needle/issues). A
screenshot, the Type, and what the audio was is usually enough.
