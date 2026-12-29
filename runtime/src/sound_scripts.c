/**
 *    Name:        sound_scripts.c
 *    Description: the sound engine's effects and drums: what each does to its voice, tick by tick
 *    Version:     0.1.0
 *    Created:     29-12-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    An effect is an instrument, a pitch, a pan, how much of its volume is off and how many ticks it waits, and a script:
 *    the operations below, one after the other, up to one that takes time. Most sampled effects have no script of
 *    their own: the sample, once.
 *    tools/check_native_sound.py runs each one beside the original's and compares them tick by tick.
 */
#include "sound_engine.h"

/* The operations. The ones that take ticks: HOLD, SLIDE, SAMPLE_END */
enum
{
	OP_END,             /* the voice is quiet and free */
	OP_DONE,            /* a drum's: the voice is left to ring */
	OP_INSTRUMENT,      /* number */
	OP_PITCH,           /* pitch */
	OP_ADD,             /* the pitch, this much up */
	OP_SHIFT,           /* the same, heard only with the next slide's first step */
	OP_SLIDE,           /* ticks, step: at each tick the pitch a step up */
	OP_HOLD,            /* ticks */
	OP_KEY_ON,
	OP_KEY_OFF,
	OP_QUIETER,         /* the volume, this much off */
	OP_PAN,             /* pan */
	OP_LOOP, OP_NEXT,   /* turns (FOREVER) of what is between the two */
	OP_SAMPLE_END,      /* until the sample is over */
	OP_REPLAY,          /* from here on the sample starts again whenever it is over */
	OP_PLACE,           /* the pan and the volume of the place 7F's argument says; at place 0, the end */
	OP_COUNT
};

/* how many values follow each */
static const uint8_t VALUES[OP_COUNT] = { 0, 0, 1, 1, 1, 1, 2, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0 };

#define END             OP_END
#define DONE            OP_DONE
#define INSTRUMENT(n)   OP_INSTRUMENT, (n)
#define PITCH(p)        OP_PITCH, (p)
#define ADD(step)       OP_ADD, (step)
#define SHIFT(step)     OP_SHIFT, (step)
#define SLIDE(n, step)  OP_SLIDE, (n), (step)
#define HOLD(n)         OP_HOLD, (n)
#define KEY_ON          OP_KEY_ON
#define KEY_OFF         OP_KEY_OFF
#define QUIETER(n)      OP_QUIETER, (n)
#define PAN(p)          OP_PAN, (p)
#define LOOP(n)         OP_LOOP, (n)
#define NEXT            OP_NEXT
#define SAMPLE_END      OP_SAMPLE_END
#define REPLAY          OP_REPLAY
#define PLACE           OP_PLACE
#define FOREVER         0

/* ---- scripts ---- */

/* the instrument once; a drum's, left to ring */
static const int16_t ONCE[] = { KEY_ON, SAMPLE_END, END };
static const int16_t STRUCK[] = { KEY_ON, DONE };
static const int16_t NOTHING[] = { END };
static const int16_t NOTHING_STRUCK[] = { DONE };

static const int16_t EFFECT_01[] =
{
	KEY_ON, LOOP(42), SLIDE(32, 0x8), ADD(-0xD0), NEXT, KEY_OFF, KEY_ON, LOOP(42), SLIDE(32, -0x8), ADD(0xD0),
	NEXT, END
};

static const int16_t EFFECT_03[] =
{
	KEY_ON, LOOP(16), SLIDE(32, -0x8), ADD(0xB0), NEXT, END
};

static const int16_t EFFECT_05[] =
{
	KEY_ON, SLIDE(1, 0x10), SHIFT(0x700), SLIDE(32, 0x10), SHIFT(-0x700), SLIDE(32, 0x10), SHIFT(0x700),
	SLIDE(32, 0x10), SHIFT(-0x700), SLIDE(31, 0x10), QUIETER(48), LOOP(3), PITCH(0x800), KEY_ON, SLIDE(1, 0x10),
	SHIFT(0x700), SLIDE(32, 0x10), SHIFT(-0x700), SLIDE(32, 0x10), SHIFT(0x700), SLIDE(32, 0x10), SHIFT(-0x700),
	SLIDE(31, 0x10), QUIETER(24), NEXT, END
};

static const int16_t EFFECT_06[] =
{
	LOOP(4), PITCH(0x800), KEY_ON, SLIDE(1, 0x10), SHIFT(0x700), SLIDE(32, 0x10), SHIFT(-0x700), SLIDE(32, 0x10),
	SHIFT(0x700), SLIDE(32, 0x10), SHIFT(-0x700), SLIDE(31, 0x10), QUIETER(24), NEXT, END
};

static const int16_t EFFECT_07[] =
{
	KEY_ON, SLIDE(1024, -0x1), END
};

static const int16_t EFFECT_08[] =
{
	HOLD(1), KEY_OFF, PITCH(0xBC0), KEY_ON, HOLD(24), KEY_OFF, PITCH(0xD80), KEY_ON, HOLD(24), KEY_OFF,
	PITCH(0xE80), KEY_ON, HOLD(24), KEY_OFF, PITCH(0xEC0), KEY_ON, HOLD(24), KEY_OFF, PITCH(0xD80), KEY_ON,
	HOLD(24), KEY_OFF, PITCH(0xEC0), KEY_ON, HOLD(24), KEY_OFF, PITCH(0xFC0), KEY_ON, HOLD(24), KEY_OFF,
	HOLD(256), END
};

static const int16_t EFFECT_0C[] =
{
	LOOP(2), KEY_ON, HOLD(24), KEY_OFF, ADD(-0x200), KEY_ON, HOLD(24), KEY_OFF, ADD(0x80), NEXT, KEY_ON, HOLD(24),
	KEY_OFF, ADD(-0x200), KEY_ON, HOLD(280), END
};

static const int16_t EFFECT_0E[] =
{
	KEY_ON, SLIDE(48, -0x40), SHIFT(0x700), SLIDE(33, 0x18), LOOP(8), SHIFT(-0x700), SLIDE(63, 0x18),
	PITCH(0xB00), SLIDE(1, 0x718), NEXT, SHIFT(-0x700), SLIDE(63, 0x18), END
};

static const int16_t EFFECT_0F[] =
{
	KEY_ON, LOOP(7), SHIFT(0x400), SLIDE(16, 0x18), SHIFT(-0x400), SLIDE(16, 0x18), SHIFT(0x400), SLIDE(16, 0x18),
	SHIFT(-0x400), SLIDE(15, 0x18), SHIFT(-0x418), SLIDE(1, 0x18), NEXT, SHIFT(0x400), SLIDE(16, 0x18),
	SHIFT(-0x400), SLIDE(16, 0x18), SHIFT(0x400), SLIDE(16, 0x18), SHIFT(-0x400), SLIDE(15, 0x18), HOLD(1), END
};

static const int16_t EFFECT_10[] =
{
	KEY_ON, LOOP(7), LOOP(3), SHIFT(0x100), SLIDE(8, 0x40), SHIFT(-0x100), SLIDE(8, 0x40), NEXT, SHIFT(0x100),
	SLIDE(8, 0x40), SHIFT(-0x100), SLIDE(7, 0x40), SHIFT(-0x440), SLIDE(1, 0x40), NEXT, LOOP(3), SHIFT(0x100),
	SLIDE(8, 0x40), SHIFT(-0x100), SLIDE(8, 0x40), NEXT, SHIFT(0x100), SLIDE(8, 0x40), SHIFT(-0x100),
	SLIDE(7, 0x40), HOLD(1), END
};

static const int16_t EFFECT_11[] =
{
	KEY_ON, LOOP(128), SLIDE(1, -0x8), SLIDE(1, 0xF8), SLIDE(1, -0x8), SLIDE(1, -0x108), NEXT, END
};

static const int16_t EFFECT_12[] =
{
	KEY_ON, HOLD(769), ADD(-0x2), LOOP(207), SLIDE(1, -0xC2), SLIDE(1, 0xBE), NEXT, SLIDE(1, -0xC2), END
};

static const int16_t EFFECT_13[] =
{
	KEY_ON, SLIDE(1, 0x1), LOOP(31), LOOP(3), SLIDE(1, 0x202), SLIDE(1, -0x1FE), NEXT, SLIDE(1, 0x202),
	SLIDE(1, -0x1FF), NEXT, LOOP(3), SLIDE(1, 0x202), SLIDE(1, -0x1FE), NEXT, HOLD(1), ADD(0x202), HOLD(1),
	LOOP(158), SLIDE(1, -0x200), SLIDE(1, 0x200), NEXT, SLIDE(1, -0x200), HOLD(1), ADD(0x200), HOLD(1), KEY_OFF,
	LOOP(96), SLIDE(1, -0x206), SLIDE(1, 0x1FA), NEXT, END
};

static const int16_t EFFECT_14[] =
{
	KEY_ON, HOLD(1), LOOP(127), SLIDE(1, 0x81), SLIDE(1, -0x7F), SLIDE(1, 0x81), SLIDE(1, -0x80), NEXT,
	SLIDE(1, 0x81), SLIDE(1, -0x7F), SLIDE(1, 0x81), KEY_OFF, LOOP(1280), SLIDE(1, -0x80), SLIDE(1, 0x80), NEXT,
	END
};

static const int16_t EFFECT_15[] =
{
	KEY_ON, HOLD(768), KEY_OFF, INSTRUMENT(0x1833), PITCH(0x300), KEY_ON, SLIDE(1, -0x4), LOOP(87),
	SLIDE(1, 0x27C), SLIDE(1, -0x284), NEXT, SLIDE(1, 0x27C), END
};

static const int16_t EFFECT_16[] =
{
	KEY_ON, LOOP(11), SLIDE(48, 0x10), ADD(-0x200), NEXT, END
};

static const int16_t EFFECT_18[] =
{
	KEY_ON, LOOP(3), SLIDE(16, 0x20), SHIFT(0x300), SLIDE(16, 0x20), SHIFT(-0x300), NEXT, SLIDE(15, 0x20),
	HOLD(1), END
};

static const int16_t EFFECT_19[] =
{
	KEY_ON, SLIDE(1, -0x10), SHIFT(0x300), SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(16, -0x10), SHIFT(0x300),
	SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(15, -0x10), QUIETER(22), LOOP(3), PITCH(0x1300), KEY_ON,
	SLIDE(1, -0x10), SHIFT(0x300), SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(16, -0x10), SHIFT(0x300),
	SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(15, -0x10), QUIETER(11), NEXT, END
};

static const int16_t EFFECT_1A[] =
{
	LOOP(3), PITCH(0x1400), KEY_ON, SLIDE(1, -0x8), LOOP(3), SHIFT(0x300), SLIDE(32, -0x8), SHIFT(-0x300),
	SLIDE(32, -0x8), NEXT, SHIFT(0x300), SLIDE(32, -0x8), SHIFT(-0x300), SLIDE(31, -0x8), NEXT, END
};

static const int16_t EFFECT_1B[] =
{
	KEY_ON, SLIDE(1, 0x2C8), SHIFT(-0x300), SLIDE(32, -0x38), SHIFT(0x300), SLIDE(31, -0x38), SHIFT(-0x2B8),
	SLIDE(1, -0x38), LOOP(3), SHIFT(0x300), SLIDE(32, 0x10), SHIFT(-0x300), SLIDE(32, 0x10), NEXT, SHIFT(0x300),
	SLIDE(31, 0x10), END
};

static const int16_t EFFECT_1C[] =
{
	KEY_ON, SLIDE(1, 0x6B0), SHIFT(-0x700), SLIDE(16, -0x50), SHIFT(0x700), SLIDE(16, -0x50), SHIFT(-0x700),
	SLIDE(15, -0x50), SHIFT(0x70), SLIDE(1, -0x50), SHIFT(0x700), SLIDE(16, 0x20), SHIFT(-0x700), SLIDE(16, 0x20),
	SHIFT(0x700), SLIDE(16, 0x20), SHIFT(-0x700), SLIDE(15, 0x20), LOOP(4), PITCH(0xC00), SLIDE(1, 0x8),
	SHIFT(0x700), SLIDE(16, 0x8), SHIFT(-0x700), SLIDE(16, 0x8), SHIFT(0x700), SLIDE(16, 0x8), SHIFT(-0x700),
	SLIDE(15, 0x8), NEXT, END
};

static const int16_t EFFECT_1D[] =
{
	KEY_ON, SHIFT(0x100), SLIDE(17, -0x50), SHIFT(-0x100), SLIDE(31, -0x50), LOOP(10), PITCH(0xC00),
	SLIDE(1, 0xF0), SHIFT(-0x100), SLIDE(31, -0x10), NEXT, END
};

static const int16_t EFFECT_1E[] =
{
	KEY_ON, LOOP(3), SHIFT(0x300), SLIDE(16, -0x28), SHIFT(-0x300), SLIDE(16, -0x28), NEXT, SHIFT(0x300),
	SLIDE(16, -0x28), SHIFT(-0x300), SLIDE(15, -0x28), HOLD(1), END
};

static const int16_t EFFECT_1F[] =
{
	KEY_ON, HOLD(64), KEY_OFF, PITCH(0x1000), KEY_ON, HOLD(512), END
};

static const int16_t EFFECT_20[] =
{
	KEY_ON, SLIDE(1, -0x60), LOOP(2), SHIFT(0x200), SLIDE(8, -0x60), SHIFT(-0x200), SLIDE(8, -0x60), NEXT,
	SHIFT(0x200), SLIDE(8, -0x60), SHIFT(-0x200), SLIDE(7, -0x60), SHIFT(0xA0), SLIDE(1, -0x60), LOOP(3),
	SHIFT(0x200), SLIDE(8, 0x40), SHIFT(-0x200), SLIDE(8, 0x40), NEXT, SHIFT(0x200), SLIDE(8, 0x40),
	SHIFT(-0x200), SLIDE(7, 0x40), END
};

static const int16_t EFFECT_21[] =
{
	KEY_ON, HOLD(384), END
};

static const int16_t EFFECT_22[] =
{
	KEY_ON, SLIDE(23, -0x130), LOOP(9), SHIFT(0x1C80), SLIDE(24, -0x130), NEXT, HOLD(1), END
};

static const int16_t EFFECT_23[] =
{
	LOOP(3), PITCH(0x1400), KEY_ON, LOOP(32), SLIDE(1, -0x14), SLIDE(1, 0xEC), SLIDE(1, -0x14), SLIDE(1, -0x114),
	NEXT, NEXT, END
};

static const int16_t EFFECT_24[] =
{
	LOOP(7), KEY_ON, HOLD(32), KEY_OFF, ADD(0x140), NEXT, KEY_ON, HOLD(32), KEY_OFF, HOLD(256), END
};

static const int16_t EFFECT_26[] =
{
	KEY_ON, LOOP(3), SHIFT(-0xB00), SLIDE(48, 0x1C), SHIFT(0x100), SLIDE(48, 0x1C), NEXT, END
};

static const int16_t EFFECT_27[] =
{
	LOOP(5), KEY_ON, HOLD(48), KEY_OFF, ADD(-0x40), NEXT, KEY_ON, HOLD(48), KEY_OFF, HOLD(128), END
};

static const int16_t EFFECT_28[] =
{
	KEY_ON, LOOP(15), SLIDE(1, 0x20), SHIFT(0x200), SLIDE(16, 0x20), SHIFT(-0x200), SLIDE(15, 0x20),
	SHIFT(-0x3E8), NEXT, SLIDE(1, 0x20), SHIFT(0x200), SLIDE(16, 0x20), SHIFT(-0x200), SLIDE(15, 0x20), END
};

static const int16_t EFFECT_29[] =
{
	KEY_ON, SLIDE(48, -0x48), SLIDE(64, 0x20), SHIFT(-0x600), SLIDE(64, 0x20), SHIFT(-0x600), SLIDE(64, 0x20), END
};

static const int16_t EFFECT_2A[] =
{
	LOOP(2), KEY_ON, HOLD(24), KEY_OFF, ADD(0x180), KEY_ON, HOLD(24), KEY_OFF, ADD(-0x80), NEXT, KEY_ON, HOLD(24),
	KEY_OFF, ADD(0x180), KEY_ON, HOLD(280), END
};

static const int16_t EFFECT_2C[] =
{
	LOOP(4), KEY_ON, HOLD(1), ADD(0x700), HOLD(16), LOOP(3), ADD(-0x700), HOLD(31), ADD(0x7C0), HOLD(17), NEXT,
	ADD(-0x700), HOLD(32), ADD(0x600), HOLD(17), ADD(-0x700), HOLD(31), ADD(-0x140), NEXT, KEY_ON, HOLD(1),
	ADD(0x700), HOLD(16), LOOP(3), ADD(-0x700), HOLD(31), ADD(0x7C0), HOLD(17), NEXT, ADD(-0x700), HOLD(32),
	ADD(0x600), HOLD(17), ADD(-0x700), HOLD(31), END
};

static const int16_t EFFECT_2F[] =
{
	KEY_ON, SLIDE(1, -0xC), SHIFT(0x300), SLIDE(16, -0xC), SHIFT(-0x300), SLIDE(16, -0xC), SHIFT(0x300),
	SLIDE(16, -0xC), SHIFT(-0x300), SLIDE(15, -0xC), QUIETER(22), LOOP(3), PITCH(0x1400), KEY_ON, SLIDE(1, -0xC),
	SHIFT(0x300), SLIDE(16, -0xC), SHIFT(-0x300), SLIDE(16, -0xC), SHIFT(0x300), SLIDE(16, -0xC), SHIFT(-0x300),
	SLIDE(15, -0xC), QUIETER(11), NEXT, END
};

static const int16_t EFFECT_30[] =
{
	LOOP(3), LOOP(7), KEY_ON, HOLD(48), KEY_OFF, ADD(-0x80), NEXT, KEY_ON, HOLD(48), ADD(0x380), NEXT, LOOP(7),
	KEY_ON, HOLD(48), KEY_OFF, ADD(-0x80), NEXT, KEY_ON, HOLD(48), END
};

static const int16_t EFFECT_34[] =
{
	LOOP(7), KEY_ON, SLIDE(192, 0x2), PITCH(0xC00), NEXT, KEY_ON, SLIDE(192, 0x2), KEY_OFF, LOOP(8), PITCH(0xC00),
	KEY_ON, SLIDE(192, 0x2), NEXT, KEY_OFF, END
};

static const int16_t EFFECT_36[] =
{
	LOOP(24), PITCH(0x600), KEY_ON, SLIDE(128, 0x2), NEXT, END
};

static const int16_t EFFECT_37[] =
{
	LOOP(4), KEY_ON, LOOP(11), HOLD(64), ADD(0x40), NEXT, HOLD(64), ADD(-0x2C0), NEXT, KEY_ON, LOOP(11), HOLD(64),
	ADD(0x40), NEXT, HOLD(64), END
};

static const int16_t EFFECT_38[] =
{
	KEY_ON, SLIDE(1, -0x10), SHIFT(0x300), SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(16, -0x10), SHIFT(0x300),
	SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(15, -0x10), QUIETER(16), LOOP(3), PITCH(0x1000), KEY_ON,
	SLIDE(1, -0x10), SHIFT(0x300), SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(16, -0x10), SHIFT(0x300),
	SLIDE(16, -0x10), SHIFT(-0x300), SLIDE(15, -0x10), QUIETER(8), NEXT, END
};

static const int16_t EFFECT_40[] =
{
	HOLD(1), PITCH(0xF95), KEY_ON, HOLD(96), KEY_OFF, HOLD(96), ADD(0x16), KEY_ON, HOLD(64), KEY_OFF, HOLD(64),
	ADD(0x9), KEY_ON, HOLD(64), KEY_OFF, HOLD(64), ADD(0xC), KEY_ON, HOLD(32), KEY_OFF, HOLD(32), ADD(-0x8),
	KEY_ON, HOLD(192), KEY_OFF, HOLD(192), END
};

static const int16_t EFFECT_41[] =
{
	HOLD(1), PITCH(0xF2A), KEY_ON, HOLD(96), KEY_OFF, HOLD(96), ADD(0x2C), KEY_ON, HOLD(64), KEY_OFF, HOLD(64),
	ADD(0x12), KEY_ON, HOLD(64), KEY_OFF, HOLD(64), ADD(0x18), KEY_ON, HOLD(32), KEY_OFF, HOLD(32), ADD(-0xF),
	KEY_ON, HOLD(192), KEY_OFF, HOLD(192), END
};

static const int16_t EFFECT_42[] =
{
	HOLD(1), PITCH(0xE54), KEY_ON, HOLD(96), KEY_OFF, HOLD(96), ADD(0x58), KEY_ON, HOLD(64), KEY_OFF, HOLD(64),
	ADD(0x25), KEY_ON, HOLD(64), KEY_OFF, HOLD(64), ADD(0x30), KEY_ON, HOLD(32), KEY_OFF, HOLD(32), ADD(-0x1F),
	KEY_ON, HOLD(32), KEY_OFF, HOLD(480), END
};

static const int16_t EFFECT_46[] =
{
	LOOP(3), KEY_ON, SAMPLE_END, KEY_OFF, NEXT, KEY_ON, SAMPLE_END, END
};

/* comes in over 127 ticks */
static const int16_t EFFECT_50[] =
{
	KEY_ON, LOOP(127), HOLD(1), QUIETER(-1), NEXT, SAMPLE_END, END
};

static const int16_t EFFECT_52[] =
{
	KEY_ON, HOLD(112), KEY_OFF, HOLD(256), END
};

static const int16_t EFFECT_54[] =
{
	KEY_ON, HOLD(144), PAN(5), HOLD(144), PAN(4), HOLD(144), PAN(3), HOLD(144), PAN(2), SAMPLE_END, END
};

static const int16_t EFFECT_56[] =
{
	PAN(6), KEY_ON, SAMPLE_END, KEY_OFF, QUIETER(96), PAN(3), KEY_ON, SAMPLE_END, KEY_OFF, QUIETER(16), PAN(2),
	KEY_ON, SAMPLE_END, END
};

static const int16_t EFFECT_57[] =
{
	KEY_ON, HOLD(512), KEY_OFF, PITCH(0xEC0), KEY_ON, KEY_OFF, HOLD(640), INSTRUMENT(0x3AE2), PITCH(0xF60),
	PAN(4), KEY_ON, SAMPLE_END, END
};

static const int16_t EFFECT_58[] =
{
	LOOP(4), KEY_ON, SAMPLE_END, KEY_OFF, NEXT, KEY_ON, SAMPLE_END, END
};

static const int16_t EFFECT_5B[] =
{
	KEY_ON, KEY_OFF, SAMPLE_END, END
};

static const int16_t EFFECT_5C[] =
{
	KEY_ON, HOLD(64), KEY_OFF, HOLD(256), END
};

static const int16_t EFFECT_5D[] =
{
	KEY_ON, HOLD(128), KEY_OFF, HOLD(256), END
};

/* comes in, stays and goes, over and over all the while */
static const int16_t EFFECT_7A[] =
{
	KEY_ON, REPLAY, LOOP(96), HOLD(1), QUIETER(-1), NEXT, HOLD(2561), QUIETER(1), LOOP(126), HOLD(8), QUIETER(1),
	NEXT, END
};

/* the same, slower */
static const int16_t EFFECT_7C[] =
{
	KEY_ON, REPLAY, HOLD(1), QUIETER(-1), LOOP(63), HOLD(4), QUIETER(-1), NEXT, HOLD(4353), QUIETER(1), LOOP(126),
	HOLD(8), QUIETER(1), NEXT, END
};

/* stays and goes */
static const int16_t EFFECT_7E[] =
{
	KEY_ON, REPLAY, HOLD(1537), QUIETER(1), LOOP(126), HOLD(8), QUIETER(1), NEXT, END
};

/* goes on at the place it is told, until that is 0 */
static const int16_t EFFECT_7F[] =
{
	PLACE, KEY_ON, REPLAY, LOOP(FOREVER), HOLD(1), PLACE, NEXT, END
};

static const int16_t DRUM_1[] =
{
	KEY_ON, SLIDE(79, -0x20), HOLD(1), DONE
};

static const int16_t DRUM_2[] =
{
	KEY_ON, HOLD(255), DONE
};

static const int16_t DRUM_3[] =
{
	KEY_ON, HOLD(128), DONE
};

static const int16_t DRUM_FALL[] =
{
	KEY_ON, SLIDE(768, -0xC), DONE
};

static const int16_t DRUM_SLOW_FALL[] =
{
	KEY_ON, SLIDE(768, -0x2), DONE
};

static const int16_t DRUM_1_11[] =
{
	KEY_ON, SAMPLE_END, INSTRUMENT(0x50B1), KEY_ON, SAMPLE_END, INSTRUMENT(0x50B4), KEY_ON, DONE
};

static const int16_t DRUM_1_12[] =
{
	KEY_ON, SAMPLE_END, INSTRUMENT(0x50F1), KEY_ON, SAMPLE_END, INSTRUMENT(0x50F4), KEY_ON, DONE
};

/* ---- effects: instrument, pitch (0: its own), pan, volume off, wait, script (NULL: the sample once) ---- */

static const sound_event SYNTH_EFFECTS[NATIVE_SOUND_SYNTH_LAST] =
{
	{ 0x10BE, 0x0600, 0,   0,   0, EFFECT_01 },	/* 01 */
	{ 0x10BE, 0x0600, 0,   0,  48, EFFECT_01 },	/* 02 */
	{ 0x115D, 0x0F00, 0,   0,   0, EFFECT_03 },	/* 03 */
	{ 0x115D, 0x0F00, 0,   0,  16, EFFECT_03 },	/* 04 */
	{ 0x11D6, 0x0800, 0,   0,   0, EFFECT_05 },	/* 05 */
	{ 0x11D6,      0, 0,  32, 112, EFFECT_06 },	/* 06 */
	{ 0x1265, 0x1800, 0,   0,   0, EFFECT_07 },	/* 07 */
	{ 0x12C8,      0, 0,   0,   0, EFFECT_08 },	/* 08 */
	{ 0x12C8,      0, 0,   0,  12, EFFECT_08 },	/* 09 */
	{ 0x12C8,      0, 0,   0,   0, EFFECT_08 },	/* 0A */
	{ 0x12C8,      0, 0,   0,  12, EFFECT_08 },	/* 0B */
	{ 0x1351, 0x1300, 0,   0,   0, EFFECT_0C },	/* 0C */
	{ 0x1351, 0x1300, 0,   0,  16, EFFECT_0C },	/* 0D */
	{ 0x13EC, 0x1400, 0,   0,   0, EFFECT_0E },	/* 0E */
	{ 0x148C, 0x0C00, 0,   0,   0, EFFECT_0F },	/* 0F */
	{ 0x1509, 0x1000, 0,   0,   0, EFFECT_10 },	/* 10 */
	{ 0x1586, 0x1700, 0,   0,   0, EFFECT_11 },	/* 11 */
	{ 0x15F7, 0x0400, 0,   0,   0, EFFECT_12 },	/* 12 */
	{ 0x167F, 0x0700, 0,   0,   0, EFFECT_13 },	/* 13 */
	{ 0x176E, 0x0200, 0,   0,   0, EFFECT_14 },	/* 14 */
	{ 0x181A, 0x0400, 0,   0,   0, EFFECT_15 },	/* 15 */
	{ 0x18BF, 0x0600, 0,   0,   0, EFFECT_16 },	/* 16 */
	{ 0x18BF, 0x0600, 0,  10,  44, EFFECT_16 },	/* 17 */
	{ 0x193D, 0x0800, 0,   0,   0, EFFECT_18 },	/* 18 */
	{ 0x1999, 0x1300, 0,   0,   0, EFFECT_19 },	/* 19 */
	{ 0x1A0F,      0, 0,   0,   0, EFFECT_1A },	/* 1A */
	{ 0x1A76, 0x1400, 0,   0,   0, EFFECT_1B },	/* 1B */
	{ 0x1AE8, 0x1500, 0,   0,   0, EFFECT_1C },	/* 1C */
	{ 0x1B88, 0x1500, 0,   0,   0, EFFECT_1D },	/* 1D */
	{ 0x1C10, 0x1500, 0,   0,   0, EFFECT_1E },	/* 1E */
	{ 0x1C6C, 0x0D00, 0,   0,   0, EFFECT_1F },	/* 1F */
	{ 0x1CD0, 0x1700, 0,   0,   0, EFFECT_20 },	/* 20 */
	{ 0x1D42, 0x0600, 0,   0,   0, EFFECT_21 },	/* 21 */
	{ 0x1D8C, 0x1500, 0,   0,   0, EFFECT_22 },	/* 22 */
	{ 0x1DF3,      0, 0,   0,   0, EFFECT_23 },	/* 23 */
	{ 0x1E5A, 0x0B00, 0,   0,   0, EFFECT_24 },	/* 24 */
	{ 0x1ECE, 0x0B08, 0,   0,   8, EFFECT_24 },	/* 25 */
	{ 0x1F50, 0x1200, 0,   0,   0, EFFECT_26 },	/* 26 */
	{ 0x1FDE, 0x17D8, 0,   0,   0, EFFECT_27 },	/* 27 */
	{ 0x2052, 0x0600, 0,   0,   0, EFFECT_28 },	/* 28 */
	{ 0x20CB, 0x1400, 0,   0,   0, EFFECT_29 },	/* 29 */
	{ 0x214C, 0x1000, 0,   0,   0, EFFECT_2A },	/* 2A */
	{ 0x214C, 0x1000, 0,   0,  48, EFFECT_2A },	/* 2B */
	{ 0x21E7, 0x0C00, 0,   0,   0, EFFECT_2C },	/* 2C */
	{ 0x2288, 0x0C04, 0,   0,  32, EFFECT_2C },	/* 2D */
	{ 0x2337, 0x0C08, 0,   0,  64, EFFECT_2C },	/* 2E */
	{ 0x23E6, 0x1400, 0,   0,   0, EFFECT_2F },	/* 2F */
	{ 0x245C, 0x1200, 0,   0,   0, EFFECT_30 },	/* 30 */
	{ 0x245C, 0x1200, 0,   0,  80, EFFECT_30 },	/* 31 */
	{ 0x245C, 0x1200, 0,   0, 112, EFFECT_30 },	/* 32 */
	{ 0x24E8, 0x1208, 0,   0,   0, EFFECT_30 },	/* 33 */
	{ 0x2558, 0x0C00, 0,   0,   0, EFFECT_34 },	/* 34 */
	{ 0x25C1, 0x0C00, 0,   0,  32, EFFECT_34 },	/* 35 */
	{ 0x2638,      0, 0,   0,   0, EFFECT_36 },	/* 36 */
	{ 0x2694, 0x1500, 0,   0,   0, EFFECT_37 },	/* 37 */
	{ 0x26FE, 0x1000, 0,   0,   0, EFFECT_38 },	/* 38 */
};

/* 3F's, 00-3B: the voices, most of them */
static const sound_event VOICED_EFFECTS[NATIVE_SOUND_VOICED_COUNT] =
{
	{ 0x2EB5,      0, 4,   0,   0, NULL },	/* 00 */
	{ 0x2ED3,      0, 4,   0,   0, NULL },	/* 01 */
	{ 0x2EF1,      0, 4,   0,   0, NULL },	/* 02 */
	{ 0x2F0F,      0, 4,   0,   0, NULL },	/* 03 */
	{ 0x2F2D,      0, 4,   0,   0, NULL },	/* 04 */
	{ 0x2F4B,      0, 4,   0,   0, NULL },	/* 05 */
	{ 0x2F69,      0, 4,   0,   0, NULL },	/* 06 */
	{ 0x2F87,      0, 4,   0,   0, NULL },	/* 07 */
	{ 0x2FA5,      0, 4,   0,   0, NULL },	/* 08 */
	{ 0x2FC3,      0, 4,   0,   0, NULL },	/* 09 */
	{ 0x2FE1,      0, 4,   0,   0, NULL },	/* 0A */
	{ 0x2FFF,      0, 4,   0,   0, NULL },	/* 0B */
	{ 0x301D,      0, 4,   0,   0, NULL },	/* 0C */
	{ 0x303B,      0, 4,   0,   0, NULL },	/* 0D */
	{ 0x3059,      0, 4,   0,   0, NULL },	/* 0E */
	{ 0x3077,      0, 4,   0,   0, NULL },	/* 0F */
	{ 0x3095,      0, 4,   0,   0, NULL },	/* 10 */
	{ 0x30B3,      0, 4,   0,   0, NULL },	/* 11 */
	{ 0x30D1,      0, 4,   0,   0, NULL },	/* 12 */
	{ 0x30EF,      0, 4,   0,   0, NULL },	/* 13 */
	{ 0x310D,      0, 4,   0,   0, NULL },	/* 14 */
	{ 0x312B,      0, 4,   0,   0, NULL },	/* 15 */
	{ 0x3149,      0, 4,   0,   0, NULL },	/* 16 */
	{ 0x3167,      0, 4,   0,   0, NULL },	/* 17 */
	{ 0x3185,      0, 4,   0,   0, NULL },	/* 18 */
	{ 0x31A3,      0, 4,   0,   0, NULL },	/* 19 */
	{ 0x31C1,      0, 4,   0,   0, NULL },	/* 1A */
	{ 0x31DF,      0, 4,   0,   0, NULL },	/* 1B */
	{ 0x31FD,      0, 4,   0,   0, NULL },	/* 1C */
	{ 0x321B,      0, 4,   0,   0, NULL },	/* 1D */
	{ 0x3239,      0, 4,   0,   0, NULL },	/* 1E */
	{ 0x3257,      0, 4,   0,   0, NULL },	/* 1F */
	{ 0x3275,      0, 2,   0,   0, NULL },	/* 20 */
	{ 0x3293,      0, 3,   0,   0, NULL },	/* 21 */
	{ 0x32B1,      0, 5,   0,   0, NULL },	/* 22 */
	{ 0x32CF,      0, 6,   0,   0, NULL },	/* 23 */
	{ 0x32ED,      0, 2,   0,   0, NULL },	/* 24 */
	{ 0x330B,      0, 3,   0,   0, NULL },	/* 25 */
	{ 0x3329,      0, 5,   0,   0, NULL },	/* 26 */
	{ 0x3347,      0, 6,   0,   0, NULL },	/* 27 */
	{ 0x3365,      0, 4,   0,   0, NULL },	/* 28 */
	{ 0x3383,      0, 4,   0,   0, NULL },	/* 29 */
	{ 0x33A1,      0, 4,   0,   0, NULL },	/* 2A */
	{ 0x33BF,      0, 4,   0,   0, NULL },	/* 2B */
	{ 0x33DD, 0x0EA0, 4,   0,   0, NULL },	/* 2C */
	{ 0x3401, 0x0E40, 4,   0,   0, NULL },	/* 2D */
	{ 0x3425, 0x0EE0, 4,   0,   0, NULL },	/* 2E */
	{      0,      0, 0,   0,   0, NOTHING },	/* 2F */
	{ 0x344C, 0x0EE0, 4,   0,   0, NULL },	/* 30 */
	{ 0x3470, 0x0EE0, 4,   0,   0, NULL },	/* 31 */
	{ 0x3494, 0x0EE0, 4,   0,   0, NULL },	/* 32 */
	{ 0x34B8, 0x0EE0, 4,   0,   0, NULL },	/* 33 */
	{ 0x34DC, 0x0EF0, 4,   0,   0, NULL },	/* 34 */
	{ 0x3500, 0x0EF0, 4,   0,   0, NULL },	/* 35 */
	{ 0x3524, 0x0EF0, 4,   0,   0, NULL },	/* 36 */
	{ 0x3548, 0x0EF0, 4,   0,   0, NULL },	/* 37 */
	{ 0x356C,      0, 4,   0,   0, NULL },	/* 38 */
	{ 0x3596,      0, 4,   0,   0, NULL },	/* 39 */
	{ 0x35B4,      0, 4,   0,   0, NULL },	/* 3A */
	{ 0x35D2,      0, 4,   0,   0, NULL },	/* 3B */
};

static const sound_event SAMPLED_EFFECTS[0x40] =
{
	{ 0x36B0,      0, 4,   0,   0, EFFECT_40 },	/* 40 */
	{ 0x36B3,      0, 4,   0,   0, EFFECT_41 },	/* 41 */
	{ 0x36B6,      0, 4,   0,   0, EFFECT_42 },	/* 42 */
	{ 0x37C2,      0, 4,   0,   0, NULL },	/* 43 */
	{ 0x37E0,      0, 4,   0,   0, NULL },	/* 44 */
	{ 0x37FE,      0, 4,   0,   0, NULL },	/* 45 */
	{ 0x381C,      0, 4,   0,   0, EFFECT_46 },	/* 46 */
	{ 0x3847,      0, 4,   0,   0, NULL },	/* 47 */
	{ 0x3865,      0, 4,   0,   0, NULL },	/* 48 */
	{ 0x3883,      0, 4,   0,   0, NULL },	/* 49 */
	{ 0x38A1,      0, 4,   0,   0, NULL },	/* 4A */
	{ 0x38BF,      0, 4,   0,   0, NULL },	/* 4B */
	{ 0x38DD,      0, 4,   0,   0, NULL },	/* 4C */
	{ 0x38FB,      0, 4,   0,   0, NULL },	/* 4D */
	{ 0x3919,      0, 4,   0,   0, NULL },	/* 4E */
	{ 0x3937,      0, 4,   0,   0, NULL },	/* 4F */
	{ 0x3955, 0x0F00, 4, 127,   0, EFFECT_50 },	/* 50 */
	{ 0x39A1, 0x0F00, 4,   0,   0, NULL },	/* 51 */
	{ 0x39C5, 0x0F00, 4,   0,   0, EFFECT_52 },	/* 52 */
	{ 0x39FE,      0, 4,   0,   0, NULL },	/* 53 */
	{ 0x3A1C,      0, 6,   0,   0, EFFECT_54 },	/* 54 */
	{ 0x3A5E, 0x0E40, 4,   0,   0, NULL },	/* 55 */
	{ 0x3A82, 0x0E00, 0,   0,   0, EFFECT_56 },	/* 56 */
	{ 0x3ADF, 0x0F00, 4,   0,   0, EFFECT_57 },	/* 57 */
	{ 0x3B5F, 0x0FA0, 4,   0,   0, EFFECT_58 },	/* 58 */
	{ 0x3B90,      0, 4,   0,   0, NULL },	/* 59 */
	{ 0x3BAE,      0, 4,   0,   0, NULL },	/* 5A */
	{ 0x3BCC,      0, 4,   0,   0, EFFECT_5B },	/* 5B */
	{ 0x3BED, 0x0F40, 4,   0,   0, EFFECT_5C },	/* 5C */
	{ 0x3C26,      0, 4,   0,   0, EFFECT_5D },	/* 5D */
	{ 0x3C59,      0, 4,   0,   0, NULL },	/* 5E */
	{ 0x3C77,      0, 4,   0,   0, NULL },	/* 5F */
	{ 0x3C95,      0, 4,   0,   0, NULL },	/* 60 */
	{ 0x3CB3,      0, 4,   0,   0, NULL },	/* 61 */
	{ 0x3CD1,      0, 4,   0,   0, NULL },	/* 62 */
	{ 0x3CEF,      0, 4,   0,   0, NULL },	/* 63 */
	{ 0x3D0D,      0, 4,   0,   0, NULL },	/* 64 */
	{ 0x3D2B,      0, 4,   0,   0, NULL },	/* 65 */
	{ 0x3D49,      0, 4,   0,   0, NULL },	/* 66 */
	{ 0x3D67,      0, 4,   0,   0, NULL },	/* 67 */
	{ 0x3D85,      0, 4,   0,   0, NULL },	/* 68 */
	{ 0x3DA3,      0, 4,   0,   0, NULL },	/* 69 */
	{ 0x3DC1,      0, 4,   0,   0, NULL },	/* 6A */
	{ 0x3DDF,      0, 4,   0,   0, NULL },	/* 6B */
	{ 0x3DFD,      0, 4,   0,   0, NULL },	/* 6C */
	{ 0x3E1B,      0, 4,   0,   0, NULL },	/* 6D */
	{ 0x3E39,      0, 4,   0,   0, NULL },	/* 6E */
	{ 0x3E57,      0, 4,   0,   0, NULL },	/* 6F */
	{ 0x3E75,      0, 4,   0,   0, NULL },	/* 70 */
	{ 0x3E93,      0, 4,   0,   0, NULL },	/* 71 */
	{ 0x3EB1,      0, 4,   0,   0, NULL },	/* 72 */
	{ 0x3ECF,      0, 4,   0,   0, NULL },	/* 73 */
	{ 0x3EED,      0, 4,   0,   0, NULL },	/* 74 */
	{ 0x3F0B,      0, 4,   0,   0, NULL },	/* 75 */
	{ 0x3F29,      0, 4,   0,   0, NULL },	/* 76 */
	{ 0x3F47,      0, 4,   0,   0, EFFECT_5D },	/* 77 */
	{      0,      0, 0,   0,   0, NOTHING },	/* 78 */
	{ 0x3F7D,      0, 4,   0,   0, NULL },	/* 79 */
	{ 0x3F9B,      0, 4,  96,   0, EFFECT_7A },	/* 7A */
	{ 0x402E,      0, 4,   0,   0, NULL },	/* 7B */
	{ 0x404C,      0, 4,  64,   0, EFFECT_7C },	/* 7C */
	{ 0x40DF,      0, 4,   0,   0, NULL },	/* 7D */
	{ 0x40FD,      0, 4,   0,   0, EFFECT_7E },	/* 7E */
	{ 0x4165,      0, 0,   0,   0, EFFECT_7F },	/* 7F */
};

/* ---- drums: a kit's, by the note (1 to 15) ---- */

#define KIT_DRUMS       15
#define SYNTH_KITS      1
#define SAMPLE_KITS     11

static const sound_event SYNTH_DRUMS[SYNTH_KITS][KIT_DRUMS] =
{
	{
		{ 0x49AC, 0x0D00, 0,   0,   0, DRUM_1 },	/* 1 */
		{ 0x49FF, 0x0C70, 0,   0,   0, DRUM_2 },	/* 2 */
		{ 0x4A38, 0x0E00, 0,   0,   0, DRUM_3 },	/* 3 */
		{ 0x4A71, 0x0E00, 0,   0,   0, DRUM_3 },	/* 4 */
		{ 0x4AAA, 0x0E00, 0,   0,   0, DRUM_FALL },	/* 5 */
		{ 0x4B0D, 0x0D00, 0,   0,   0, DRUM_FALL },	/* 6 */
		{ 0x4B70, 0x0C00, 0,   0,   0, DRUM_FALL },	/* 7 */
		{ 0x4BD3, 0x0900, 0,   0,   0, DRUM_SLOW_FALL },	/* 8 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 9 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 10 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 11 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 12 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 13 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 14 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 15 */
	}
};

static const sound_event SAMPLE_DRUMS[SAMPLE_KITS][KIT_DRUMS] =
{
	{	/* kit 1 */
		{ 0x4FCE,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x4FE2,      0, 3,   0,   0, NULL },	/* 2 */
		{ 0x4FF6, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x5010, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x502A, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x5044, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x505E,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x5072,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x5086,      0, 1,   0,   0, NULL },	/* 9 */
		{ 0x509A,      0, 6,   0,   0, NULL },	/* 10 */
		{ 0x50AE,      0, 6,   0,   0, DRUM_1_11 },	/* 11 */
		{ 0x50EE,      0, 2,   0,  16, DRUM_1_12 },	/* 12 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 13 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 14 */
		{ 0x513F,      0, 4,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 2 */
		{ 0x5153,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x5167,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x517B, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x5195, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x51AF, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x51C9, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x51E3,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x51F7,      0, 4,   0,   0, NULL },	/* 8 */
		{ 0x520B,      0, 7,   0,   0, NULL },	/* 9 */
		{ 0x521F,      0, 1,   0,   0, NULL },	/* 10 */
		{ 0x5233,      0, 6,   0,   0, NULL },	/* 11 */
		{ 0x5247,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x525B,      0, 3,   0,   0, NULL },	/* 13 */
		{ 0x526F,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x5283,      0, 3,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 3 */
		{ 0x5297,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x52AB,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x52BF, 0x0F40, 4,   0,   0, NULL },	/* 3 */
		{ 0x52D9, 0x0F20, 3,   0,   0, NULL },	/* 4 */
		{ 0x52F3, 0x0F00, 6,   0,   0, NULL },	/* 5 */
		{ 0x530D, 0x0EE0, 5,   0,   0, NULL },	/* 6 */
		{ 0x5327,      0, 7,   0,   0, NULL },	/* 7 */
		{ 0x533B,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x534F,      0, 1,   0,   0, NULL },	/* 9 */
		{ 0x5363,      0, 5,   0,   0, NULL },	/* 10 */
		{ 0x5377,      0, 3,   0,   0, NULL },	/* 11 */
		{ 0x538B,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x539F,      0, 6,   0,   0, NULL },	/* 13 */
		{ 0x53B3,      0, 3,   0,   0, NULL },	/* 14 */
		{ 0x53C7,      0, 5,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 4 */
		{ 0x53DB,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x53EF,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5403,      0, 6,   0,   0, NULL },	/* 3 */
		{ 0x5417, 0x0F20, 2,   0,   0, NULL },	/* 4 */
		{ 0x5431, 0x0F00, 6,   0,   0, NULL },	/* 5 */
		{ 0x544B, 0x0EE0, 3,   0,   0, NULL },	/* 6 */
		{ 0x5465,      0, 7,   0,   0, NULL },	/* 7 */
		{ 0x5479,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x548D,      0, 1,   0,   0, NULL },	/* 9 */
		{ 0x54A1,      0, 5,   0,   0, NULL },	/* 10 */
		{ 0x54B5,      0, 3,   0,   0, NULL },	/* 11 */
		{ 0x54C9,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x54DD,      0, 6,   0,   0, NULL },	/* 13 */
		{ 0x54F1,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x5505,      0, 4,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 5 */
		{ 0x5519,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x552D,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5541, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x555B, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x5575, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x558F, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x55A9,      0, 1,   0,   0, NULL },	/* 7 */
		{ 0x55BD,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x55D1,      0, 7,   0,   0, NULL },	/* 9 */
		{ 0x55E5,      0, 3,   0,   0, NULL },	/* 10 */
		{ 0x55F9,      0, 6,   0,   0, NULL },	/* 11 */
		{ 0x560D,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x5621,      0, 3,   0,   0, NULL },	/* 13 */
		{ 0x5635,      0, 5,   0,   0, NULL },	/* 14 */
		{ 0x5649,      0, 3,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 6 */
		{ 0x565D,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x5671,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5685, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x569F, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x56B9, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x56D3, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x56ED,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x5701,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x5715,      0, 1,   0,   0, NULL },	/* 9 */
		{ 0x5729,      0, 4,   0,   0, NULL },	/* 10 */
		{ 0x573D,      0, 2,   0,   0, NULL },	/* 11 */
		{ 0x5751,      0, 3,   0,   0, NULL },	/* 12 */
		{ 0x5765,      0, 5,   0,   0, NULL },	/* 13 */
		{ 0x5779,      0, 5,   0,   0, NULL },	/* 14 */
		{ 0x578D,      0, 3,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 7 */
		{ 0x57A1,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x57B5,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x57C9,      0, 6,   0,   0, NULL },	/* 3 */
		{ 0x57DD, 0x0F20, 2,   0,   0, NULL },	/* 4 */
		{ 0x57F7, 0x0F00, 6,   0,   0, NULL },	/* 5 */
		{ 0x5811, 0x0EE0, 3,   0,   0, NULL },	/* 6 */
		{ 0x582B,      0, 7,   0,   0, NULL },	/* 7 */
		{ 0x583F,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x5853,      0, 1,   0,   0, NULL },	/* 9 */
		{ 0x5867,      0, 5,   0,   0, NULL },	/* 10 */
		{ 0x587B,      0, 3,   0,   0, NULL },	/* 11 */
		{ 0x588F,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x58A3,      0, 6,   0,   0, NULL },	/* 13 */
		{ 0x58B7,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x58CB,      0, 4,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 8 */
		{ 0x58DF,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x58F3,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5907, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x5921, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x593B, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x5955, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x596F,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x5983,      0, 4,   0,   0, NULL },	/* 8 */
		{ 0x5997,      0, 7,   0,   0, NULL },	/* 9 */
		{ 0x59AB,      0, 1,   0,   0, NULL },	/* 10 */
		{ 0x59BF,      0, 6,   0,   0, NULL },	/* 11 */
		{ 0x59D3,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x59E7,      0, 3,   0,   0, NULL },	/* 13 */
		{ 0x59FB,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x5A0F,      0, 3,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 9 */
		{ 0x5A23,      0, 3,   0,   0, NULL },	/* 1 */
		{ 0x5A37,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5A4B,      0, 2,   0,   0, NULL },	/* 3 */
		{ 0x5A5F,      0, 5,   0,   0, NULL },	/* 4 */
		{ 0x5A73,      0, 6,   0,   0, NULL },	/* 5 */
		{ 0x5A87,      0, 5,   0,   0, NULL },	/* 6 */
		{ 0x5A9B,      0, 3,   0,   0, NULL },	/* 7 */
		{ 0x5AAF,      0, 5,   0,   0, NULL },	/* 8 */
		{ 0x5AC3,      0, 2,   0,   0, NULL },	/* 9 */
		{ 0x5AD7,      0, 6,   0,   0, NULL },	/* 10 */
		{ 0x5AEB,      0, 2,   0,   0, NULL },	/* 11 */
		{ 0x5AFF,      0, 7,   0,   0, NULL },	/* 12 */
		{ 0x5B13,      0, 4,   0,   0, NULL },	/* 13 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 14 */
		{      0,      0, 0,   0,   0, NOTHING_STRUCK },	/* 15 */
	},
	{	/* kit 10 */
		{ 0x5B2A,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x5B3E,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5B52, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x5B6C, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x5B86, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x5BA0, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x5BBA,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x5BCE,      0, 4,   0,   0, NULL },	/* 8 */
		{ 0x5BE2,      0, 7,   0,   0, NULL },	/* 9 */
		{ 0x5BF6,      0, 1,   0,   0, NULL },	/* 10 */
		{ 0x5C0A,      0, 6,   0,   0, NULL },	/* 11 */
		{ 0x5C1E,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x5C32,      0, 3,   0,   0, NULL },	/* 13 */
		{ 0x5C46,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x5C5A,      0, 3,   0,   0, NULL },	/* 15 */
	},
	{	/* kit 11 */
		{ 0x5C6E,      0, 4,   0,   0, NULL },	/* 1 */
		{ 0x5C82,      0, 4,   0,   0, NULL },	/* 2 */
		{ 0x5C96, 0x0F40, 7,   0,   0, NULL },	/* 3 */
		{ 0x5CB0, 0x0F20, 4,   0,   0, NULL },	/* 4 */
		{ 0x5CCA, 0x0F00, 1,   0,   0, NULL },	/* 5 */
		{ 0x5CE4, 0x0EE0, 7,   0,   0, NULL },	/* 6 */
		{ 0x5CFE,      0, 6,   0,   0, NULL },	/* 7 */
		{ 0x5D12,      0, 4,   0,   0, NULL },	/* 8 */
		{ 0x5D26,      0, 7,   0,   0, NULL },	/* 9 */
		{ 0x5D3A,      0, 1,   0,   0, NULL },	/* 10 */
		{ 0x5D4E,      0, 6,   0,   0, NULL },	/* 11 */
		{ 0x5D62,      0, 2,   0,   0, NULL },	/* 12 */
		{ 0x5D76,      0, 3,   0,   0, NULL },	/* 13 */
		{ 0x5D8A,      0, 4,   0,   0, NULL },	/* 14 */
		{ 0x5D9E,      0, 3,   0,   0, NULL },	/* 15 */
	}
};

/* ---- which one is a request's ---- */

const sound_event *script_synth_effect(uint8_t sound)
{
	return sound >= NATIVE_SOUND_SYNTH_FIRST && sound <= NATIVE_SOUND_SYNTH_LAST
		? &SYNTH_EFFECTS[sound - NATIVE_SOUND_SYNTH_FIRST] : NULL;
}

const sound_event *script_voiced_effect(uint8_t index)
{
	return index < NATIVE_SOUND_VOICED_COUNT ? &VOICED_EFFECTS[index] : NULL;
}

const sound_event *script_sampled_effect(uint8_t sound)
{
	return sound >= NATIVE_SOUND_SAMPLED_FIRST && sound <= NATIVE_SOUND_PLACED
		? &SAMPLED_EFFECTS[sound - NATIVE_SOUND_SAMPLED_FIRST] : NULL;
}

bool script_has_kit(bool samples, uint8_t kit)
{
	return kit >= 1 && kit <= (samples ? SAMPLE_KITS : SYNTH_KITS);
}

const sound_event *script_synth_drum(uint8_t kit, uint8_t drum)
{
	return &SYNTH_DRUMS[kit - 1][drum - 1];
}

const sound_event *script_sample_drum(uint8_t kit, uint8_t drum)
{
	return &SAMPLE_DRUMS[kit - 1][drum - 1];
}

/* ---- every instrument they name ---- */

static bool event_instruments(const sound_event *event, bool sample, bool (*each)(bool sample, uint16_t number))
{
	const int16_t *at = event->script;

	if (event->instrument && !each(sample, event->instrument))
		return false;
	for (; at && *at != OP_END && *at != OP_DONE; at += 1 + VALUES[*at])
		if (*at == OP_INSTRUMENT && !each(sample, (uint16_t)at[1]))
			return false;
	return true;
}

bool script_instruments(bool (*each)(bool sample, uint16_t number))
{
	for (int index = 0; index < (int)NATIVE_SOUND_SYNTH_LAST; index++)
		if (!event_instruments(&SYNTH_EFFECTS[index], false, each))
			return false;
	for (int index = 0; index < (int)NATIVE_SOUND_VOICED_COUNT; index++)
		if (!event_instruments(&VOICED_EFFECTS[index], true, each))
			return false;
	for (int index = 0; index < 0x40; index++)
		if (!event_instruments(&SAMPLED_EFFECTS[index], true, each))
			return false;
	for (int kit = 0; kit < SYNTH_KITS; kit++)
		for (int drum = 0; drum < KIT_DRUMS; drum++)
			if (!event_instruments(&SYNTH_DRUMS[kit][drum], false, each))
				return false;
	for (int kit = 0; kit < SAMPLE_KITS; kit++)
		for (int drum = 0; drum < KIT_DRUMS; drum++)
			if (!event_instruments(&SAMPLE_DRUMS[kit][drum], true, each))
				return false;
	return true;
}

/* ---- running one ---- */

static void start(sound_voice *voice, const sound_event *event, const int16_t *plain)
{
	voice->event = event;
	voice->script = event->script ? event->script : plain;
	voice->begun = false;
	voice->wait = 0;
	voice->slide_left = 0;
	voice->depth = 0;
	voice->replays = false;
	voice->work = VOICE_SCRIPT;
}

void script_start(sound_voice *voice, const sound_event *event)
{
	start(voice, event, ONCE);
}

void script_start_drum(sound_voice *voice, const sound_event *event)
{
	start(voice, event, STRUCK);
}

static void take_instrument(sound_voice *voice, uint16_t number)
{
	if (voice_samples(voice))
		voice_set_sample(voice, bank_sample(number));
	else
		voice_set_synth(voice, bank_synth(number));
}

/* The event's instrument, pitch and pan: once its wait is over */
static void begin(sound_voice *voice)
{
	const sound_event *event = voice->event;

	voice->event = NULL;
	if (!event->instrument)
		return;
	take_instrument(voice, event->instrument);
	if (event->pitch)
		voice_set_pitch(voice, event->pitch);
	if (event->pan)
		voice_set_pan(voice, event->pan);
}

void script_tick(sound_voice *voice)
{
	if (!voice->begun)
	{
		voice->begun = true;
		if (voice->event->quieter)
			voice_set_volume(voice, voice->event->quieter);
		voice->wait = voice->event->wait;
		if (voice->wait)
			return;
	}
	if (voice->replays && !voice->sample.playing)
	{
		voice_key_off(voice);
		voice_key_on(voice);
	}
	if (voice->slide_left)
	{
		voice_set_pitch(voice, (uint16_t)(voice->pitch + voice->slide));
		if (--voice->slide_left)
			return;
	}
	else if (voice->wait && --voice->wait)
		return;
	if (voice->event)
		begin(voice);
	for (;;)
	{
		const int16_t *at = voice->script;
		const int16_t value = VALUES[*at] ? at[1] : 0;

		voice->script = at + 1 + VALUES[*at];
		switch (*at)
		{
		case OP_END:
			voice_stop(voice);
			return;
		case OP_DONE:
			voice->work = VOICE_FREE;
			return;
		case OP_INSTRUMENT:
			take_instrument(voice, (uint16_t)value);
			break;
		case OP_PITCH:
			voice_set_pitch(voice, (uint16_t)value);
			break;
		case OP_ADD:
			voice_set_pitch(voice, (uint16_t)(voice->pitch + value));
			break;
		case OP_SHIFT:
			voice->pitch = (uint16_t)(voice->pitch + value);
			break;
		case OP_SLIDE:
			voice->slide_left = (uint16_t)value;
			voice->slide = at[2];
			return;
		case OP_HOLD:
			voice->wait = (uint16_t)value;
			return;
		case OP_KEY_ON:
			voice_key_on(voice);
			break;
		case OP_KEY_OFF:
			voice_key_off(voice);
			break;
		case OP_QUIETER:
			voice_set_volume(voice, (uint8_t)(voice->volume + value));
			break;
		case OP_PAN:
			voice_set_pan(voice, (uint8_t)value);
			break;
		case OP_LOOP:
			voice->loops[voice->depth].start = voice->script;
			voice->loops[voice->depth].left = (uint16_t)value;
			voice->depth++;
			break;
		case OP_NEXT:
			if (voice->loops[voice->depth - 1].left == 1)
				voice->depth--;
			else
			{
				if (voice->loops[voice->depth - 1].left)
					voice->loops[voice->depth - 1].left--;
				voice->script = voice->loops[voice->depth - 1].start;
			}
			break;
		case OP_SAMPLE_END:
			if (voice->sample.playing)
			{
				voice->script = at;
				return;
			}
			break;
		case OP_REPLAY:
			voice->replays = true;
			break;
		default:
			/* PLACE */
			if (!voice->place)
			{
				voice_stop(voice);
				return;
			}
			voice_set_pan(voice, sound_bank.places[voice->place - 1].pan);
			voice_set_volume(voice, sound_bank.places[voice->place - 1].volume);
			break;
		}
	}
}
