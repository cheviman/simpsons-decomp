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

/* At each frame: marks a column of each tile layer to draw when its scroll x crossed 8 pixels since last
   frame, a row when its scroll y did (and the floor map's, from the floor layer), then draws the marked
   ones, one column and one row a frame unless draw_all_layer_edges is set. */
void draw_scrolled_layer_edges(void)
{
	uint8_t edge_bit = 0, edge_number = 0;

	if (ram.layer_a_edges_on != 0u)
	{
		if (ram.layer_columns_on != 0u && ((ram.layer_a_last_scroll_x == 0u && ram.layer_a_scroll_x != 0u) || ((ram.layer_a_scroll_x ^ ram.layer_a_last_scroll_x) & 8u) != 0u))
		{
			ram.layer_columns_to_draw |= 2u;
			if (ram.camera_main_layer == 0u)
				ram.layer_columns_to_draw |= 4u;
		}
		if (ram.layer_rows_on != 0u && ((ram.layer_a_last_scroll_y == 0u && ram.layer_a_scroll_y != 0u) || ((ram.layer_a_scroll_y ^ ram.layer_a_last_scroll_y) & 8u) != 0u))
		{
			ram.layer_rows_to_draw |= 2u;
			if (ram.camera_main_layer == 0u)
				ram.layer_rows_to_draw |= 4u;
		}
	}
	if (ram.layer_b_edges_on != 0u)
	{
		if (ram.layer_columns_on != 0u && ((ram.layer_b_last_scroll_x == 0u && ram.layer_b_scroll_x != 0u) || ((ram.layer_b_scroll_x ^ ram.layer_b_last_scroll_x) & 8u) != 0u))
		{
			ram.layer_columns_to_draw |= 1u;
			if (ram.camera_main_layer != 0u)
				ram.layer_columns_to_draw |= 4u;
		}
		if (ram.layer_rows_on != 0u && ((ram.layer_b_last_scroll_y == 0u && ram.layer_b_scroll_y != 0u) || ((ram.layer_b_scroll_y ^ ram.layer_b_last_scroll_y) & 8u) != 0u))
		{
			ram.layer_rows_to_draw |= 1u;
			if (ram.camera_main_layer != 0u)
				ram.layer_rows_to_draw |= 4u;
		}
	}
	edge_bit = 4u;
	for (edge_number = 3u; edge_number != 0u; edge_number--)
	{
		if ((edge_bit & ram.layer_columns_to_draw) != 0u)
		{
			switch (edge_number & 0x7Fu)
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
			if (ram.draw_all_layer_edges == 0u)
				break;
		}
		edge_bit >>= 1;
	}
	edge_bit = 4u;
	for (edge_number = 3u; edge_number != 0u; edge_number--)
	{
		if ((edge_bit & ram.layer_rows_to_draw) != 0u)
		{
			switch (edge_number & 0x7Fu)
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
			if (ram.draw_all_layer_edges == 0u)
				break;
		}
		edge_bit >>= 1;
	}
}

/* Fills the floor map's column at the floor layer's scroll x from its map's blocks. */
void draw_floor_map_column(void)
{
	uint8_t block_column = 0;
	uint16_t ignored16 = 0, map_cell = 0;

	find_layer_column(ram.camera_main_layer, &map_cell, &ignored16, &block_column);
	fill_floor_map_column(block_column, map_cell);
}

/* Fills the floor map's row at the floor layer's scroll y from its map's blocks. */
void draw_floor_map_row(void)
{
	uint8_t block_row = 0;
	uint16_t ignored16 = 0, map_cell = 0;

	find_layer_row(ram.camera_main_layer, &map_cell, &ignored16, &block_row);
	fill_floor_map_row(map_cell, block_row);
}

/* Draws layer A's column of tiles at its scroll x from its map. */
void draw_layer_a_column(void)
{
	uint8_t block_column = 0;
	uint16_t map_cell = 0, tile_place = 0;

	find_layer_column(0u, &map_cell, &tile_place, &block_column);
	draw_map_column(tile_place, block_column, map_cell);
}

/* Draws layer B's column of tiles at its scroll x from its map. */
void draw_layer_b_column(void)
{
	uint8_t block_column = 0;
	uint16_t map_cell = 0, tile_place = 0;

	find_layer_column(1u, &map_cell, &tile_place, &block_column);
	draw_map_column(tile_place, block_column, map_cell);
}

/* Draws layer A's row of tiles at its scroll y from its map. */
void draw_layer_a_row(void)
{
	uint8_t block_row = 0;
	uint16_t map_cell = 0, tile_place = 0;

	find_layer_row(0u, &map_cell, &tile_place, &block_row);
	draw_map_row(map_cell, tile_place, block_row);
}

/* Draws layer B's row of tiles at its scroll y from its map. */
void draw_layer_b_row(void)
{
	uint8_t block_row = 0;
	uint16_t map_cell = 0, tile_place = 0;

	find_layer_row(1u, &map_cell, &tile_place, &block_row);
	draw_map_row(map_cell, tile_place, block_row);
}

/* Draws a number of columns of a tile layer (0 A, 1 B) from its scroll x on, 8 pixels apart (38 for the
   whole screen), then puts its x offset back to 0 and the bank as it was. */
void draw_layer_columns(uint8_t layer, uint8_t columns)
{
	const struct layer_map *map = NULL;
	uint8_t block_column = 0;
	uint16_t map_cell = 0, tile_place = 0;
	uint8_t columns_to_go = 0, saved_window_bank = 0;

	columns_to_go = columns;
	map = layer_maps[layer & 0x7Fu];
	saved_window_bank = ram.window_bank;
	do
	{
		find_layer_column(layer, &map_cell, &tile_place, &block_column);
		draw_map_column(tile_place, block_column, map_cell);
		MAP_OFFSET(map->offset_x)->value += 8u;
		columns_to_go--;
	} while (columns_to_go != 0u);
	MAP_OFFSET(map->offset_x)->value = 0u;
	ram.window_bank = saved_window_bank;
}

/* Draws a number of columns of a tile layer from its scroll x on and fills the floor map's same columns
   from its map, then puts its x offset back to 0. */
void draw_layer_columns_with_floor_map(uint8_t layer, uint8_t columns)
{
	const struct layer_map *map = NULL;
	uint8_t block_column = 0;
	uint16_t ignored16 = 0, map_cell = 0, tile_place = 0;
	uint8_t columns_to_go = 0;

	columns_to_go = columns;
	map = layer_maps[layer & 0x7Fu];
	MAP_OFFSET(map->offset_x)->value = 0u;
	MAP_OFFSET(map->offset_y)->value = 0u;
	do
	{
		find_layer_column(layer, &map_cell, &tile_place, &block_column);
		draw_map_column(tile_place, block_column, map_cell);
		find_layer_column(layer, &map_cell, &ignored16, &block_column);
		fill_floor_map_column(block_column, map_cell);
		MAP_OFFSET(map->offset_x)->value += 8u;
		columns_to_go--;
	} while (columns_to_go != 0u);
	MAP_OFFSET(map->offset_x)->value = 0u;
}

/* Draws a picture of tiles (tile_pictures) into the tiles in its colour, or, with bit 7 of the number,
   blank tiles over its place. */
void draw_tile_picture(uint8_t picture_number)
{
	const struct tile_picture *picture = NULL;
	const struct tile_picture_place *picture_place = NULL, **places = NULL;
	uint8_t colour = 0, tile = 0;
	uint16_t place = 0;
	const uint8_t *tile_bytes = NULL;

	places = tile_pictures;
	if ((picture_number & 0x80u) != 0u)
	{
		picture_number = 0u;
		ram.picture_blank++;
	}
	picture_place = places[(picture_number & 0x7Fu)];
	ram.window_bank = picture_place->bank;
	place = picture_place->tiles;
	picture = DATA_OF(picture_place->bank, struct tile_picture, picture_place->picture);
	ram.picture_width = picture->width;
	ram.picture_rows_left = picture->height;
	tile_bytes = LIST_OF(picture_place->bank, uint8_t, picture_place->picture + 3u);
	ram.picture_colour = picture->colour;
	do
	{
		ram.picture_columns_left = ram.picture_width;
		colour = ram.picture_colour;
		do
		{
			put_tile_colour(place, colour);
			tile = *tile_bytes;
			tile_bytes++;
			if (ram.picture_blank != 0u)
				tile = 1u;
			put_tile(place, tile);
			place++;
		} while (--ram.picture_columns_left != 0u);
		place += (int8_t)(0x40u - ram.picture_width);
	} while (--ram.picture_rows_left != 0u);
}

/* For a tile layer's column at its scroll x: its tiles' place, the floor map's column, the map's cell at
   that x and the scroll y (the area's bank switched in and kept), and the tile's column in the block. */
void find_layer_column(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_column)
{
	const struct scene_area *area = NULL;
	const struct layer_map *map = NULL;
	uint8_t scene_number = 0, strip_column = 0;
	uint16_t map_cell = 0, tile_edge_x = 0, row_offset = 0, floor_edge_x = 0, map_edge_x = 0, half_edge_y = 0, cell_offset = 0, column_scroll_x = 0;
	const uint16_t *area_lists = NULL, *map_strips = NULL;

	ram.map_layer = layer;
	map = layer_maps[layer];
	*p_tile_place = map->tiles;
	tile_edge_x = SCROLL_AXIS(map->scroll_x)->position + MAP_OFFSET(map->offset_x)->value;
	ram.map_place_offset = (uint8_t)(tile_edge_x >> 1) >> 2;
	ram.map_draw_scroll = SCROLL_AXIS(map->scroll_y)->position;
	row_offset = 0x40u * ((ram.map_draw_scroll & 0xE0u) >> 3);
	*p_tile_place += row_offset + ram.map_place_offset;
	floor_edge_x = SCROLL_AXIS(map->scroll_x)->position + MAP_OFFSET(map->offset_x)->value;
	ram.floor_map_place = ADDRESS(&ram.floor_map) + ((uint8_t)(floor_edge_x >> 1) >> 2);
	area_lists = DATA_LIST(uint16_t, map->maps);
	scene_number = ram.map_scene;
	if ((scene_number & 0x80u) != 0u)
	{
		area_lists = DATA_LIST(uint16_t, map->maps_high);
		scene_number &= 0x7Fu;
	}
	area = &DATA_LIST(struct scene_area, area_lists[scene_number])[ram.map_area];
	ram.map_bank = area->bank;
	ram.window_bank = area->bank;
	map_strips = LIST_OF(area->bank, uint16_t, area->address);
	map_edge_x = SCROLL_AXIS(map->scroll_x)->position + MAP_OFFSET(map->offset_x)->value;
	map_cell = map_strips[map_edge_x >> 8];
	strip_column = (map_edge_x >> 4) & 0xEu;
	ram.map_place_offset = strip_column;
	ram.map_column_cell = map_cell + strip_column;
	ram.map_draw_scroll = SCROLL_AXIS(map->scroll_y)->position;
	half_edge_y = (int16_t)(ram.map_draw_scroll + MAP_OFFSET(map->offset_y2)->value) >> 1;
	cell_offset = (half_edge_y & ~0xFu) + ram.map_place_offset;
	map_cell += cell_offset;
	column_scroll_x = SCROLL_AXIS(map->scroll_x)->position;
	*p_block_column = ((column_scroll_x + MAP_OFFSET(map->offset_x)->value) >> 3) & 3u;
	*p_map_cell = map_cell;
}

/* For a tile layer's row at its scroll y: its tiles' place, the floor map's row, the map's cell at that
   y and the scroll x (the area's bank switched in and kept), the step to the next strip, and the tile's
   row in the block. */
void find_layer_row(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_row)
{
	const struct scene_area *area = NULL;
	const struct layer_map *map = NULL;
	uint8_t scene_number = 0, strip_index = 0, scroll_x_low = 0;
	const uint16_t *area_lists = NULL, *map_strips = NULL;
	uint16_t row_offset = 0, tile_offset = 0, map_scroll_x = 0, strip_length = 0, map_view_y = 0, half_edge_y = 0, cell_offset = 0, row_view_y = 0;

	ram.map_layer = layer;
	map = layer_maps[layer];
	*p_tile_place = map->tiles;
	ram.map_draw_scroll = SCROLL_AXIS(map->scroll_x)->position;
	ram.map_place_offset = (uint8_t)((ram.map_draw_scroll & ~0x1Fu) >> 1) >> 2;
	row_offset = 0x40u * ((uint8_t)(SCROLL_AXIS(map->scroll_y)->position + MAP_OFFSET(map->offset_y)->value) >> 3);
	tile_offset = row_offset + ram.map_place_offset;
	*p_tile_place += tile_offset;
	ram.floor_map_place = ADDRESS(&ram.floor_map) + tile_offset;
	area_lists = DATA_LIST(uint16_t, map->maps);
	scene_number = ram.map_scene;
	if ((scene_number & 0x80u) != 0u)
	{
		area_lists = DATA_LIST(uint16_t, map->maps_high);
		scene_number &= 0x7Fu;
	}
	area = &DATA_LIST(struct scene_area, area_lists[scene_number])[ram.map_area];
	ram.map_bank = area->bank;
	ram.window_bank = area->bank;
	map_strips = LIST_OF(area->bank, uint16_t, area->address);
	map_scroll_x = SCROLL_AXIS(map->scroll_x)->position;
	strip_index = map_scroll_x >> 8;
	scroll_x_low = map_scroll_x;
	ram.map_strip_step = map_strips[strip_index];
	strip_length = map_strips[strip_index + 1] - ram.map_strip_step;
	ram.map_strip_step = strip_length - 0x10u;
	*p_map_cell = map_strips[strip_index];
	ram.map_place_offset = (scroll_x_low >> 4) & 0xEu;
	map_view_y = SCROLL_AXIS(map->scroll_y)->position + MAP_OFFSET(map->offset_y)->value;
	half_edge_y = (int16_t)(map_view_y + MAP_OFFSET(map->offset_y2)->value) >> 1;
	cell_offset = (half_edge_y & ~0xFu) + ram.map_place_offset;
	*p_map_cell += cell_offset;
	row_view_y = SCROLL_AXIS(map->scroll_y)->position + MAP_OFFSET(map->offset_y)->value;
	*p_block_row = ((row_view_y + MAP_OFFSET(map->offset_y2)->value) >> 1) & 0xCu;
}

/* Draws a column of a map block's 4 x 4 tiles down the tiles, with the block's colour. */
uint16_t draw_block_column(const uint8_t *block, uint16_t tile_place, uint8_t block_column)
{
	uint8_t colour = 0;
	const uint8_t *tile_cell = NULL;

	colour = *block;
	tile_cell = block + block_column + 2;
	for (ram.block_cells_left = 4u; ram.block_cells_left != 0u; ram.block_cells_left--)
	{
		put_tile_colour(tile_place, colour);
		put_tile(tile_place, *tile_cell);
		tile_cell += 4;
		tile_place += LAYER_COLUMNS;
	}
	return tile_place;
}

/* Draws a row of a map block's 4 x 4 tiles across the tiles, with the block's colour. */
uint16_t draw_block_row(const uint8_t *block, uint16_t tile_place, uint8_t block_row)
{
	uint8_t colour = 0, tile = 0;
	const uint8_t *tile_cell = NULL;

	colour = *block;
	tile_cell = block + block_row + 2;
	for (ram.block_cells_left = 4u; ram.block_cells_left != 0u; ram.block_cells_left--)
	{
		tile = *tile_cell;
		tile_cell++;
		put_tile_colour(tile_place, colour);
		put_tile(tile_place, tile);
		tile_place++;
	}
	return tile_place;
}

/* Copies a column of a map block's floor pattern (block_tile_flags) down the floor map, keeping the
   column in floor_pattern_offset. */
uint16_t copy_block_floor_column(const uint8_t *block, struct floor_map_cell *floor_place, int8_t block_column)
{
	const uint8_t *pattern_cell = NULL;
	uint16_t pattern_offset = 0;

	ram.floor_pattern_offset = block_column;
	ram.floor_pattern = block[1];
	pattern_offset = ram.floor_pattern * 0x10u;
	pattern_cell = block_tile_flags + pattern_offset + ram.floor_pattern_offset;
	for (ram.block_cells_left = 4u; ram.block_cells_left != 0u; ram.block_cells_left--)
	{
		floor_place->value = *pattern_cell;
		pattern_cell += 4;
		floor_place = AFTER(floor_place, 64);
	}
	return ADDRESS(floor_place);
}

/* Copies 4 cells of a map block's floor pattern across the floor map, from the offset the last column
   copy left in floor_pattern_offset (not the row its caller asks for). */
uint16_t copy_block_floor_row(const uint8_t *block, struct floor_map_cell *floor_place)
{
	const uint8_t *pattern_cell = NULL;
	uint16_t pattern_offset = 0;

	ram.floor_pattern = block[1];
	pattern_offset = ram.floor_pattern * 0x10u;
	pattern_cell = block_tile_flags + pattern_offset + ram.floor_pattern_offset;
	for (ram.block_cells_left = 4u; ram.block_cells_left != 0u; ram.block_cells_left--)
	{
		floor_place->value = *pattern_cell;
		floor_place = AFTER(floor_place, 1);
		pattern_cell++;
	}
	return ADDRESS(floor_place);
}

/* Draws a column of 8 map blocks (256 pixels) of tiles down the tiles from the map's cells, wrapping at
   the layer's bottom. */
void draw_map_column(uint16_t tile_place, uint8_t block_column, uint16_t map_cell)
{
	uint8_t wrapped = 0;
	uint16_t block_number = 0, map_word = 0, next_scroll = 0;
	const uint8_t *block = NULL;

	ram.block_tile_column = block_column;
	for (ram.map_column_blocks_left = 8u; ram.map_column_blocks_left != 0u; ram.map_column_blocks_left--)
	{
		ram.window_bank = ram.map_bank;
		ram.column_map_cell = map_cell;
		map_word = *DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell);
		block_number = (((map_word >> 8) & 3u) << 8) | (uint8_t)map_word;
		block = find_map_block(block_number);
		tile_place = draw_block_column(block, tile_place, ram.block_tile_column);
		next_scroll = ram.map_draw_scroll + 0x20u;
		wrapped = (next_scroll >> 8) ^ (ram.map_draw_scroll >> 8);
		if ((wrapped & 1u) != 0u)
			tile_place -= LAYER_TILES;
		ram.map_draw_scroll = (wrapped << 8) | (uint8_t)next_scroll;
		map_cell = ram.column_map_cell + 0x10u;
	}
}

/* Fills a column of the floor map from 8 map blocks' floor patterns (256 pixels), wrapping at its 32nd
   row. */
void fill_floor_map_column(uint8_t block_column, uint16_t map_cell)
{
	uint8_t block_column_2 = 0, wrapped = 0;
	const uint8_t *block = NULL;
	uint16_t next_scroll = 0;

	ram.block_tile_column = block_column;
	for (ram.map_column_blocks_left = 8u; ram.map_column_blocks_left != 0u; ram.map_column_blocks_left--)
	{
		ram.window_bank = ram.map_bank;
		ram.column_map_cell = map_cell;
		block = find_map_block(*DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell));
		block_column_2 = ram.block_tile_column;
		ram.floor_map_place = copy_block_floor_column(block, FLOOR_MAP_CELL(ram.floor_map_place), block_column_2);
		next_scroll = ram.map_draw_scroll + 0x20u;
		wrapped = (next_scroll >> 8) ^ (ram.map_draw_scroll >> 8);
		if ((wrapped & 1u) != 0u)
			ram.floor_map_place -= LAYER_TILES;
		ram.map_draw_scroll = (wrapped << 8) | (uint8_t)next_scroll;
		map_cell = ram.column_map_cell + 0x10u;
	}
}

/* Draws a row of 12 map blocks of tiles across the tiles from the map's cells, wrapping at its right
   edge and going on into the next strip of the map. */
void draw_map_row(uint16_t map_cell, uint16_t tile_place, uint8_t block_row)
{
	uint8_t wrapped = 0;
	uint16_t block_number = 0, map_word = 0;
	const uint8_t *block = NULL;

	ram.block_tile_row = block_row;
	for (ram.map_row_blocks_left = 0xCu; ram.map_row_blocks_left != 0u; ram.map_row_blocks_left--)
	{
		ram.window_bank = ram.map_bank;
		map_word = *DATA_OF(ram.map_bank, uint16_t, map_cell);
		map_cell += 2u;
		block_number = (((map_word >> 8) & 3u) << 8) | (uint8_t)map_word;
		block = find_map_block(block_number);
		tile_place = draw_block_row(block, tile_place, ram.block_tile_row);
		ram.map_next_scroll = ram.map_draw_scroll + 0x20u;
		wrapped = ram.map_next_scroll >> 8;
		wrapped ^= ram.map_draw_scroll >> 8;
		if ((wrapped & 2u) != 0u)
			tile_place -= LAYER_COLUMNS;
		if ((wrapped & 1u) != 0u)
			map_cell += ram.map_strip_step;
		ram.map_draw_scroll = ram.map_next_scroll;
	}
}

/* Fills a row of the floor map from 11 map blocks' floor patterns, wrapping at its right edge and going
   on into the next strip of the map. */
void fill_floor_map_row(uint16_t map_cell, uint8_t block_row)
{
	uint8_t wrapped = 0;
	const uint8_t *block = NULL;
	uint16_t map_word = 0;

	ram.block_tile_row = block_row;
	for (ram.map_row_blocks_left = 0xBu; ram.map_row_blocks_left != 0u; ram.map_row_blocks_left--)
	{
		ram.window_bank = ram.map_bank;
		map_word = *DATA_OF(ram.map_bank, uint16_t, map_cell);
		map_cell += 2u;
		block = find_map_block(map_word);
		ram.floor_map_place = copy_block_floor_row(block, FLOOR_MAP_CELL(ram.floor_map_place));
		ram.map_next_scroll = ram.map_draw_scroll + 0x20u;
		wrapped = ram.map_next_scroll >> 8;
		wrapped ^= ram.map_draw_scroll >> 8;
		if ((wrapped & 2u) != 0u)
			ram.floor_map_place -= LAYER_COLUMNS;
		if ((wrapped & 1u) != 0u)
			map_cell += ram.map_strip_step;
		ram.map_draw_scroll = ram.map_next_scroll;
	}
}

/* The address of a map block by its number, in the block array of the layer the map is being drawn for
   (its bank switched in). */
const uint8_t *find_map_block(uint16_t block_number)
{
	ram.map_block = block_number;
	switch (ram.map_layer & 0x7Fu)
	{
	case FIND_LAYER_A_BLOCK:
		return find_layer_a_block();
	case FIND_LAYER_B_BLOCK:
		return find_layer_b_block();
	}
	unreachable();
}

/* The address of one of layer A's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_a), its bank switched in. */
const uint8_t *find_layer_a_block(void)
{
	const struct scene_area *area = NULL, **scene_lists = NULL;
	uint8_t scene_number = 0;
	uint16_t address = 0, block_number = 0, number_by = 0;

	scene_lists = block_scenes_a;
	scene_number = ram.map_scene;
	if ((scene_number & 0x80u) != 0u)
	{
		scene_lists = block_scenes_a_high;
		scene_number &= 0x7Fu;
	}
	area = &scene_lists[scene_number][ram.map_area];
	ram.window_bank = area->bank;
	address = area->address;
	block_number = ram.map_block;
	ram.map_block = block_number << 1;
	number_by = block_number << 4;
	return LIST_OF(area->bank, uint8_t, address + (number_by + ram.map_block));
}

/* The address of one of layer B's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_b), its bank switched in. */
const uint8_t *find_layer_b_block(void)
{
	const struct scene_area *area = NULL, **scene_lists = NULL;
	uint8_t scene_number = 0;
	uint16_t address = 0, block_number = 0, number_by = 0;

	scene_lists = block_scenes_b;
	scene_number = ram.map_scene;
	if ((scene_number & 0x80u) != 0u)
	{
		scene_lists = block_scenes_b_high;
		scene_number &= 0x7Fu;
	}
	area = &scene_lists[scene_number][ram.map_area];
	ram.window_bank = area->bank;
	address = area->address;
	block_number = ram.map_block;
	ram.map_block = block_number << 1;
	number_by = block_number << 4;
	return LIST_OF(area->bank, uint8_t, address + (number_by + ram.map_block));
}

/* Sets the pages the layers' tiles are of for the map's scene and area (layer_modes). */
void set_area_tile_banks(void)
{
	uint8_t scene_number = 0;
	const struct layer_mode **mode_lists = NULL;
	const struct layer_mode *area_mode = NULL;

	mode_lists = layer_modes;
	scene_number = ram.map_scene;
	if ((scene_number & 0x80u) != 0u)
	{
		mode_lists = layer_modes_high;
		scene_number &= 0x7Fu;
	}
	area_mode = &mode_lists[scene_number][ram.map_area];
	set_tile_pages(area_mode->tile_banks_01, area_mode->tile_banks_23);
}
