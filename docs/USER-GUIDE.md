# Coinop user guide

Coinop is **fourteen playable arcade games** for [Resolume](https://resolume.com) Arena and
Avenue, as a pair of FFGL plugins, driven by MIDI or OSC or left to play themselves.

![Chase, Trails, Stacker and Girders, on four of the six palettes](hero.png)

*Four of the fourteen, on four of the six palettes: Chase on Amber, Trails on Ice, Stacker on
Candy, Girders on Fire.*

> **Before you rely on this:** the games are verified by a harness that drives the real game
> classes with no graphics API present and asserts on simulation state: 268 checks covering
> per-game determinism, the three host-timing defences, and each game's own invariants: Snake's
> turn queue, Bricks' tunnelling and its two degenerate-angle locks, Chase's maze loops and
> reversal ban, Flapper's swept collision. A second harness compiles the shaders in a headless GL
> context and measures what they draw (36 checks). The browser demo re-implements all fourteen in
> JavaScript and **agrees with the C++ byte for byte** on a playfield digest.
>
> **From v1.0.9 it's been loaded into Resolume:** Arena 7.29 on macOS, where the presets recall
> exactly and the transparency was measured, and Arena 7.27.1 on Windows with software rendering,
> where both plugins register and every control matches. It hasn't been used in a show, and the
> buttons haven't been driven from a real MIDI controller in a host. Try it on a spare layer first.
>
> This codebase was created with AI assistance, directed and reviewed by a human author.

---

## Installing

Drop both plugins into `~/Documents/Resolume Arena/Extra Effects` (or the Avenue equivalent) and
restart Resolume. The macOS builds are signed and notarised; the Windows builds are unsigned, but
only the installer trips SmartScreen.

`Coinop` is a **source**. `Coinop Over` is an **effect**, and in the effect the brick field can
be built out of the incoming clip, so breaking a brick punches a hole through to the layer below.

---

## The two things it is for

**A generator that's never the same twice.** A seeded game that plays itself, resets when it
loses, and has an intensity that climbs through a run and drops when it restarts. That's a
different shape from a loop, and it's why Autoplay is on by default and why the autopilot
**loses on purpose**.

**Pixel mapping.** The composition *is* the fixture layout, Resolume's pixel mapper samples it,
and the playfield is what the lights do.

![Drift at nineteen cells across, with the cells round and the gaps open](pixelmap.png)

*The same Drift, with the grid coarsened to nineteen cells and the gaps opened.*

That second job is why everything is drawn as **cells**, why the grid size is a parameter, and why
even the vector game is rasterised: a hairline vector lands between fixtures and disappears.

---

## Playing it

FFGL doesn't have a keyboard or a gamepad. It has parameters, and Resolume will MIDI- or OSC-map
any of them, so every control is a parameter:

| Parameter | Good for |
| --- | --- |
| **Paddle** | A fader or an OSC float. The nicest way to play Bricks and Rally. |
| **Left / Right / Up / Down** | Four pads. Steering, Rally's second player, Stacker's rotate, Duel's block. |
| **Fire** | One pad. Shoot, launch, thrust, hard-drop, strike — and in Snake, "turn right". |
| **Autoplay** | On by default. The autopilot plays, and loses on purpose. |
| **Skill** | How competent the autopilot is. At 1.0 it plays a long game. |
| **Seed** | Same seed, same game. |

**Rally is two players in one plugin instance**: one on the Paddle, one on Up/Down.

---

## The fourteen

| Game | What it is |
| --- | --- |
| **Snake** | Grows, turns, traps itself. Two buttons or four. |
| **Bricks** | Ball, paddle, brick field. Best played with a fader. |
| **Marchers** | A formation that steps down the screen and shoots back. |
| **Rally** | Two paddles, one ball. Two players, one plugin instance. |
| **Drift** | Rotating ship, splitting rocks, wrapping playfield. |
| **Stacker** | Falling polyominoes. Contiguous runs clear, not full rows. |
| **Chase** | A maze carved fresh each level, pellets, four pursuers. |
| **Girders** | Climb the floors while the hazards cascade back down them. |
| **Swarm** | A formation attackers peel out of, dive from, and rejoin. |
| **Trails** | Riders that never stop, leaving walls. Last one alive. |
| **Reflex** | A prompt, a closing window, and the right button or nothing. |
| **Rafters** | Hit the floor from below to flip what is standing on it. |
| **Duel** | Two fighters. Wind-up, active, recovery. Best of three. |
| **Flapper** | One button against gravity, through the gaps in a moving wall. |

**The mechanics are the public domain part; the names aren't.** None of these is named after what
it descends from, and none copies the parts a court has held to be protected expression: the
playfield is whatever the Grid parameter says, and colour comes from the palette by role.

---

## Presets

**Preset** picks a whole cabinet look in one go:

| Preset | Look |
| --- | --- |
| **Arcade** | The defaults: green, slightly rounded cells, a medium glow. |
| **Green Screen** | A monochrome monitor: square cells nearly touching, heavy bloom and scanlines. |
| **Amber Terminal** | The same monitor in amber. |
| **LED Matrix** | A dot-matrix sign: round cells, wide gaps, no scanlines. |
| **Neon** | Soft rounded cells and the strongest glow, pushed hard by the game. |
| **Ice** | Cold blue, light scanlines, on a navy black. |
| **Flat Pixels** | No glow, no scanlines, no gaps: plain pixels, for a wall that adds its own look. |

A preset sets the palette, Cell Shape, Cell Gap, Glow, Scanlines, Reactive and the background
colour. It never touches the game, the grid (a grid change restarts the game), the buttons,
Background Alpha, Bricks From Clip or Mix, so trying looks doesn't disturb a game in progress or
how the layer sits in your composition. Move any look control and Preset goes back to **Custom**.

The same presets are in **Resolume's own preset menu**, the dropdown at the top of the panel, on
both plugins, with four more the Preset control doesn't have: **Mono CRT** (white cells, heavy
scanlines), **Lava** (Fire with the glow all the way up), **Candy Dots** (round Candy cells, wide
gaps) and **Ice Blocks** (square Ice cells, a little glow). Coinop writes them the first time
Resolume loads it, into `Documents/Resolume Arena/Presets/Sources/SW Coinop/` and
`Presets/Video Effects/SW Coinop Over/`. It only replaces a preset it wrote and you haven't
changed: edit one and yours stays, and delete one and it stays gone. Delete the whole folder to
get them all back. Set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

---

## Setting it up as a generator

1. **Autoplay on, Skill around 0.6.** High enough to be watchable, low enough that it loses
   often enough for the run to have a shape.
2. **Set the Seed** if you want the same run every night, and leave it alone if you don't. This
   is the control that decides whether the piece is repeatable.
3. **Coarsen the Grid** until the cells read at the distance the audience is at. For a pixel map,
   set it to the fixture count and stop thinking of it as a picture.
4. **Pick a palette.** Six of them, applied by role rather than by literal colour, which is what
   lets the same game read on Amber and on Ice.

---

## If it looks wrong

**It plays too well and never resets.** Skill is at 1.0, where the autopilot plays a long game,
which is the opposite of what a generator wants.

**Nothing moves.** Autoplay is off and nothing is mapped. Map Fire to a pad, or turn Autoplay back
on.

**The picture is a mush on the pixel map.** The Grid is finer than the fixture count. Coarsen it
until one cell is one fixture, and open the gaps.

**Bricks feels unplayable.** Use the **Paddle** float from a fader rather than Left/Right pads.
The game was tuned for a continuous control.

**Coinop Over shows the game on black and the clip has gone.** That's v1.0.8 or earlier, where a
bug bound the playfield over the incoming clip. Update to v1.0.9: the clip then shows through the
background (55% by default), and at Mix 0 it comes through untouched.

**Over transparency, the glow looks thin and the cells' edges look dark.** Also v1.0.8 or
earlier: Resolume reads a source's colour as straight, and Coinop mixed its colours as if every
pixel were opaque. From v1.0.9 the glow over a transparent background carries the same light as
over an opaque black one: measured in Arena 7.29 in the gaps between Bricks' bricks, 99 to 100%,
against 30% before.
