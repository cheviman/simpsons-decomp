/**
 *    Name:        video/background_maps.c
 *    Description: the tile layers' maps: the edges drawn as they scroll, whole layers, the floor map, tile pictures, the tile banks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Marks to draw a column of each tile layer when its scroll x crossed 8 pixels since last frame, and a row
   when its scroll y did; and the floor map's, from the floor layer. */
static void mark_scrolled_layer_edges(void)
{
	if (ram.layer_a_edges_on)
	{
		if (ram.layer_columns_on && ((ram.layer_a_last_scroll_x == 0 && ram.layer_a_scroll_x != 0) || ((ram.layer_a_scroll_x ^ ram.layer_a_last_scroll_x) & 8)))
		{
			ram.layer_columns_to_draw |= 2;
			if (ram.camera_main_layer == 0)
				ram.layer_columns_to_draw |= 4;
		}
		if (ram.layer_rows_on && ((ram.layer_a_last_scroll_y == 0 && ram.layer_a_scroll_y != 0) || ((ram.layer_a_scroll_y ^ ram.layer_a_last_scroll_y) & 8)))
		{
			ram.layer_rows_to_draw |= 2;
			if (ram.camera_main_layer == 0)
				ram.layer_rows_to_draw |= 4;
		}
	}
	if (ram.layer_b_edges_on)
	{
		if (ram.layer_columns_on && ((ram.layer_b_last_scroll_x == 0 && ram.layer_b_scroll_x != 0) || ((ram.layer_b_scroll_x ^ ram.layer_b_last_scroll_x) & 8)))
		{
			ram.layer_columns_to_draw |= 1;
			if (ram.camera_main_layer != 0)
				ram.layer_columns_to_draw |= 4;
		}
		if (ram.layer_rows_on && ((ram.layer_b_last_scroll_y == 0 && ram.layer_b_scroll_y != 0) || ((ram.layer_b_scroll_y ^ ram.layer_b_last_scroll_y) & 8)))
		{
			ram.layer_rows_to_draw |= 1;
			if (ram.camera_main_layer != 0)
				ram.layer_rows_to_draw |= 4;
		}
	}
}

/* Draws the marked columns, one a frame unless draw_all_layer_edges is set. */
static void draw_marked_layer_columns(void)
{
	uint8_t edge_bit = 4;

	for (uint8_t edge_number = 3; edge_number != 0; edge_number--)
	{
		if (edge_bit & ram.layer_columns_to_draw)
		{
			switch (edge_number & 0x7F)
			{
			case DRAW_FLOOR_MAP_COLUMN:
			case DRAW_FLOOR_MAP_COLUMN_2:
				draw_floor_map_column();
				break;
			case DRAW_LAYER_B_COLUMN:
				draw_layer_b_column();
				break;
			case DRAW_LAYER_A_COLUMN:
				draw_layer_a_column();
				break;
			}
			ram.layer_columns_to_draw &= ~edge_bit;
			if (!ram.draw_all_layer_edges)
				break;
		}
		edge_bit >>= 1;
	}
}

/* Draws the marked rows, one a frame unless draw_all_layer_edges is set. */
static void draw_marked_layer_rows(void)
{
	uint8_t edge_bit = 4;

	for (uint8_t edge_number = 3; edge_number != 0; edge_number--)
	{
		if (edge_bit & ram.layer_rows_to_draw)
		{
			switch (edge_number & 0x7F)
			{
			case DRAW_FLOOR_MAP_ROW:
			case DRAW_FLOOR_MAP_ROW_2:
				draw_floor_map_row();
				break;
			case DRAW_LAYER_B_ROW:
				draw_layer_b_row();
				break;
			case DRAW_LAYER_A_ROW:
				draw_layer_a_row();
				break;
			}
			ram.layer_rows_to_draw &= ~edge_bit;
			if (!ram.draw_all_layer_edges)
				break;
		}
		edge_bit >>= 1;
	}
}

/* At each frame: marks a column of each tile layer to draw when its scroll x crossed 8 pixels since last
   frame, a row when its scroll y did (and the floor map's, from the floor layer), then draws the marked
   ones, one column and one row a frame unless draw_all_layer_edges is set. */
void draw_scrolled_layer_edges(void)
{
	mark_scrolled_layer_edges();
	draw_marked_layer_columns();
	draw_marked_layer_rows();
}

/* Fills the floor map's column at the floor layer's scroll x from its map's blocks. */
void draw_floor_map_column(void)
{
	uint16_t map_cell, ignored_tile_place;
	uint8_t block_column;

	find_layer_column(ram.camera_main_layer, &map_cell, &ignored_tile_place, &block_column);
	fill_floor_map_column(block_column, map_cell);
}

/* Fills the floor map's row at the floor layer's scroll y from its map's blocks. */
void draw_floor_map_row(void)
{
	uint16_t map_cell, ignored_tile_place;
	uint8_t block_row;

	find_layer_row(ram.camera_main_layer, &map_cell, &ignored_tile_place, &block_row);
	fill_floor_map_row(map_cell, block_row);
}

/* Draws layer A's column of tiles at its scroll x from its map. */
void draw_layer_a_column(void)
{
	uint16_t map_cell, tile_place;
	uint8_t block_column;

	find_layer_column(0, &map_cell, &tile_place, &block_column);
	draw_map_column(tile_place, block_column, map_cell);
}

/* Draws layer B's column of tiles at its scroll x from its map. */
void draw_layer_b_column(void)
{
	uint16_t map_cell, tile_place;
	uint8_t block_column;

	find_layer_column(1, &map_cell, &tile_place, &block_column);
	draw_map_column(tile_place, block_column, map_cell);
}

/* Draws layer A's row of tiles at its scroll y from its map. */
void draw_layer_a_row(void)
{
	uint16_t map_cell, tile_place;
	uint8_t block_row;

	find_layer_row(0, &map_cell, &tile_place, &block_row);
	draw_map_row(map_cell, tile_place, block_row);
}

/* Draws layer B's row of tiles at its scroll y from its map. */
void draw_layer_b_row(void)
{
	uint16_t map_cell, tile_place;
	uint8_t block_row;

	find_layer_row(1, &map_cell, &tile_place, &block_row);
	draw_map_row(map_cell, tile_place, block_row);
}

/* Draws a number of columns of a tile layer (0 A, 1 B) from its scroll x on, 8 pixels apart (38 for the
   whole screen), then puts its x offset back to 0 and the bank as it was. */
void draw_layer_columns(uint8_t layer, uint8_t columns)
{
	uint8_t columns_to_go = columns;
	const struct layer_map *map = layer_maps[layer & 0x7F];

	do
	{
		uint16_t map_cell, tile_place;
		uint8_t block_column;

		find_layer_column(layer, &map_cell, &tile_place, &block_column);
		draw_map_column(tile_place, block_column, map_cell);
		layer_map_offset_x_of(map)->value += 8;
		columns_to_go--;
	} while (columns_to_go != 0);
	layer_map_offset_x_of(map)->value = 0;
}

/* Draws a number of columns of a tile layer from its scroll x on and fills the floor map's same columns
   from its map, then puts its x offset back to 0. */
void draw_layer_columns_with_floor_map(uint8_t layer, uint8_t columns)
{
	uint8_t columns_to_go = columns;
	const struct layer_map *map = layer_maps[layer & 0x7F];

	layer_map_offset_x_of(map)->value = 0;
	layer_map_offset_y_of(map)->value = 0;
	do
	{
		uint16_t map_cell, tile_place;
		uint8_t block_column;

		find_layer_column(layer, &map_cell, &tile_place, &block_column);
		draw_map_column(tile_place, block_column, map_cell);
		uint16_t ignored_tile_place;
		find_layer_column(layer, &map_cell, &ignored_tile_place, &block_column);
		fill_floor_map_column(block_column, map_cell);
		layer_map_offset_x_of(map)->value += 8;
		columns_to_go--;
	} while (columns_to_go != 0);
	layer_map_offset_x_of(map)->value = 0;
}

/* Draws a picture of tiles (tile_pictures) into the tiles in its colour, or, with bit 7 of the number,
   blank tiles over its place. */
void draw_tile_picture(uint8_t picture_number)
{
	if (picture_number & 0x80)
	{
		picture_number = 0;
		ram.picture_blank++;
	}
	const struct tile_picture_place *picture_place = tile_pictures[picture_number & 0x7F];
	uint16_t place = picture_place->tiles;
	const struct tile_picture *picture = DATA_OF(picture_place->bank, struct tile_picture, picture_place->picture);
	ram.picture_width = picture->width;
	ram.picture_rows_left = picture->height;
	const uint8_t *tile_bytes = LIST_OF(picture_place->bank, uint8_t, picture_place->picture + 3);
	ram.picture_colour = picture->colour;
	do
	{
		ram.picture_columns_left = ram.picture_width;
		uint8_t colour = ram.picture_colour;
		do
		{
			uint8_t tile = *tile_bytes;

			tile_bytes++;
			if (ram.picture_blank)
				tile = 1;
			draw_tile(place, tile, colour);
			place++;
		} while (--ram.picture_columns_left != 0);
		place += LAYER_COLUMNS - ram.picture_width;
	} while (--ram.picture_rows_left != 0);
}

/* Finds the strips of a tile layer's map for the scene's area, its bank switched in and kept. */
static const uint16_t *find_map_strips(const struct layer_map *map)
{
	const uint16_t *area_lists = DATA_LIST(uint16_t, map->maps);
	uint8_t scene_number = ram.map_scene;

	if (scene_number & 0x80)
	{
		area_lists = DATA_LIST(uint16_t, map->maps_high);
		scene_number &= 0x7F;
	}
	const struct scene_area *area = &DATA_LIST(struct scene_area, area_lists[scene_number])[ram.map_area];
	ram.map_bank = area->bank;
	return LIST_OF(area->bank, uint16_t, area->address);
}

/* For a tile layer's column at its scroll x: its tiles' place, the floor map's column, the map's cell at
   that x and the scroll y (the area's bank switched in and kept), and the tile's column in the block. */
void find_layer_column(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_column)
{
	ram.map_layer = layer;
	const struct layer_map *map = layer_maps[layer];
	*p_tile_place = map->tiles;
	uint16_t tile_edge_x = layer_map_scroll_x_of(map)->position + layer_map_offset_x_of(map)->value;
	ram.map_place_offset = (tile_edge_x >> 3) & 0x3F;
	ram.map_draw_scroll = layer_map_scroll_y_of(map)->position;
	uint16_t row_offset = LAYER_COLUMNS * ((ram.map_draw_scroll & 0xE0) >> 3);
	*p_tile_place += row_offset + ram.map_place_offset;
	uint16_t floor_edge_x = layer_map_scroll_x_of(map)->position + layer_map_offset_x_of(map)->value;
	set_floor_map_place(FLOOR_MAP_CELL_NUMBER((floor_edge_x >> 3) & 0x3F));
	const uint16_t *map_strips = find_map_strips(map);
	uint16_t map_edge_x = layer_map_scroll_x_of(map)->position + layer_map_offset_x_of(map)->value;
	uint16_t map_cell = map_strips[map_edge_x >> 8];
	uint8_t strip_column = (map_edge_x >> 4) & 0xE;
	ram.map_place_offset = strip_column;
	ram.map_column_cell = map_cell + strip_column;
	ram.map_draw_scroll = layer_map_scroll_y_of(map)->position;
	uint16_t half_edge_y = (int16_t)(ram.map_draw_scroll + layer_map_offset_y2_of(map)->value) >> 1;
	uint16_t cell_offset = (half_edge_y & ~0xF) + ram.map_place_offset;
	map_cell += cell_offset;
	*p_block_column = ((layer_map_scroll_x_of(map)->position + layer_map_offset_x_of(map)->value) >> 3) & 3;
	*p_map_cell = map_cell;
}

/* For a tile layer's row at its scroll y: its tiles' place, the floor map's row, the map's cell at that
   y and the scroll x (the area's bank switched in and kept), the step to the next strip, and the tile's
   row in the block. */
void find_layer_row(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_row)
{
	ram.map_layer = layer;
	const struct layer_map *map = layer_maps[layer];
	*p_tile_place = map->tiles;
	ram.map_draw_scroll = layer_map_scroll_x_of(map)->position;
	ram.map_place_offset = ((ram.map_draw_scroll & ~0x1F) >> 3) & 0x3F;
	uint16_t row_offset = LAYER_COLUMNS * ((uint8_t)(layer_map_scroll_y_of(map)->position + layer_map_offset_y_of(map)->value) >> 3);
	uint16_t tile_offset = row_offset + ram.map_place_offset;
	*p_tile_place += tile_offset;
	set_floor_map_place(FLOOR_MAP_CELL_NUMBER(tile_offset));
	const uint16_t *map_strips = find_map_strips(map);
	uint16_t map_scroll_x = layer_map_scroll_x_of(map)->position;
	uint8_t strip_index = map_scroll_x >> 8;
	uint8_t scroll_x_low = map_scroll_x;
	ram.map_strip_step = map_strips[strip_index];
	uint16_t strip_length = map_strips[strip_index + 1] - ram.map_strip_step;
	ram.map_strip_step = strip_length - 16;
	*p_map_cell = map_strips[strip_index];
	ram.map_place_offset = (scroll_x_low >> 4) & 0xE;
	uint16_t map_view_y = layer_map_scroll_y_of(map)->position + layer_map_offset_y_of(map)->value;
	uint16_t half_edge_y = (int16_t)(map_view_y + layer_map_offset_y2_of(map)->value) >> 1;
	uint16_t cell_offset = (half_edge_y & ~0xF) + ram.map_place_offset;
	*p_map_cell += cell_offset;
	uint16_t row_view_y = layer_map_scroll_y_of(map)->position + layer_map_offset_y_of(map)->value;
	*p_block_row = ((row_view_y + layer_map_offset_y2_of(map)->value) >> 1) & 0xC;
}

/* Draws a column of a map block's 4 x 4 tiles down the tiles, with the block's colour. */
uint16_t draw_block_column(const uint8_t *block, uint16_t tile_place, uint8_t block_column)
{
	uint8_t colour = *block;
	const uint8_t *tile_cell = block + block_column + 2;

	for (ram.block_cells_left = 4; ram.block_cells_left != 0; ram.block_cells_left--)
	{
		draw_tile(tile_place, *tile_cell, colour);
		tile_cell += 4;
		tile_place += LAYER_COLUMNS;
	}
	return tile_place;
}

/* Draws a row of a map block's 4 x 4 tiles across the tiles, with the block's colour. */
uint16_t draw_block_row(const uint8_t *block, uint16_t tile_place, uint8_t block_row)
{
	uint8_t colour = *block;
	const uint8_t *tile_cell = block + block_row + 2;

	for (ram.block_cells_left = 4; ram.block_cells_left != 0; ram.block_cells_left--)
	{
		uint8_t tile = *tile_cell;

		tile_cell++;
		draw_tile(tile_place, tile, colour);
		tile_place++;
	}
	return tile_place;
}

/* Copies a column of a map block's floor pattern (block_tile_flags) down the floor map, keeping the
   column in floor_pattern_offset. */
struct floor_map_cell *copy_block_floor_column(const uint8_t *block, struct floor_map_cell *floor_place, int8_t block_column)
{
	ram.floor_pattern_offset = block_column;
	ram.floor_pattern = block[1];
	uint16_t pattern_offset = ram.floor_pattern * 16;
	const uint8_t *pattern_cell = block_tile_flags + pattern_offset + ram.floor_pattern_offset;
	for (ram.block_cells_left = 4; ram.block_cells_left != 0; ram.block_cells_left--)
	{
		floor_place->value = *pattern_cell;
		pattern_cell += 4;
		floor_place = AFTER(floor_place, 64);
	}
	return floor_place;
}

/* Copies 4 cells of a map block's floor pattern across the floor map, from the offset the last column
   copy left in floor_pattern_offset (not the row its caller asks for). */
struct floor_map_cell *copy_block_floor_row(const uint8_t *block, struct floor_map_cell *floor_place)
{
	ram.floor_pattern = block[1];
	uint16_t pattern_offset = ram.floor_pattern * 16;
	const uint8_t *pattern_cell = block_tile_flags + pattern_offset + ram.floor_pattern_offset;
	for (ram.block_cells_left = 4; ram.block_cells_left != 0; ram.block_cells_left--)
	{
		floor_place->value = *pattern_cell;
		floor_place = AFTER(floor_place, 1);
		pattern_cell++;
	}
	return floor_place;
}

/* Draws a column of 8 map blocks (256 pixels) of tiles down the tiles from the map's cells, wrapping at
   the layer's bottom. */
void draw_map_column(uint16_t tile_place, uint8_t block_column, uint16_t map_cell)
{
	ram.block_tile_column = block_column;
	for (ram.map_column_blocks_left = 8; ram.map_column_blocks_left != 0; ram.map_column_blocks_left--)
	{
		ram.column_map_cell = map_cell;
		uint16_t map_word = *DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell);
		uint16_t block_number = (((map_word >> 8) & 3) << 8) | (uint8_t)map_word;
		tile_place = draw_block_column(find_map_block(block_number), tile_place, ram.block_tile_column);
		uint16_t next_scroll = ram.map_draw_scroll + 32;
		uint8_t wrapped = (next_scroll >> 8) ^ (ram.map_draw_scroll >> 8);
		if (wrapped & 1)
			tile_place -= LAYER_TILES;
		ram.map_draw_scroll = (wrapped << 8) | (uint8_t)next_scroll;
		map_cell = ram.column_map_cell + 0x10;
	}
}

/* Fills a column of the floor map from 8 map blocks' floor patterns (256 pixels), wrapping at its 32nd
   row. */
void fill_floor_map_column(uint8_t block_column, uint16_t map_cell)
{
	ram.block_tile_column = block_column;
	for (ram.map_column_blocks_left = 8; ram.map_column_blocks_left != 0; ram.map_column_blocks_left--)
	{
		ram.column_map_cell = map_cell;
		const uint8_t *block = find_map_block(*DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell));
		set_floor_map_place(copy_block_floor_column(block, floor_map_place(), ram.block_tile_column));
		uint16_t next_scroll = ram.map_draw_scroll + 32;
		uint8_t wrapped = (next_scroll >> 8) ^ (ram.map_draw_scroll >> 8);
		if (wrapped & 1)
			set_floor_map_place(AFTER(floor_map_place(), -LAYER_TILES));
		ram.map_draw_scroll = (wrapped << 8) | (uint8_t)next_scroll;
		map_cell = ram.column_map_cell + 0x10;
	}
}

/* Draws a row of 12 map blocks of tiles across the tiles from the map's cells, wrapping at its right
   edge and going on into the next strip of the map. */
void draw_map_row(uint16_t map_cell, uint16_t tile_place, uint8_t block_row)
{
	ram.block_tile_row = block_row;
	for (ram.map_row_blocks_left = 12; ram.map_row_blocks_left != 0; ram.map_row_blocks_left--)
	{
		uint16_t map_word = *DATA_OF(ram.map_bank, uint16_t, map_cell);

		map_cell += 2;
		uint16_t block_number = (((map_word >> 8) & 3) << 8) | (uint8_t)map_word;
		tile_place = draw_block_row(find_map_block(block_number), tile_place, ram.block_tile_row);
		ram.map_next_scroll = ram.map_draw_scroll + 32;
		uint8_t wrapped = ram.map_next_scroll >> 8;
		wrapped ^= ram.map_draw_scroll >> 8;
		if (wrapped & 2)
			tile_place -= LAYER_COLUMNS;
		if (wrapped & 1)
			map_cell += ram.map_strip_step;
		ram.map_draw_scroll = ram.map_next_scroll;
	}
}

/* Fills a row of the floor map from 11 map blocks' floor patterns, wrapping at its right edge and going
   on into the next strip of the map. */
void fill_floor_map_row(uint16_t map_cell, uint8_t block_row)
{
	ram.block_tile_row = block_row;
	for (ram.map_row_blocks_left = 11; ram.map_row_blocks_left != 0; ram.map_row_blocks_left--)
	{
		uint16_t map_word = *DATA_OF(ram.map_bank, uint16_t, map_cell);

		map_cell += 2;
		const uint8_t *block = find_map_block(map_word);
		set_floor_map_place(copy_block_floor_row(block, floor_map_place()));
		ram.map_next_scroll = ram.map_draw_scroll + 32;
		uint8_t wrapped = ram.map_next_scroll >> 8;
		wrapped ^= ram.map_draw_scroll >> 8;
		if (wrapped & 2)
			set_floor_map_place(AFTER(floor_map_place(), -LAYER_COLUMNS));
		if (wrapped & 1)
			map_cell += ram.map_strip_step;
		ram.map_draw_scroll = ram.map_next_scroll;
	}
}

/* The address of a map block by its number, in the block array of the layer the map is being drawn for
   (its bank switched in). */
const uint8_t *find_map_block(uint16_t block_number)
{
	ram.map_block = block_number;
	switch (ram.map_layer & 0x7F)
	{
	case FIND_LAYER_A_BLOCK:
		return find_layer_a_block();
	case FIND_LAYER_B_BLOCK:
		return find_layer_b_block();
	}
	unreachable();
}

/* Finds one of the map blocks (18 bytes each) of the scene's area, its bank switched in. */
static const uint8_t *find_area_block(const struct scene_area **scene_lists, uint8_t scene_number)
{
	const struct scene_area *area = &scene_lists[scene_number][ram.map_area];
	uint16_t block_number = ram.map_block;

	ram.map_block = block_number << 1;
	uint16_t number_by = block_number << 4;
	return LIST_OF(area->bank, uint8_t, area->address + (number_by + ram.map_block));
}

/* The address of one of layer A's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_a), its bank switched in. */
const uint8_t *find_layer_a_block(void)
{
	const struct scene_area **scene_lists = block_scenes_a;
	uint8_t scene_number = ram.map_scene;

	if (scene_number & 0x80)
	{
		scene_lists = block_scenes_a_high;
		scene_number &= 0x7F;
	}
	return find_area_block(scene_lists, scene_number);
}

/* The address of one of layer B's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_b), its bank switched in. */
const uint8_t *find_layer_b_block(void)
{
	const struct scene_area **scene_lists = block_scenes_b;
	uint8_t scene_number = ram.map_scene;

	if (scene_number & 0x80)
	{
		scene_lists = block_scenes_b_high;
		scene_number &= 0x7F;
	}
	return find_area_block(scene_lists, scene_number);
}

/* Sets the pages the layers' tiles are of for the map's scene and area (layer_modes). */
void set_area_tile_banks(void)
{
	const struct layer_mode **mode_lists = layer_modes;
	uint8_t scene_number = ram.map_scene;

	if (scene_number & 0x80)
	{
		mode_lists = layer_modes_high;
		scene_number &= 0x7F;
	}
	const struct layer_mode *area_mode = &mode_lists[scene_number][ram.map_area];
	set_tile_pages(area_mode->tile_banks_01, area_mode->tile_banks_23);
}
