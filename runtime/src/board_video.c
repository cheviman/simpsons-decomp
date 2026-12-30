/**
 *    Name:        board_video.c
 *    Description: the reference board's video, drawn by the game's own screen (game/screen.h): what the board's video
 *                 memories and registers hold, said in the screen's terms
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    For the tools that run the original program on the board's model (kref, the translation scaffold): the game does
 *    not have this file. kref --video-check compares the frames made here with the ones MAME's video draws, so it is the
 *    game's drawing that is checked. What of the chips the game never asks for is not here: a scroll by columns or by
 *    rows of tiles, layer B's by lines, a tile turned upside down by its colour, the sprites at half their width.
 */
#include "simpsons/video.h"

#include "game/data.h"
#include "game/pictures.h"
#include "simpsons/machine.h"

#include <string.h>

static struct screen g_screen;

#define TILE_BYTES  32
#define CELL_BYTES  128

/* A tile's pixel in its bytes: a row is 4, a bit of the colour in each, the leftmost pixel in the top one */
static uint8_t tile_pixel(const uint8_t *tile, int x, int y)
{
	uint8_t colour = 0;

	for (int bit = 0; bit < 4; bit++)
		colour |= (uint8_t)(((tile[4 * y + bit] >> (7 - x)) & 1) << bit);
	return colour;
}

/* A cell's: a row is 8, two pixels a byte, the left one its high nibble, the bytes of each word the other way round */
static uint8_t cell_pixel(const uint8_t *cell, int x, int y)
{
	return (cell[8 * y + (x >> 1 ^ 1)] >> (x & 1 ? 0 : 4)) & 15;
}

/* The board's graphics chips as one sheet of tiles and one of cells, for the game's screen to draw with: the reference
   has the ROM set and not the assets, whose sheets are taken where they are loaded */
static void take_chips(void)
{
	static uint8_t pixels[CELL_SIDE * CELL_SIDE];

	if (pictures_loaded())
		return;
	for (uint32_t number = 0; number < GAME_TILES_SIZE / TILE_BYTES; number++)
	{
		const uint16_t numbers[1] = { (uint16_t)number };

		for (int at = 0; at < TILE_SIDE * TILE_SIDE; at++)
			pixels[at] = tile_pixel(&game_tiles[number * TILE_BYTES], at % TILE_SIDE, at / TILE_SIDE);
		pictures_add_sheet(PICTURE_TILES, pixels, TILE_SIDE, TILE_SIDE, numbers, 1);
	}
	for (uint32_t number = 0; number < GAME_SPRITES_SIZE / CELL_BYTES; number++)
	{
		const uint16_t numbers[1] = { (uint16_t)number };

		for (int at = 0; at < CELL_SIDE * CELL_SIDE; at++)
			pixels[at] = cell_pixel(&game_sprites[number * CELL_BYTES], at % CELL_SIDE, at / CELL_SIDE);
		pictures_add_sheet(PICTURE_CELLS, pixels, CELL_SIDE, CELL_SIDE, numbers, 1);
	}
}

static uint16_t word_at(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] << 8 | bytes[1]);
}

/* The tile chip's memory: the colours at 0000, the tiles at 2000, the scrolls after them, a layer each 0800 */
static void take_layers(void)
{
	static uint8_t memory[SIMPSONS_TILE_RAM_SIZE];
	const uint8_t *registers = simpsons_board.priority;

	simpsons_tile_ram_copy(memory);
	for (int layer = 0; layer < LAYERS; layer++)
	{
		memcpy(g_screen.layer[layer].colour, &memory[layer * LAYER_TILES], LAYER_TILES);
		memcpy(g_screen.layer[layer].tile, &memory[0x2000 + layer * LAYER_TILES], LAYER_TILES);
		g_screen.layer[layer].depth = registers[2 + layer] & 0x3F;
	}
	for (int line = 0; line < LAYER_LINES; line++)
		g_screen.line_scroll[line] = (uint16_t)(memory[0x1A00 + 2 * line] | memory[0x1A01 + 2 * line] << 8);
	g_screen.layer[LAYER_A].scroll_y = memory[0x180C];
	g_screen.layer[LAYER_B].scroll_y = memory[0x380C];
	g_screen.layer[LAYER_B].scroll_x = (uint16_t)(memory[0x3A00] | memory[0x3A01] << 8);
	g_screen.scroll_by_lines = (simpsons_board.scroll_control & 3) == 3;
	g_screen.flipped = (simpsons_board.tile_flip & 1) != 0;
	memcpy(g_screen.tile_page, simpsons_board.char_rom_bank, sizeof(g_screen.tile_page));
	screen_choose_colours(&g_screen, registers[9], registers[10]);
}

/* The sprites the sprite chip has: the ones its memory got at the last VBLANK */
static void take_sprites(void)
{
	const uint8_t *registers = simpsons_board.sprite_registers;

	g_screen.sprites = 0;
	for (int sprite = 0; sprite < SCREEN_SPRITES; sprite++)
	{
		uint16_t words[8];

		for (int word = 0; word < 8; word++)
			words[word] = word_at(&simpsons_board.object_ram[16 * sprite + 2 * word]);
		screen_take_sprite(&g_screen, words);
	}
	g_screen.sprites_x = (int16_t)word_at(&registers[0]);
	g_screen.sprites_y = (int16_t)word_at(&registers[2]);
	g_screen.sprites_flipped = (registers[5] & 3) != 0;
}

void simpsons_video_reset(void)
{
	memset(&g_screen, 0, sizeof(g_screen));
}

const struct screen *simpsons_video_screen(void)
{
	take_layers();
	take_sprites();
	for (int colour = 0; colour < SCREEN_COLOURS; colour++)
		g_screen.colour[colour] = word_at(&simpsons_board.palette[2 * colour]);
	return &g_screen;
}

void simpsons_video_vblank_end(simpsons_frame *frame)
{
	if (frame)
	{
		take_chips();
		screen_draw(simpsons_video_screen(), frame);
	}
}

/* (the board's own sprite memory has them until the next frame is drawn: nothing to take here) */
void simpsons_video_vblank_start(void)
{
}

uint64_t simpsons_video_hash(const simpsons_frame *frame)
{
	return picture_hash(frame);
}
