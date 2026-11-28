#pragma once

/**
	Factory presets: whole cabinet looks an operator can reach in one gesture.

	The values live in the 0..1 parameter space the host sees, so one table
	drives every binding of it. Plain data only; the application machinery
	lives with the host glue in Coinop.cpp.

	Element 0 of the host-facing dropdown is "Custom" and is not in this
	table: it means "the sliders are the truth".

	**A preset is the look, and only the look.** It sets the palette, the cells,
	the glow, the scanlines, how hard the game's own events push the picture,
	and the background's colour. It leaves alone:

	- the game and how it plays (Game, Speed, Difficulty, Skill, Autoplay,
	  Seed), because changing the look must never change what is on the
	  playfield;
	- the playfield (Grid, Aspect, Scaling), because a grid change is
	  structural and restarts the game (see Controls.h);
	- the controls, which are the operator's MIDI;
	- Background Alpha, Bricks From Clip and Mix, which are how the layer sits
	  in the composition: opaque or over transparency, the clip as the bricks
	  or not, dialled in or not. An operator who has set up Coinop Over as a
	  tint over the clip should not lose that by trying a different look.
*/

namespace coinop
{
namespace presets
{
/// The parameters a preset sets, in one fixed order. Coinop.cpp binds this
/// order to its ParamIds and static_asserts against kParamCount so the two
/// lists cannot drift apart silently.
enum Param
{
	kPalette,
	kCellShape,
	kCellGap,
	kGlow,
	kScanlines,
	kReactive,
	kBackR,
	kBackG,
	kBackB,
	kParamCount
};

struct Preset
{
	const char* name;
	float v[ kParamCount ];
};

// Palette is an element index: 0 Phosphor, 1 Amber, 2 Ice, 3 Candy, 4 Mono,
// 5 Fire (Controls.h).
inline constexpr Preset kPresets[] = {
	// The defaults, so the dropdown can always get back to where the plugin
	// started.
	{ "Arcade",
	  { /*Palette*/ 0, /*Shape*/ 0.25f, /*Gap*/ 0.18f, /*Glow*/ 0.45f, /*Scan*/ 0.0f,
	    /*Reactive*/ 0.35f, /*Back*/ 0.02f, 0.02f, 0.03f } },

	// A monochrome monitor: square cells nearly touching, a heavy bloom and
	// heavy scanlines, on a screen whose black is faintly green.
	{ "Green Screen",
	  { /*Palette*/ 0, /*Shape*/ 0.0f, /*Gap*/ 0.08f, /*Glow*/ 0.7f, /*Scan*/ 0.55f,
	    /*Reactive*/ 0.2f, /*Back*/ 0.0f, 0.035f, 0.015f } },

	// The same monitor in amber phosphor.
	{ "Amber Terminal",
	  { /*Palette*/ 1, /*Shape*/ 0.05f, /*Gap*/ 0.1f, /*Glow*/ 0.6f, /*Scan*/ 0.45f,
	    /*Reactive*/ 0.2f, /*Back*/ 0.035f, 0.02f, 0.0f } },

	// A dot-matrix sign: round cells with wide gaps, no scanlines, because an
	// LED panel has none.
	{ "LED Matrix",
	  { /*Palette*/ 5, /*Shape*/ 1.0f, /*Gap*/ 0.42f, /*Glow*/ 0.5f, /*Scan*/ 0.0f,
	    /*Reactive*/ 0.4f, /*Back*/ 0.015f, 0.005f, 0.005f } },

	// Soft rounded cells and the strongest glow, pushed hard by the game.
	{ "Neon",
	  { /*Palette*/ 3, /*Shape*/ 0.6f, /*Gap*/ 0.3f, /*Glow*/ 0.9f, /*Scan*/ 0.0f,
	    /*Reactive*/ 0.7f, /*Back*/ 0.02f, 0.0f, 0.04f } },

	// Cold blue, light scanlines, on a navy black.
	{ "Ice",
	  { /*Palette*/ 2, /*Shape*/ 0.35f, /*Gap*/ 0.26f, /*Glow*/ 0.65f, /*Scan*/ 0.2f,
	    /*Reactive*/ 0.45f, /*Back*/ 0.0f, 0.012f, 0.035f } },

	// No glow, no scanlines, no gap, square cells, black: the playfield as
	// plain pixels, for a wall that adds its own look or for a clean key.
	{ "Flat Pixels",
	  { /*Palette*/ 4, /*Shape*/ 0.0f, /*Gap*/ 0.0f, /*Glow*/ 0.0f, /*Scan*/ 0.0f,
	    /*Reactive*/ 0.0f, /*Back*/ 0.0f, 0.0f, 0.0f } },
};

inline constexpr int kCount = int( sizeof( kPresets ) / sizeof( kPresets[ 0 ] ) );

} // namespace presets
} // namespace coinop
