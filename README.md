# Coinop

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. The games are checked by an
> offline harness that drives the real game classes with no graphics API present and
> asserts on simulation state (that the snake is a given length, that the ball's vertical
> component never collapses, that a match ends), and a second harness compiles the shaders
> in a headless GL context and measures what they draw (see [Status](#status)). From
> v1.0.9 it's also been loaded into Resolume Arena on macOS and on Windows and checked
> there; what that covers, and what it doesn't, is under [Status](#status). Check it in
> your own rig before you trust it in a show.

Fourteen playable arcade games for [Resolume](https://resolume.com) Arena and
Avenue, as a pair of FFGL plugins. You can drive them with MIDI or OSC, or leave
them to play themselves and lose on purpose.

**Video:** [Flapper, and the thirteen games it joins, in 63 seconds](https://www.youtube.com/watch?v=29Ay4AHsk5o)
 · [the original five, from v0.1.0](https://www.youtube.com/watch?v=DZyiCXpSt98)

The [project page](https://stoatworks-labs.com/software/coinop/) has the downloads, the [user guide](https://stoatworks-labs.com/software/coinop/guide/), the video and the [browser demo](https://coinop-demo.stoatworks-labs.com/).

![Chase, Trails, Stacker and Girders, on four of the six palettes](docs/hero.png)

<sub>Four of the fourteen, on four of the six palettes: Chase on Amber, Trails
on Ice, Stacker on Candy, Girders on Fire. Rendered by `coinopgl`, the offline
harness, so it's the plugin's own autopilot playing through its own cell shader
rather than a Resolume screen capture.</sub>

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

The mechanics are the public domain part; the names aren't. None of these is
named after what it descends from, and none of them copies the parts a court
has held to be protected expression.
[AGENTS.md](AGENTS.md#naming-and-the-line-the-games-are-written-to) has the rule,
and [`source/games/Stacker.h`](source/games/Stacker.h) shows it applied in
detail.

`Coinop` is a source. `Coinop Over` is an effect, and in the effect the brick
field can be built out of the incoming clip, so breaking a brick punches a hole
through to the layer below.

## Why it exists

Two jobs, and most of the design follows from the second:

- **A generator that's never the same twice.** A seeded game that
  plays itself, resets when it loses, and has an intensity that climbs through a
  run and drops when it restarts.
- **Pixel mapping.** The composition *is* the fixture layout, Resolume's pixel
  mapper samples it, and the playfield is what the lights do. That's why
  everything is drawn as cells, why the grid size is a parameter, and why even
  the vector game is rasterised.

![Drift at nineteen cells across, with the cells round and the gaps open](docs/pixelmap.png)

<sub>The same Drift, with the grid coarsened to nineteen cells and the gaps
opened. This is the shape the plugin takes when a pixel mapper is sampling it,
and the reason the vector game is drawn as cells at all: a hairline vector lands
between fixtures and disappears.</sub>

## Controls

FFGL doesn't have a keyboard or a gamepad. It has parameters, and Resolume will
MIDI- or OSC-map any of them, so every control is a parameter:

| Parameter | Good for |
| --- | --- |
| **Paddle** | A fader or an OSC float. The nicest way to play Bricks and Rally. |
| **Left / Right / Up / Down** | Four pads. Steering, Rally's second player, Stacker's rotate, Duel's block. |
| **Fire** | One pad. Shoot, launch, thrust, hard-drop, strike — and in Snake, "turn right". |
| **Autoplay** | On by default. The autopilot plays, and loses on purpose. |
| **Skill** | How competent the autopilot is. At 1.0 it plays a long game. |
| **Seed** | Same seed, same game. |

## Presets

**Preset** picks a whole cabinet look in one go: Arcade (the defaults), Green
Screen, Amber Terminal, LED Matrix, Neon, Ice and Flat Pixels. A preset sets the
palette, the cell shape and gap, the glow, the scanlines, how hard the game's
own events push the picture (Reactive) and the background colour. It leaves the
game alone, and the grid, because changing the grid restarts the game; and it
leaves Background Alpha, Bricks From Clip and Mix alone, because those are how
the layer sits in your composition. Move any look control and Preset goes back
to Custom.

From v1.0.9 the presets are also in **Resolume's own preset menu**, the
dropdown at the top of the panel, on both plugins: the seven above, which also
set the Preset control so the two agree, and four the Preset control doesn't
have:

- **Mono CRT**: white cells under heavy scanlines.
- **Lava**: the Fire palette with the glow all the way up.
- **Candy Dots**: round Candy cells with wide gaps.
- **Ice Blocks**: square Ice cells, a little glow.

There's nothing to install. The first time Arena or Avenue loads Coinop, it
writes them into `Documents/Resolume Arena/Presets/Sources/SW Coinop/` and
`Presets/Video Effects/SW Coinop Over/` before Resolume reads those folders, so
they're there on the first launch. Coinop only replaces a preset it wrote and
you haven't changed: edit one and yours stays, and delete one and it stays
gone. Delete the whole folder to get them all back. Set
`STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Transparency

**Coinop Over lost the clip up to v1.0.8.** A C++ slip bound the playfield over
the incoming clip, so in Resolume the effect drew the game on black: the
background tint, Bricks From Clip and Mix all had nothing to work with. Fixed
in v1.0.9, and checked in Arena 7.29: at Mix 0 the clip comes through
untouched, and at the defaults it shows through the 55% background.

**The Coinop source's glow was thin over transparency up to v1.0.8.** Resolume
reads a source's pixels as straight colour, and Coinop mixed its colours as if
every pixel were opaque. With Background Alpha at 0 over a black layer, the
glow in the gaps between Bricks' bricks carried 30% of the light it has over
an opaque black background. From v1.0.9 it carries all of it (99 to 100%), and
a cell's soft edge keeps the cell's colour instead of fading to the
background's. Measured in Arena 7.29.

<!-- downloads:start -->

## Download

**[v1.0.10](https://github.com/stoatworks-labs/coinop/releases/tag/v1.0.10)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`coinop-1.0.10-macos-universal.dmg`](https://github.com/stoatworks-labs/coinop/releases/download/v1.0.10/coinop-1.0.10-macos-universal.dmg) | 799 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`coinop-macos-universal.zip`](https://github.com/stoatworks-labs/coinop/releases/latest/download/coinop-macos-universal.zip) | 722 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`coinop-1.0.10-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/coinop/releases/download/v1.0.10/coinop-1.0.10-windows-x86_64-setup.exe) | 318 KB |
| x64 · .zip archive | [`coinop-windows-x86_64.zip`](https://github.com/stoatworks-labs/coinop/releases/latest/download/coinop-windows-x86_64.zip) | 395 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/coinop/releases](https://github.com/stoatworks-labs/coinop/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Build from source

```bash
git clone --recursive https://github.com/stoatworks-labs/coinop
```

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j8
```

```bash
cmake --install build
```

See [CLAUDE.md](CLAUDE.md) for the full command reference and
[AGENTS.md](AGENTS.md) for why the code is shaped the way it is.

## Status

Verified offline on macOS, in two harnesses:

- **`coinoptest`:** 268 checks, no GL context. Per-game determinism, the three
  host-timing defences, and the invariants that matter per game: Snake's turn
  queue, Bricks' tunnelling and its two degenerate-angle locks, Rally's
  termination, Marchers' bounds, Drift's wrapping, Stacker's clear rule,
  Chase's maze loops and its reversal ban, Girders' floor ordering, Swarm's
  divers rejoining, Trails' head-on symmetry, Reflex's closing window,
  Rafters' one-cell collision, Duel's round limit, Flapper's swept collision
  and its difficulty ramp.
- **`coinopgl`:** 36 checks, headless CGL. Both shader variants compile and
  link, all fourteen games render lit cells, the letterbox lands exactly where
  it should, and there's no GL error. `--alpha` checks the source over
  transparency: a cell's soft edge keeps the cell's colour, the glow carries
  its light at partial alpha, and an opaque background is byte-identical
  either way. `tools/verify.sh` also runs it against premultiplied output,
  where it has to fail.

- **`demo/tools/check_sim.mjs`:** the browser demo re-implements all fourteen
  games in JavaScript, and `coinoptest --grid` reduces each one to a digest of
  its playfield after a fixed run. All fourteen agree byte for byte.

**Checked in Resolume from v1.0.9:**

- **macOS:** Arena 7.29, through its REST API. All 22 presets are listed and
  recall exactly, and the two transparency fixes were measured there (see
  [Transparency](#transparency)).
- **Windows:** Arena 7.27.1 on a VM with software rendering, through the
  plugin-bench gate: both plugins register with the right name, id and
  category, every control the host reports matches the declared one (name,
  order, type, range, default), the presets are written on first launch and
  recall exactly, and the frame has content. That says nothing about a vendor
  graphics driver.

Not verified: a real show, MIDI or OSC mapped onto the buttons in a live
Resolume (the press latching is checked offline, not in a host), and a vendor
Windows graphics driver.

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

MIT. See [LICENSE](LICENSE).

The mechanics here are generic. The names aren't the famous ones, on purpose,
and neither is the expression: the playfield is whatever the Grid parameter
says, colour comes from the palette by role, and the features a court has
specifically named as protected are left out. See the naming note in
[AGENTS.md](AGENTS.md).
