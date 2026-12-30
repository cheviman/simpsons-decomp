/**
 *    Name:        support.h
 *    Description: what the decompiled game (src/) uses besides its own C: its memory, its data from the assets, its
 *                 screen, its cabinet, its sound, its frames, and the arithmetic C does not spell out
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The memory (game/memory.h) is known by its places, the 16-bit numbers the game's links are. The generated ram.h
 *    declares its variables as one structure, struct work_ram, whose fields the C reaches by name (ram.game_mode), and
 *    the records as pointers to structures. A little-endian computer keeps the memory the other way round, so that a
 *    value of the game's at any place is a plain value of the computer's; a big-endian one keeps it in the order of
 *    the places. The structures declare their fields in both orders (GAME_BIG_ENDIAN), and what else depends on the
 *    order has a name, so that the C is the same for both: ELEMENT an element of an array, AFTER the record so many
 *    places on, ADDRESS a pointer's place (the links in the memory stay places), ACROSS16 the 16 bits that go past a
 *    variable. The program's data, below, is in the computer's order too (data_record and the loader of the tables,
 *    game_program.c). The build turns strict aliasing off for this code.
 *
 *    The program's data is its assets' (game/assets.h). A table the C reads by name is NAME[i], a copy the loader makes of
 *    it with each element in the computer's byte order, or with a pointer to what each says the place of (src/table.c's
 *    registries give their places and what their elements are). What the program keeps the place of in its variables, or in
 *    another record, is read by that place, and the C says whose data it is of where that takes more than the place:
 *    LIST_OF(TEXT_DATA, uint8_t, place). No read depends on which bank the game's variables say is chosen.
 *
 *    The screen is game/screen.h's: the game puts a tile, a colour, a scroll on it by the numbers it knows them by.
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include "game/cabinet.h"
#include "game/memory.h"
#include "game/screen.h"
#include "konami/ops.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

/* A function the runtime has its own for (runtime/replaced.txt): tools/decompile.py writes its definition as
   BOARD_ORIGINAL(name), which keeps the original, for reading, as original_name (src/board/) */
#define BOARD_ORIGINAL(name) original_##name

/* ---- the memory ---- */

/* The structure of 'size' bytes at a place: ram.h declares its fields in both byte orders */
#define ram_at(place, size) memory_at((uint16_t)(place), (uint32_t)(size))

/* The place of the record or variable 'pointer' points at */
#define ADDRESS(pointer) memory_place((pointer), (uint32_t)sizeof(*(pointer)))

/* The record 'n' places after the one 'record' points at (n negative: before it). It goes by the place, so that it
   may leave the variables */
#define AFTER(record, n) \
	((__typeof__(record))memory_at((uint16_t)(memory_place((record), (uint32_t)sizeof(*(record))) \
		+ (uint32_t)(n) * (uint32_t)sizeof(*(record))), (uint32_t)sizeof(*(record))))

/* Element 'i' of an array field of struct work_ram, as an lvalue. 'i' is a 16-bit distance with its sign, which may
   leave the array for its neighbours in the memory: the place is worked out as a number, so that the compiler
   takes it for no element of the array. A little-endian computer has the elements from the last */
#if GAME_BIG_ENDIAN
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(int16_t)(i))
#else
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(sizeof(array) / sizeof((array)[0])) - 1 - (intptr_t)(int16_t)(i))
#endif
#define GAME_ELEMENT_PLACE(array, i) \
	((uintptr_t)&(array) + (uintptr_t)(GAME_ELEMENT_AT(array, i) * (intptr_t)sizeof((array)[0])))
#if defined(__GNUC__)
/* (the structure is packed: an element may be at any address, which the type says for a processor that minds) */
#define ELEMENT(array, i) \
	(*__extension__({ \
		typedef __typeof__((array)[0]) game_element __attribute__((__aligned__(1))); \
		(game_element *)GAME_ELEMENT_PLACE(array, i); \
	}))
#else
#define ELEMENT(array, i) (*(__typeof__(&(array)[0]))GAME_ELEMENT_PLACE(array, i))
#endif

/* The 16 bits that start 'b' bytes into 'variable' in the order of the places (b may be negative, or run past its
   end), as an lvalue. Through a packed structure: the place may be odd */
#pragma pack(push, 1)
struct game_across16
{
	uint16_t value;
};
#pragma pack(pop)
#if GAME_BIG_ENDIAN
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)(b))
#else
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)sizeof(variable) - (intptr_t)(b) - 2)
#endif
#define ACROSS16(variable, b) \
	(((struct game_across16 *)((uintptr_t)&(variable) + (uintptr_t)GAME_ACROSS16_AT(variable, b)))->value)

/* The high and the low byte of a 16-bit variable, as an lvalue */
#if GAME_BIG_ENDIAN
#define HIGH_BYTE(variable) (((uint8_t *)&(variable))[0])
#define LOW_BYTE(variable) (((uint8_t *)&(variable))[1])
#else
#define HIGH_BYTE(variable) (((uint8_t *)&(variable))[1])
#define LOW_BYTE(variable) (((uint8_t *)&(variable))[0])
#endif

/* Does not compile where 'field' of struct work_ram (ram.h: the memory from MEMORY_RAM_START to 5FFF, in the order of
   the places) is not at its place on this computer */
#if GAME_BIG_ENDIAN
#define GAME_WORK_RAM_OFFSET(field, place) ((size_t)((place) - MEMORY_RAM_START))
#else
#define GAME_WORK_RAM_OFFSET(field, place) \
	((size_t)(MEMORY_DATA - (place)) - sizeof(((struct work_ram *)0)->field))
#endif
#define WORK_RAM_PLACE(field, place) \
	_Static_assert(offsetof(struct work_ram, field) == GAME_WORK_RAM_OFFSET(field, place), \
		#field " is not at its place in the memory")

/* ---- the program's data ---- */

/* The data at a place the program holds: the assets' byte there, or the memory's where the place is one of the memory's.
   The places of 6000-7FFF are of many data, those of each of the program's banks: a read of them says whose (DATA_OF,
   LIST_OF), and what reads one without saying it stops the program, as where the assets have none (the program's code) */
const uint8_t *data_at(uint32_t place);

/* The same for a place from MEMORY_DATA on, NULL where the assets have none and at 6000-7FFF */
const uint8_t *program_data(uint32_t place);

static inline uint32_t data8(uint32_t place)
{
	return *data_at(place);
}

static inline uint32_t data16(uint32_t place)
{
	return (uint32_t)*data_at(place) << 8 | *data_at((place + 1u) & 0xFFFFu);
}

/* A record of the program's data that is always there (8000-FFFF), at a place the program holds: its 'size' bytes in the
   computer's order, as the memory's structures. The pointer lasts, but to a word of the memory's */
const void *data_record(uint32_t place, uint32_t size);

/* The same where the C goes on from it to the ones after it, or before it: the program's data only */
const void *data_list(uint32_t place, uint32_t size);
#define DATA_LIST(type, place) ((const type *)data_list((place), (uint32_t)sizeof(type)))

/* The same of a place that can be one of 6000-7FFF: 'data' says which of the program's data that has there, by its number
   (ram.h names them), DATA_ALWAYS_THERE that it is of 8000-FFFF */
#define DATA_ALWAYS_THERE 0xFFFFFFFFu
const void *data_record_of(uint32_t data, uint32_t place, uint32_t size);
const void *data_list_of(uint32_t data, uint32_t place, uint32_t size);
#define DATA_OF(data, type, place) ((const type *)data_record_of((data), (place), (uint32_t)sizeof(type)))
#define LIST_OF(data, type, place) ((const type *)data_list_of((data), (place), (uint32_t)sizeof(type)))

/* ... of the same data a pointer the C has is into: a record that holds the place of another */
const void *data_record_beside(const void *pointer, uint32_t place, uint32_t size);
#define DATA_BESIDE(pointer, type, place) \
	((const type *)data_record_beside((pointer), (place), (uint32_t)sizeof(type)))

/* The place the program holds for the byte of its data a pointer is at, one data_list gave or one gone on from it: what
   the game's state keeps of where it is in the data, as a story's script */
uint16_t data_place(const void *pointer);

/* A record where such a pointer is: a child's record in a story's script */
const void *data_record_at(const void *pointer, uint32_t size);
#define DATA_AT(type, pointer) ((const type *)data_record_at((pointer), (uint32_t)sizeof(type)))

/* A word of the program's data in a list of bytes: its high byte is the first */
static inline uint32_t data_word(const uint8_t *bytes)
{
	return (uint32_t)bytes[0] << 8 | bytes[1];
}

#define DATA8(place)   data8(place)
#define DATA16(place)  data16(place)
#define DATA8S(place)  ((int8_t)data8(place))
#define DATA16S(place) ((int16_t)data16(place))

/* A table the C reads by name (the registry, src/table.c): its name, its place in the program (the assets'), the
   pointer the loader sets to its data, the bytes of its elements, which that has in the computer's order, and how many
   bytes the C reads of it (0: it goes by an index, or on from it, to where the data ends) */
typedef struct
{
	const char *name;
	uint32_t place;
	const void **data;
	uint32_t element;
	uint32_t length;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* A table of the program's whose entries are places of its data, which the C has as pointers: its name, its place, the
   pointer the loader sets to them, which data those of 6000-7FFF are of, the bytes of what each is at, and whether others
   follow it there (data_list) */
typedef struct
{
	const char *name;
	uint32_t place;
	const void **data;
	uint32_t of;
	uint32_t element;
	bool list;
} game_pointer_table;

extern const game_pointer_table game_pointer_tables[];
extern const size_t game_pointer_table_count;

/* A table read with another width than its elements': 'offset' bytes into it, as the program has it */
#define TABLE8(table, offset)  DATA8(table##_ADDRESS + (offset))
#define TABLE16(table, offset) DATA16(table##_ADDRESS + (offset))

/* The start of the banks' window (6000-7FFF): where it reads data each bank holds at the same place (an animation bank's
   set index), of the bank a table gives */
#define BANK_WINDOW 0x6000u

/* A place in the 256-byte page 'base' points into, 'low' bytes from its start */
#define IN_PAGE(base, low) (((base) & ~0xFFu) | (low))

/* ---- the memory by places worked out as numbers ---- */

/* (a byte may be one of the program's data; a value of 16 bits may be at an odd place) */
static inline uint32_t byte_at(uint32_t place)
{
	place &= 0xFFFFu;
	return place < MEMORY_DATA ? *memory_byte(place) : *data_at(place);
}

static inline uint32_t word_at(uint32_t place)
{
	const uint32_t high = byte_at(place);

	return high << 8 | byte_at(place + 1u);
}

/* (nothing is written over the program's data) */
static inline void put_byte(uint32_t place, uint32_t value)
{
	place &= 0xFFFFu;
	if (place < MEMORY_DATA)
		*memory_byte(place) = (uint8_t)value;
}

static inline void put_word(uint32_t place, uint32_t value)
{
	put_byte(place, value >> 8);
	put_byte(place + 1u, value);
}

/* One after another, up: a copy over itself, one place on, spreads the first byte */
static inline void copy_bytes(uint32_t to, uint32_t from, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(to++, byte_at(from++));
}

static inline void fill_bytes(uint32_t place, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(place++, value);
}

static inline void fill_words(uint32_t place, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--, place += 2u)
		put_word(place, value);
}

/* The bytes from one field to another, both of them included, wherever the computer has the first one */
static inline void clear_between(void *first, size_t first_size, void *last, size_t last_size)
{
	uint8_t *one = (uint8_t *)first, *other = (uint8_t *)last;

	if (one < other)
		memset(one, 0, (size_t)(other - one) + last_size);
	else
		memset(other, 0, (size_t)(one - other) + first_size);
}

/* A record's fields cleared, from one to another in the order of their places */
#define CLEAR_FIELDS(record, first, last) \
	clear_between(&(record)->first, sizeof((record)->first), &(record)->last, sizeof((record)->last))

/* The same fields of a record, given to another of its kind */
static inline void copy_between(void *to_first, void *to_last, const void *first, size_t first_size, const void *last,
	size_t last_size)
{
	const uint8_t *one = (const uint8_t *)first, *other = (const uint8_t *)last;

	if (one < other)
		memmove(to_first, one, (size_t)(other - one) + last_size);
	else
		memmove(to_last, other, (size_t)(one - other) + first_size);
}

#define COPY_FIELDS(to, from, first, last) \
	copy_between(&(to)->first, &(to)->last, &(from)->first, sizeof((from)->first), &(from)->last, sizeof((from)->last))

/* a word of the sprites' list, by its place (MEMORY_SPRITES on) */
static inline void put_sprite_word(uint32_t place, uint32_t word)
{
	put_word(place, word);
}

/* Bytes of the program's data, by the pointer to them, written from a place on */
static inline void put_bytes(uint32_t place, const uint8_t *bytes, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(place++, *bytes++);
}

/* ---- the screen (game/screen.h) ---- */

/* What the game has on its screen. The tiles' colours are the memory's (0000-17FF): the runtime takes them from there
   when it draws the screen, and the ones here are old in between */
extern struct screen game_screen;

/* A tile is known by its place: the text layer's are 2000-27FF, A's 2800-2FFF, B's 3000-37FF; the next one is at its
   right, the row below 0x40 further. Its colour is in the memory, TILE_TO_COLOUR before. Past the layers there are no
   tiles, and what is there is the memory's */
#define TILE_PLACES    0x2000u
#define TILE_TO_COLOUR 0x2000u

static inline uint8_t *tile_byte(uint32_t place)
{
	const uint32_t tile = (place & 0xFFFFu) - TILE_PLACES;

	return tile < (uint32_t)LAYERS * LAYER_TILES ? &game_screen.layer[tile / LAYER_TILES].tile[tile % LAYER_TILES] : NULL;
}

static inline uint32_t tile_at(uint32_t place)
{
	const uint8_t *tile = tile_byte(place);

	return tile ? *tile : byte_at(place);
}

static inline void put_tile(uint32_t place, uint32_t tile)
{
	uint8_t *there = tile_byte(place);

	if (there)
		*there = (uint8_t)tile;
	else
		put_byte(place, tile);
}

/* two tiles side by side, a byte each, the left one the high one */
static inline void put_two_tiles(uint32_t place, uint32_t tiles)
{
	put_tile(place, tiles >> 8);
	put_tile(place + 1u, tiles);
}

static inline void fill_tiles(uint32_t place, uint32_t tile, uint32_t count)
{
	for (; count != 0u; count--)
		put_tile(place++, tile);
}

static inline void copy_tiles(uint32_t place, uint32_t from, uint32_t count)
{
	for (; count != 0u; count--)
		put_tile(place++, byte_at(from++));
}

/* a tile's colour, by the tile's place */
static inline uint32_t tile_colour_at(uint32_t place)
{
	return byte_at(place - TILE_TO_COLOUR);
}

static inline void put_tile_colour(uint32_t place, uint32_t colour)
{
	put_byte(place - TILE_TO_COLOUR, colour);
}

/* the colours of two tiles side by side, a byte each, the left one's the high one */
static inline uint32_t two_tile_colours_at(uint32_t place)
{
	return tile_colour_at(place) << 8 | tile_colour_at(place + 1u);
}

static inline void put_two_tile_colours(uint32_t place, uint32_t colours)
{
	put_word(place - TILE_TO_COLOUR, colours);
}

/* the tile of a cell with nothing in it */
#define BLANK_TILE 0x10u

/* a cell of the screen: its tile and the colour it has */
static inline void draw_tile(uint32_t place, uint32_t tile, uint32_t colour)
{
	put_tile_colour(place, colour);
	put_tile(place, tile);
}

static inline void erase_tile(uint32_t place)
{
	draw_tile(place, BLANK_TILE, 0u);
}

/* so many cells, from one on to its right: the same in all of them, nothing, or another colour */
static inline void repeat_tile(uint32_t place, uint32_t tile, uint32_t colour, uint32_t count)
{
	for (; count != 0u; count--)
		draw_tile(place++, tile, colour);
}

static inline void erase_tiles(uint32_t place, uint32_t count)
{
	repeat_tile(place, BLANK_TILE, 0u, count);
}

static inline void colour_tiles(uint32_t place, uint32_t colour, uint32_t count)
{
	for (; count != 0u; count--)
		put_tile_colour(place++, colour);
}

/* The palette: a colour each two places, 0000-0FFF (past them, the memory: the tiles' colours) */
#define PALETTE_PLACES (2u * SCREEN_COLOURS)

/* the first half of a colour (an even place) or the second */
static inline void set_palette_byte(uint32_t place, uint32_t half)
{
	uint16_t *colour;

	place &= 0xFFFFu;
	if (place >= PALETTE_PLACES)
	{
		put_byte(place, half);
		return;
	}
	colour = &game_screen.colour[place / 2u];
	*colour = (uint16_t)(place & 1u ? (*colour & 0xFF00u) | (half & 0xFFu) : (*colour & 0xFFu) | (half & 0xFFu) << 8);
}

static inline uint32_t palette_byte_at(uint32_t place)
{
	place &= 0xFFFFu;
	if (place >= PALETTE_PLACES)
		return byte_at(place);
	return (uint32_t)game_screen.colour[place / 2u] >> (place & 1u ? 0 : 8) & 0xFFu;
}

static inline uint32_t palette_colour_at(uint32_t place)
{
	return palette_byte_at(place) << 8 | palette_byte_at(place + 1u);
}

static inline void set_palette_colour(uint32_t place, uint32_t colour)
{
	set_palette_byte(place, colour >> 8);
	set_palette_byte(place + 1u, colour);
}

static inline void copy_palette(uint32_t place, uint32_t from, uint32_t count)
{
	for (; count != 0u; count--)
		set_palette_byte(place++, byte_at(from++));
}

static inline void clear_palette(uint32_t place, uint32_t count)
{
	for (; count != 0u; count--)
		set_palette_byte(place++, 0u);
}

/* so many colours, from one on, all the same */
static inline void fill_palette(uint32_t place, uint32_t colour, uint32_t count)
{
	for (; count != 0u; count--, place += 2u)
		set_palette_colour(place, colour);
}

/* The scrolls: 9 bits of an x, 8 of a y. Layer A's x is its first line's when it does not scroll by lines */
static inline void set_line_scroll(uint32_t line, uint32_t x)
{
	game_screen.line_scroll[line & (LAYER_LINES - 1u)] = (uint16_t)(x & 0x1FFu);
}

static inline void scroll_layer_a(uint32_t x, uint32_t y)
{
	set_line_scroll(0u, x);
	game_screen.layer[LAYER_A].scroll_y = (uint16_t)(y & 0xFFu);
}

static inline void scroll_layer_b(uint32_t x, uint32_t y)
{
	game_screen.layer[LAYER_B].scroll_x = (uint16_t)(x & 0x1FFu);
	game_screen.layer[LAYER_B].scroll_y = (uint16_t)(y & 0xFFu);
}

static inline void scroll_layer_a_by_lines(bool on)
{
	game_screen.scroll_by_lines = on;
}

/* The picture turned round */
static inline void flip_layers(bool on)
{
	game_screen.flipped = on;
}

static inline void flip_sprites(bool on)
{
	game_screen.sprites_flipped = on;
}

/* Where the sprites' 0, 0 is */
static inline void place_sprites_x(uint32_t x)
{
	game_screen.sprites_x = (int16_t)x;
}

static inline void place_sprites_y(uint32_t y)
{
	game_screen.sprites_y = (int16_t)y;
}

/* The four tile pages a tile's colour picks from, a nibble each, the first the low one */
static inline void set_tile_pages(uint32_t first_two, uint32_t last_two)
{
	game_screen.tile_page[0] = first_two & 0x0Fu;
	game_screen.tile_page[1] = first_two >> 4 & 0x0Fu;
	game_screen.tile_page[2] = last_two & 0x0Fu;
	game_screen.tile_page[3] = last_two >> 4 & 0x0Fu;
}

/* The smaller, the nearer */
static inline void set_layer_depths(uint32_t text, uint32_t a, uint32_t b)
{
	game_screen.layer[LAYER_TEXT].depth = text & 0x3Fu;
	game_screen.layer[LAYER_A].depth = a & 0x3Fu;
	game_screen.layer[LAYER_B].depth = b & 0x3Fu;
}

/* Which palettes everything takes its colours from (screen_choose_colours) */
static inline void set_screen_colours(uint32_t background_sprites_text, uint32_t layers)
{
	screen_choose_colours(&game_screen, (uint8_t)background_sprites_text, (uint8_t)layers);
}

/* Everything in colours that are all black, and back */
static inline void blank_screen(void)
{
	set_screen_colours(0x3Fu, 0x36u);
}

static inline void show_screen(void)
{
	set_screen_colours(0x13u, 0x2Cu);
}

/* ---- the cabinet (game/cabinet.h) ---- */

/* The coins' switches, and a player's (0 to 3): a bit 0 while it is pressed (game/controls.h) */
uint32_t coin_switches(void);
uint32_t player_switches(uint32_t player);
/* 1 while the test mode's switch is on, else 0 */
uint32_t test_switch_held(void);
/* Bits 0 and 1: the coin counters */
void set_cabinet_outputs(uint32_t outputs);

/* ---- the sound ---- */

/* A sound asked for, or an order: its number in the high byte, its argument in the low one */
void send_sound_command(uint32_t command);

/* ---- the frames ---- */

/* The game has nothing to do until its next frame: the screen is drawn, the frame's sprites are taken, the port does
   its part, and the game's own code of each frame runs; then it comes back */
void next_frame(void);

/* From here on each frame runs the game's frame routine, or does not */
void start_frames(void);
void stop_frames(void);

/* What the runtime calls (src/table.c) */
void game_entry(void);              /* the start: it does not come back */
void game_frame_routine(void);      /* each frame's, from start_frames to stop_frames */
void game_sprites_taken(void);      /* each time the screen has taken the sprites */

/* ---- what the runtime does in the game's place (runtime/replaced.txt, runtime/src/native_calls.c) ---- */

void eeprom_write(uint16_t cell);
uint16_t eeprom_read(uint8_t cell);

/* ---- decimal sums: two digits a byte (0x99 is 99, and adding it takes one away), as the game's scores, clocks and
   places are kept. What is no digit adds as the original's "ADDA; DAA" does: the binary sum, 6 more where the low digits
   pass 9 and 0x60 more where the sum passes 99 ---- */

/* does the sum pass 99? */
static inline uint32_t bcd_add8_carry(uint32_t a, uint32_t b)
{
	return (a & 0xFFu) + (b & 0xFFu) > 0x99u;
}

static inline uint32_t bcd_add_digits(uint32_t a, uint32_t b, uint32_t carry)
{
	const uint32_t sum = (a & 0xFFu) + (b & 0xFFu) + carry;

	return (sum + ((a & 0x0Fu) + (b & 0x0Fu) + carry > 9u ? 0x06u : 0u) + (sum > 0x99u ? 0x60u : 0u)) & 0xFFu;
}

static inline uint32_t bcd_add8(uint32_t a, uint32_t b)
{
	return bcd_add_digits(a, b, 0u);
}

static inline uint32_t bcd_add16(uint32_t a, uint32_t b)
{
	return bcd_add_digits(a >> 8, b >> 8, bcd_add8_carry(a, b)) << 8 | bcd_add8(a, b);
}

/* ---- the arithmetic C does not spell out: the carry and the overflow of a + b + c, a - b - c ---- */

static inline uint32_t konami_carry_add8(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFu) + (b & 0xFFu) + (c & 1u) > 0xFFu;
}

static inline uint32_t konami_carry_add16(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFFFu) + (b & 0xFFFFu) + (c & 1u) > 0xFFFFu;
}

static inline uint32_t konami_carry_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFu) < (b & 0xFFu) + (c & 1u);
}

static inline uint32_t konami_carry_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	return (a & 0xFFFFu) < (b & 0xFFFFu) + (c & 1u);
}

static inline uint32_t konami_overflow_add8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a + b + (c & 1u);

	return ((a ^ r) & (b ^ r) & 0x80u) != 0;
}

static inline uint32_t konami_overflow_add16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a + b + (c & 1u);

	return ((a ^ r) & (b ^ r) & 0x8000u) != 0;
}

static inline uint32_t konami_overflow_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a - b - (c & 1u);

	return ((a ^ b) & (a ^ r) & 0x80u) != 0;
}

static inline uint32_t konami_overflow_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = a - b - (c & 1u);

	return ((a ^ b) & (a ^ r) & 0x8000u) != 0;
}

/* ---- what stops the game ---- */

/* The default of a switch on a jump's target, with decompile.py --checks: the original would jump to 'address', which
   no case handles */
GAME_NORETURN void invalid_jump(uint32_t address);

/* A function the C cannot follow the stack of, which only a mistaken table leads to: the program cannot go on */
GAME_NORETURN void lost_stack(uint32_t place);

/* An instruction the original's processor does not know, which it passes by: no code the analysis finds runs one */
void illegal_opcode(uint32_t opcode);

/* With tools/decompile.py --trace, every function calls game_trace when it starts and every block of code
   game_trace_block: the last ones are shown when the program stops */
void game_trace(uint32_t place);
void game_trace_block(uint32_t place);

/* ---- the screen's edges, as an object's x reads them ----
   The arcade shows objects with x 0040-017F (SCREEN_LEFT up to SCREEN_RIGHT); an object is put in a little past a
   side and taken away, stopped or turned back a little past one. The code's numbers for those places are written
   by the edge and how far past it they are (symbols.txt constant and window lines), so that a port with a wider
   screen moves them: SCREEN_MORE_LEFT and SCREEN_MORE_RIGHT are how much more it shows at each side (a port's
   console build, SIMPSONS_CONSOLE, sets screen_more_left and screen_more_right every frame), 0 on the arcade's. */
#define SCREEN_LEFT  0x40
#define SCREEN_RIGHT 0x180
#ifdef SIMPSONS_CONSOLE
extern int screen_more_left, screen_more_right;
#define SCREEN_MORE_LEFT  screen_more_left
#define SCREEN_MORE_RIGHT screen_more_right
#else
#define SCREEN_MORE_LEFT  0
#define SCREEN_MORE_RIGHT 0
#endif
/* The x 'margin' past the left edge (to its left) and past the right edge (the first x right of it); a negative
   margin is inside the screen */
#define PAST_LEFT(margin)  (SCREEN_LEFT - SCREEN_MORE_LEFT - (margin))
#define PAST_RIGHT(margin) (SCREEN_RIGHT + SCREEN_MORE_RIGHT + (margin))
/* How many x there are from PAST_LEFT(left_margin) up to PAST_RIGHT(right_margin): what the code compares an x less
   PAST_LEFT(left_margin) with, unsigned, to tell whether it is in between */
#define SCREEN_SPAN(left_margin, right_margin) (PAST_RIGHT(right_margin) - PAST_LEFT(left_margin))
/* Whether x is 'from' or right of it and left of 'to', as the original tells it: x less 'from' below the range's length,
   unsigned in 16 bits (an x left of 0 is right of every other, as FFxx) */
#define X_BETWEEN(x, from, to) ((uint16_t)((x) - (from)) < (uint16_t)((to) - (from)))

#ifdef __cplusplus
}
#endif

/* where the C never goes: past a switch whose every case returns (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

#endif
