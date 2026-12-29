/**
 *    Name:        video/background_maps.c
 *    Description: the tile layers' maps: the edges drawn as they scroll, whole layers, the floor map, tile pictures, the tile banks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* In the IRQ: marks a column of each tile layer to draw when its scroll x crossed 8 pixels since last
   frame, a row when its scroll y did (and the floor map's, from the floor layer), then draws the marked
   ones, one column and one row a frame unless draw_all_layer_edges is set. */
void draw_scrolled_layer_edges(void)
{
	uint8_t layers_to_draw = 0;
	uint8_t edge_bit = 0, edge_number = 0;
	uint8_t column_layers_left = 0, row_layers_left = 0;

	if (ram.layer_a_edges_on != 0u)
	{
		if (ram.layer_columns_on != 0u && ((ram.layer_a_last_scroll_x == 0u && ram.layer_a_scroll_x != 0u) || (((uint8_t)ram.layer_a_scroll_x ^ (uint8_t)ram.layer_a_last_scroll_x) & 8u) != 0u))
		{
			layers_to_draw = ram.layer_columns_to_draw | 2u;
			if (ram.camera_main_layer == 0u)
				layers_to_draw |= 4u;
			ram.layer_columns_to_draw = layers_to_draw;
		}
		if (ram.layer_rows_on != 0u && ((ram.layer_a_last_scroll_y == 0u && ram.layer_a_scroll_y != 0u) || (((uint8_t)ram.layer_a_scroll_y ^ (uint8_t)ram.layer_a_last_scroll_y) & 8u) != 0u))
		{
			layers_to_draw = ram.layer_rows_to_draw | 2u;
			if (ram.camera_main_layer == 0u)
				layers_to_draw |= 4u;
			ram.layer_rows_to_draw = layers_to_draw;
		}
	}
	if (ram.layer_b_edges_on != 0u)
	{
		if (ram.layer_columns_on != 0u && ((ram.layer_b_last_scroll_x == 0u && ram.layer_b_scroll_x != 0u) || (((uint8_t)ram.layer_b_scroll_x ^ (uint8_t)ram.layer_b_last_scroll_x) & 8u) != 0u))
		{
			layers_to_draw = ram.layer_columns_to_draw | 1u;
			if (ram.camera_main_layer != 0u)
				layers_to_draw |= 4u;
			ram.layer_columns_to_draw = layers_to_draw;
		}
		if (ram.layer_rows_on != 0u && ((ram.layer_b_last_scroll_y == 0u && ram.layer_b_scroll_y != 0u) || (((uint8_t)ram.layer_b_scroll_y ^ (uint8_t)ram.layer_b_last_scroll_y) & 8u) != 0u))
		{
			layers_to_draw = ram.layer_rows_to_draw | 1u;
			if (ram.camera_main_layer != 0u)
				layers_to_draw |= 4u;
			ram.layer_rows_to_draw = layers_to_draw;
		}
	}
	edge_bit = 4u;
	edge_number = 3u;
	do
	{
		if ((edge_bit & ram.layer_columns_to_draw) != 0u)
		{
			switch ((int8_t)(uint8_t)((uint32_t)edge_number << 1))
			{
			case 0:
			case 6:
				draw_floor_map_column();
				break;
			case 2:
				draw_layer_b_column();
				break;
			case 4:
				draw_layer_a_column();
				break;
			}
			ram.layer_columns_to_draw &= ~edge_bit;
			if (ram.draw_all_layer_edges == 0u)
				break;
		}
		edge_bit = edge_bit >> 1;
		column_layers_left = edge_number;
		edge_number = column_layers_left - 1u;
	} while (column_layers_left != 1u);
	edge_bit = 4u;
	edge_number = 3u;
	do
	{
		if ((edge_bit & ram.layer_rows_to_draw) != 0u)
		{
			switch ((int8_t)(uint8_t)((uint32_t)edge_number << 1))
			{
			case 0:
			case 6:
				draw_floor_map_row();
				break;
			case 2:
				draw_layer_b_row();
				break;
			case 4:
				draw_layer_a_row();
				break;
			}
			ram.layer_rows_to_draw &= ~edge_bit;
			if (ram.draw_all_layer_edges == 0u)
				break;
		}
		edge_bit = edge_bit >> 1;
		row_layers_left = edge_number;
		edge_number = row_layers_left - 1u;
	} while (row_layers_left != 1u);
}

/* Fills the floor map's column at the floor layer's scroll x from its map's blocks. */
void draw_floor_map_column(void)
{
	uint16_t ignored16 = 0, layer_and_block_column = 0, map_cell = 0;

	layer_and_block_column = (uint32_t)ram.camera_main_layer << 8;
	find_layer_column(&map_cell, &ignored16, &layer_and_block_column);
	leftover_y = map_cell;
	fill_floor_map_column((uint8_t)layer_and_block_column);
}

/* Fills the floor map's row at the floor layer's scroll y from its map's blocks. */
void draw_floor_map_row(void)
{
	uint16_t ignored16 = 0, layer_and_block_row = 0, map_cell = 0;

	layer_and_block_row = (uint32_t)ram.camera_main_layer << 8;
	find_layer_row(&map_cell, &ignored16, &layer_and_block_row);
	fill_floor_map_row(map_cell, (uint8_t)layer_and_block_row);
}

/* Draws layer A's column of tiles at its scroll x from its map. */
void draw_layer_a_column(void)
{
	uint16_t layer_and_block_column = 0, map_cell = 0, tile_place = 0;

	layer_and_block_column = 0u;
	find_layer_column(&map_cell, &tile_place, &layer_and_block_column);
	leftover_y = map_cell;
	draw_map_column(tile_place, (uint8_t)layer_and_block_column);
}

/* Draws layer B's column of tiles at its scroll x from its map. */
void draw_layer_b_column(void)
{
	uint16_t layer_and_block_column = 0, map_cell = 0, tile_place = 0;

	layer_and_block_column = 0x100u;
	find_layer_column(&map_cell, &tile_place, &layer_and_block_column);
	leftover_y = map_cell;
	draw_map_column(tile_place, (uint8_t)layer_and_block_column);
}

/* Draws layer A's row of tiles at its scroll y from its map. */
void draw_layer_a_row(void)
{
	uint16_t layer_and_block_row = 0, map_cell = 0, tile_place = 0;

	layer_and_block_row = 0u;
	find_layer_row(&map_cell, &tile_place, &layer_and_block_row);
	draw_map_row(map_cell, tile_place, (uint8_t)layer_and_block_row);
}

/* Draws layer B's row of tiles at its scroll y from its map. */
void draw_layer_b_row(void)
{
	uint16_t layer_and_block_row = 0, map_cell = 0, tile_place = 0;

	layer_and_block_row = 0x100u;
	find_layer_row(&map_cell, &tile_place, &layer_and_block_row);
	draw_map_row(map_cell, tile_place, (uint8_t)layer_and_block_row);
}

/* Draws a number of columns of a tile layer (0 A, 1 B) from its scroll x on, 8 pixels apart (38 for the
   whole screen), then puts its x offset back to 0 and the bank as it was. */
void draw_layer_columns(uint16_t layer_and_columns, uint16_t *p_layer_map, uint16_t *p_tile_place)
{
	uint8_t layer = 0;
	uint16_t layer_and_block_column = 0, layer_map = 0, map_cell = 0, tile_place = 0;
	uint8_t columns_to_go = 0, kept_layer = 0, saved_window_bank = 0, saved_layer_map_low = 0, saved_layer_map_high = 0;
	uint8_t columns_left_before = 0;
	uint16_t layer_offset_x = 0, next_offset_x = 0;
	struct map_offset *offset_x = NULL, *offset_x_2 = NULL, *offset_x_3 = NULL;

	layer = (uint8_t)(layer_and_columns >> 8);
	columns_to_go = (uint8_t)layer_and_columns;
	kept_layer = layer;
	layer_map = layer_maps[layer & 0x7Fu];
	saved_window_bank = ram.window_bank;
	do
	{
		saved_layer_map_high = layer_map >> 8;
		saved_layer_map_low = (uint8_t)layer_map;
		layer_and_block_column = (uint32_t)kept_layer << 8;
		find_layer_column(&map_cell, &tile_place, &layer_and_block_column);
		leftover_y = map_cell;
		tile_place = draw_map_column(tile_place, (uint8_t)layer_and_block_column);
		layer_map = ((uint32_t)saved_layer_map_high << 8) | saved_layer_map_low;
		offset_x = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
		layer_offset_x = offset_x->value;
		next_offset_x = layer_offset_x + 8u;
		offset_x_2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
		offset_x_2->value = next_offset_x;
		columns_left_before = columns_to_go;
		columns_to_go = columns_left_before - 1u;
	} while (columns_left_before != 1u);
	offset_x_3 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	offset_x_3->value = 0u;
	ram.window_bank = saved_window_bank;
	set_lines(ram.window_bank);
	*p_layer_map = layer_map;
	*p_tile_place = tile_place;
}

/* Draws a number of columns of a tile layer from its scroll x on and fills the floor map's same columns
   from its map, then puts its x offset back to 0. */
void draw_layer_columns_with_floor_map(uint16_t layer_and_columns)
{
	uint8_t layer = 0;
	uint16_t ignored16 = 0, layer_and_block_column = 0, layer_map = 0, map_cell = 0, tile_place = 0;
	uint8_t columns_to_go = 0, kept_layer = 0, saved_layer_map_low = 0, saved_layer_map_high = 0;
	uint8_t columns_left_before = 0;
	uint16_t layer_offset_x = 0, next_offset_x = 0;
	struct map_offset *offset_x = NULL, *offset_y = NULL, *layer_offset_x_at = NULL, *layer_offset_x_to = NULL, *cleared_offset_x_at = NULL;

	layer = (uint8_t)(layer_and_columns >> 8);
	columns_to_go = (uint8_t)layer_and_columns;
	kept_layer = layer;
	layer_map = layer_maps[layer & 0x7Fu];
	offset_x = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	offset_x->value = 0u;
	offset_y = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y);
	offset_y->value = 0u;
	do
	{
		saved_layer_map_high = layer_map >> 8;
		saved_layer_map_low = (uint8_t)layer_map;
		layer_and_block_column = (uint32_t)kept_layer << 8;
		find_layer_column(&map_cell, &tile_place, &layer_and_block_column);
		leftover_y = map_cell;
		draw_map_column(tile_place, (uint8_t)layer_and_block_column);
		layer_map = ((uint32_t)saved_layer_map_high << 8) | saved_layer_map_low;
		saved_layer_map_high = layer_map >> 8;
		saved_layer_map_low = (uint8_t)layer_map;
		layer_and_block_column = (uint32_t)kept_layer << 8;
		find_layer_column(&map_cell, &ignored16, &layer_and_block_column);
		leftover_y = map_cell;
		fill_floor_map_column((uint8_t)layer_and_block_column);
		layer_map = ((uint32_t)saved_layer_map_high << 8) | saved_layer_map_low;
		layer_offset_x_at = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
		layer_offset_x = layer_offset_x_at->value;
		next_offset_x = layer_offset_x + 8u;
		layer_offset_x_to = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
		layer_offset_x_to->value = next_offset_x;
		columns_left_before = columns_to_go;
		columns_to_go = columns_left_before - 1u;
	} while (columns_left_before != 1u);
	cleared_offset_x_at = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	cleared_offset_x_at->value = 0u;
}

/* Draws a picture of tiles (tile_pictures) into the tile RAM in its colour, or, with bit 7 of the
   number, blank tiles over its place. */
void draw_tile_picture(uint16_t picture_number)
{
	uint8_t colour = 0, number = 0, tile = 0;
	uint16_t picture = 0, place = 0, places = 0, tile_bytes = 0;
	uint8_t columns_left_before = 0, rows_left_before = 0;
	uint16_t tile_picture_entry = 0, place_at = 0, width_at = 0, height_at = 0, colour_at = 0, tile_at = 0, written_place = 0;

	number = (uint8_t)(picture_number >> 8);
	places = tile_pictures_ADDRESS;
	if ((int8_t)number < 0)
	{
		number = 0u;
		ram.picture_blank++;
	}
	tile_picture_entry = TILE_PICTURE_ENTRY(places + (number & 0x7Fu) * 0x2u);
	ram.window_bank = TILE_PICTURE_PLACE(tile_picture_entry)->bank;
	set_lines(ram.window_bank);
	place_at = tile_picture_entry + 1u;
	place = TILE_PICTURE_PLACE(place_at - 0x1u)->tiles;
	picture = TILE_PICTURE_PLACE(place_at - 0x1u)->picture;
	width_at = picture;
	ram.picture_width = TILE_PICTURE(width_at)->width;
	height_at = width_at + 1u;
	ram.picture_rows_left = TILE_PICTURE(height_at - 0x1u)->height;
	colour_at = height_at + 1u;
	tile_bytes = colour_at + 1u;
	ram.picture_colour = TILE_PICTURE(colour_at - 0x2u)->colour;
	do
	{
		ram.picture_columns_left = ram.picture_width;
		colour = ram.picture_colour;
		do
		{
			mem_write8(place - 0x2000u, colour);
			tile_at = tile_bytes;
			tile_bytes = tile_at + 1u;
			tile = mem_read8(tile_at);
			if (ram.picture_blank != 0u)
				tile = 1u;
			written_place = place;
			place = written_place + 1u;
			mem_write8(written_place, tile);
			columns_left_before = ram.picture_columns_left;
			ram.picture_columns_left = columns_left_before - 1u;
		} while (columns_left_before != 1u);
		place += (int8_t)(0x40u - ram.picture_width);
		rows_left_before = ram.picture_rows_left;
		ram.picture_rows_left = rows_left_before - 1u;
	} while (rows_left_before != 1u);
}

/* For a tile layer's column at its scroll x: its place in the tile RAM, the floor map's column, the
   map's cell at that x and the scroll y (the area's bank switched in and kept), and the tile's column in
   the block. */
void find_layer_column(uint16_t *p_map_cell, uint16_t *p_tile_place, uint16_t *p_strip_and_block_column)
{
	uint16_t strip_and_block_column = (uint16_t)*p_strip_and_block_column;
	uint32_t carry = 0;
	uint8_t b = 0, edge_y_high = 0, layer = 0, scene_number = 0;
	uint16_t area_lists = 0, layer_map = 0, map_cell = 0, scene_area = 0, tile_place = 0;
	uint8_t strip_low = 0, strip_high = 0;
	uint8_t scene_byte = 0, bank = 0, bank_2 = 0;
	uint16_t tile_scroll_x = 0, tile_edge_x = 0, tile_scroll_y = 0, row_offset = 0, tile_offset = 0, floor_scroll_x = 0, floor_edge_x = 0, maps = 0, maps_high = 0, map_scroll_x = 0, map_edge_x = 0, map_scroll_y = 0, map_edge_y = 0, cell_offset = 0, column_scroll_x = 0, column_edge_x = 0;
	struct map_offset *offset_x = NULL, *offset_x_2 = NULL, *offset_x_3 = NULL, *offset_y2 = NULL, *offset_x_4 = NULL;
	struct scroll_axis *scroll_x = NULL, *scroll_y = NULL, *scroll_x_2 = NULL, *scroll_x_3 = NULL, *scroll_y_2 = NULL, *scroll_x_4 = NULL;

	layer = (uint8_t)(strip_and_block_column >> 8);
	ram.map_layer = layer;
	layer_map = layer_maps[(int8_t)((uint8_t)((uint32_t)layer << 1)) / 2];
	tile_place = LAYER_MAP(layer_map)->tiles;
	scroll_x = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	tile_scroll_x = scroll_x->position;
	offset_x = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	tile_edge_x = tile_scroll_x + offset_x->value;
	carry = (tile_edge_x >> 8) & 1u;
	ram.map_place_offset = ((uint8_t)(((uint8_t)tile_edge_x >> 1) | (carry << 7)) >> 1) >> 1;
	scroll_y = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_y);
	tile_scroll_y = scroll_y->position;
	b = (uint8_t)tile_scroll_y;
	ram.map_draw_scroll = ((uint32_t)(tile_scroll_y >> 8) << 8) | b;
	row_offset = 0x40u * ((((b & 0xE0u) >> 1) >> 1) >> 1);
	tile_offset = row_offset + ram.map_place_offset;
	tile_place += tile_offset;
	scroll_x_2 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	floor_scroll_x = scroll_x_2->position;
	offset_x_2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	floor_edge_x = floor_scroll_x + offset_x_2->value;
	carry = (floor_edge_x >> 8) & 1u;
	ram.floor_map_place = ADDRESS(&ram.floor_map) + (((uint8_t)(((uint8_t)floor_edge_x >> 1) | (carry << 7)) >> 1) >> 1);
	maps = LAYER_MAP(layer_map)->maps;
	area_lists = maps;
	scene_byte = ram.map_scene;
	scene_number = scene_byte;
	if ((int8_t)scene_byte < 0)
	{
		maps_high = LAYER_MAP(layer_map)->maps_high;
		area_lists = maps_high;
		scene_number &= 0x7Fu;
	}
	scene_area = SCENE_AREA_LIST(area_lists + (int8_t)((uint32_t)scene_number << 1)) + (int8_t)(((uint32_t)ram.map_area << 1) << 1);
	bank = SCENE_AREA(scene_area)->bank;
	ram.map_bank = bank;
	bank_2 = SCENE_AREA(scene_area)->bank;
	ram.window_bank = bank_2;
	set_lines(ram.window_bank);
	scroll_x_3 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	map_scroll_x = scroll_x_3->position;
	offset_x_3 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	map_edge_x = map_scroll_x + offset_x_3->value;
	map_cell = mem_read16(SCENE_AREA(scene_area)->address + (int8_t)((uint32_t)(map_edge_x >> 8) << 1));
	b = (((((uint8_t)map_edge_x >> 1) >> 1) >> 1) >> 1) & 0xEu;
	ram.map_place_offset = b;
	strip_high = map_cell >> 8;
	strip_low = (uint8_t)map_cell;
	ram.map_column_cell = map_cell + b;
	scroll_y_2 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_y);
	map_scroll_y = scroll_y_2->position;
	edge_y_high = (uint8_t)(map_scroll_y >> 8);
	b = (uint8_t)map_scroll_y;
	ram.map_draw_scroll = ((uint32_t)edge_y_high << 8) | b;
	offset_y2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y2);
	map_edge_y = (((uint32_t)edge_y_high << 8) | b) + offset_y2->value;
	edge_y_high = (uint8_t)(map_edge_y >> 8);
	carry = edge_y_high & 1u;
	cell_offset = (((uint32_t)(uint8_t)((int8_t)edge_y_high >> 1) << 8) | ((((uint8_t)map_edge_y >> 1) | (carry << 7)) & 0xF0u)) + ram.map_place_offset;
	map_cell = (((uint32_t)strip_high << 8) | strip_low) + cell_offset;
	scroll_x_4 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	column_scroll_x = scroll_x_4->position;
	offset_x_4 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_x);
	column_edge_x = column_scroll_x + offset_x_4->value;
	strip_and_block_column = ((uint32_t)(column_edge_x >> 8) << 8) | (((((uint8_t)column_edge_x >> 1) >> 1) >> 1) & 3u);
	*p_map_cell = map_cell;
	*p_tile_place = tile_place;
	*p_strip_and_block_column = strip_and_block_column;
}

/* For a tile layer's row at its scroll y: its place in the tile RAM, the floor map's row, the map's cell
   at that y and the scroll x (the area's bank switched in and kept), the step to the next strip, and the
   tile's row in the block. */
void find_layer_row(uint16_t *p_map_cell, uint16_t *p_tile_place, uint16_t *p_strip_and_block_row)
{
	uint16_t strip_and_block_row = (uint16_t)*p_strip_and_block_row;
	uint32_t carry = 0;
	uint8_t a = 0, b = 0, layer = 0, scene_number = 0;
	uint16_t address = 0, area_lists = 0, layer_map = 0, map_cell = 0, scene_area = 0, tile_place = 0;
	uint8_t saved_layer_map_low = 0, saved_layer_map_high = 0, scroll_x_low = 0, strip_word = 0;
	uint8_t scene_byte = 0, bank = 0, bank_2 = 0;
	uint16_t tile_scroll_x = 0, row_offset = 0, tile_offset = 0, maps = 0, maps_high = 0, map_scroll_x = 0, next_strip = 0, strip_length = 0, strip_last_row = 0, map_scroll_y = 0, map_view_y = 0, map_edge_y = 0, cell_offset = 0, row_scroll_y = 0, row_view_y = 0, row_edge_y = 0;
	struct map_offset *offset_y = NULL, *offset_y_2 = NULL, *offset_y2 = NULL, *offset_y_3 = NULL, *offset_y2_2 = NULL;
	struct scroll_axis *scroll_x = NULL, *scroll_y = NULL, *scroll_x_2 = NULL, *scroll_y_2 = NULL, *scroll_y_3 = NULL;

	layer = (uint8_t)(strip_and_block_row >> 8);
	ram.map_layer = layer;
	layer_map = layer_maps[(int8_t)((uint8_t)((uint32_t)layer << 1)) / 2];
	tile_place = LAYER_MAP(layer_map)->tiles;
	scroll_x = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	tile_scroll_x = scroll_x->position;
	a = (uint8_t)(tile_scroll_x >> 8);
	b = (uint8_t)tile_scroll_x;
	ram.map_draw_scroll = ((uint32_t)a << 8) | b;
	carry = a & 1u;
	ram.map_place_offset = ((uint8_t)(((b & 0xE0u) >> 1) | (carry << 7)) >> 1) >> 1;
	scroll_y = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_y);
	offset_y = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y);
	row_offset = 0x40u * ((((uint8_t)((uint8_t)scroll_y->position + offset_y->value) >> 1) >> 1) >> 1);
	tile_offset = row_offset + ram.map_place_offset;
	a = (uint8_t)(tile_offset >> 8);
	b = (uint8_t)tile_offset;
	tile_place += ((uint32_t)a << 8) | b;
	ram.floor_map_place = ADDRESS(&ram.floor_map) + (((uint32_t)a << 8) | b);
	maps = LAYER_MAP(layer_map)->maps;
	area_lists = maps;
	scene_byte = ram.map_scene;
	scene_number = scene_byte;
	if ((int8_t)scene_byte < 0)
	{
		maps_high = LAYER_MAP(layer_map)->maps_high;
		area_lists = maps_high;
		scene_number &= 0x7Fu;
	}
	scene_area = SCENE_AREA_LIST(area_lists + (int8_t)((uint32_t)scene_number << 1)) + (int8_t)(((uint32_t)ram.map_area << 1) << 1);
	bank = SCENE_AREA(scene_area)->bank;
	ram.map_bank = bank;
	bank_2 = SCENE_AREA(scene_area)->bank;
	ram.window_bank = bank_2;
	set_lines(ram.window_bank);
	address = SCENE_AREA(scene_area)->address;
	scroll_x_2 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_x);
	map_scroll_x = scroll_x_2->position;
	a = (uint32_t)(map_scroll_x >> 8) << 1;
	saved_layer_map_high = layer_map >> 8;
	saved_layer_map_low = (uint8_t)layer_map;
	scroll_x_low = map_scroll_x;
	strip_word = a;
	ram.map_strip_step = mem_read16(address + (int8_t)a);
	next_strip = mem_read16(address + (int8_t)(a + 2u));
	strip_length = next_strip - ram.map_strip_step;
	strip_last_row = strip_length - 0x10u;
	ram.map_strip_step = strip_last_row;
	layer_map = ((uint32_t)saved_layer_map_high << 8) | saved_layer_map_low;
	map_cell = mem_read16(address + (int8_t)strip_word);
	ram.map_place_offset = ((((scroll_x_low >> 1) >> 1) >> 1) >> 1) & 0xEu;
	scroll_y_2 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_y);
	map_scroll_y = scroll_y_2->position;
	offset_y_2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y);
	map_view_y = map_scroll_y + offset_y_2->value;
	offset_y2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y2);
	map_edge_y = map_view_y + offset_y2->value;
	a = (uint8_t)(map_edge_y >> 8);
	carry = a & 1u;
	cell_offset = (((uint32_t)(uint8_t)((int8_t)a >> 1) << 8) | ((((uint8_t)map_edge_y >> 1) | (carry << 7)) & 0xF0u)) + ram.map_place_offset;
	map_cell += cell_offset;
	scroll_y_3 = SCROLL_AXIS(LAYER_MAP(layer_map)->scroll_y);
	row_scroll_y = scroll_y_3->position;
	offset_y_3 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y);
	row_view_y = row_scroll_y + offset_y_3->value;
	offset_y2_2 = MAP_OFFSET(LAYER_MAP(layer_map)->offset_y2);
	row_edge_y = row_view_y + offset_y2_2->value;
	strip_and_block_row = ((uint32_t)(row_edge_y >> 8) << 8) | (((uint8_t)row_edge_y >> 1) & 0xCu);
	*p_map_cell = map_cell;
	*p_tile_place = tile_place;
	*p_strip_and_block_row = strip_and_block_row;
}

/* Draws a column of a map block's 4 x 4 tiles down the tile RAM, with the block's colour. */
uint16_t draw_block_column(uint16_t block, uint16_t tile_place, uint16_t block_column)
{
	uint8_t colour = 0, tile = 0;
	uint16_t tile_cell = 0;
	uint8_t cells_left_before = 0;
	uint16_t block_at = 0;

	ram.block_cells_left = 4u;
	block_at = block;
	colour = mem_read8(block_at);
	tile_cell = block_at + 2u + (int8_t)(block_column >> 8);
	do
	{
		tile = BLOCK_TILE(tile_cell);
		mem_write8(tile_place - 0x2000u, colour);
		mem_write8(tile_place, tile);
		tile_cell += 4u;
		tile_place += 0x40u;
		cells_left_before = ram.block_cells_left;
		ram.block_cells_left = cells_left_before - 1u;
	} while (cells_left_before != 1u);
	return tile_place;
}

/* Draws a row of a map block's 4 x 4 tiles across the tile RAM, with the block's colour. */
uint16_t draw_block_row(uint16_t block, uint16_t tile_place, uint16_t block_row)
{
	uint8_t colour = 0, tile = 0;
	uint16_t tile_cell = 0;
	uint8_t cells_left_before = 0;
	uint16_t block_at = 0, tile_at = 0, written_place = 0;

	ram.block_cells_left = 4u;
	block_at = block;
	colour = mem_read8(block_at);
	tile_cell = block_at + 2u + (int8_t)(block_row >> 8);
	do
	{
		tile_at = tile_cell;
		tile_cell = tile_at + 1u;
		tile = BLOCK_TILE(tile_at);
		mem_write8(tile_place - 0x2000u, colour);
		written_place = tile_place;
		tile_place = written_place + 1u;
		mem_write8(written_place, tile);
		cells_left_before = ram.block_cells_left;
		ram.block_cells_left = cells_left_before - 1u;
	} while (cells_left_before != 1u);
	return tile_place;
}

/* Copies a column of a map block's floor pattern (block_tile_flags) down the floor map, keeping the
   column in floor_pattern_offset. */
uint16_t copy_block_floor_column(uint16_t block, struct floor_map_cell *floor_place, uint16_t block_column)
{
	uint16_t pattern_cell = 0;
	uint8_t block_floor_pattern = 0, cells_left_before = 0;
	uint16_t pattern_offset = 0;

	ram.floor_pattern_offset = block_column >> 8;
	block_floor_pattern = mem_read8(block + 1u);
	ram.floor_pattern = block_floor_pattern;
	pattern_offset = ram.floor_pattern * 0x10u;
	pattern_cell = block_tile_flags_ADDRESS + pattern_offset + (int8_t)ram.floor_pattern_offset;
	ram.block_cells_left = 4u;
	do
	{
		floor_place->value = mem_read8(pattern_cell);
		pattern_cell += 4u;
		floor_place = AFTER(floor_place, 64);
		cells_left_before = ram.block_cells_left;
		ram.block_cells_left = cells_left_before - 1u;
	} while (cells_left_before != 1u);
	return ADDRESS(floor_place);
}

/* Copies 4 cells of a map block's floor pattern across the floor map, from the offset the last column
   copy left in floor_pattern_offset (not the row its caller asks for). */
uint16_t copy_block_floor_row(uint16_t block, uint16_t floor_place)
{
	uint16_t pattern_cell = 0;
	uint8_t block_floor_pattern = 0, cells_left_before = 0;
	uint16_t pattern_offset = 0, pattern_at = 0;
	struct floor_map_cell *written_place = NULL;

	block_floor_pattern = mem_read8(block + 1u);
	ram.floor_pattern = block_floor_pattern;
	pattern_offset = ram.floor_pattern * 0x10u;
	pattern_cell = block_tile_flags_ADDRESS + pattern_offset + (int8_t)ram.floor_pattern_offset;
	ram.block_cells_left = 4u;
	do
	{
		pattern_at = pattern_cell;
		pattern_cell = pattern_at + 1u;
		written_place = FLOOR_MAP_CELL(floor_place);
		floor_place = ADDRESS(written_place) + 1u;
		written_place->value = mem_read8(pattern_at);
		cells_left_before = ram.block_cells_left;
		ram.block_cells_left = cells_left_before - 1u;
	} while (cells_left_before != 1u);
	return floor_place;
}

/* Draws a column of 8 map blocks (256 pixels) of tiles down the tile RAM from the map's cells, wrapping
   at the tile RAM's bottom. */
uint16_t draw_map_column(uint16_t tile_place, uint8_t block_column)
{
	uint8_t next_scroll_low = 0, wrapped = 0;
	uint16_t block = 0, block_number = 0, tile_column = 0;
	uint8_t blocks_left_before = 0;
	uint16_t map_word = 0, drawn_scroll = 0, next_scroll = 0;

	ram.block_tile_column = block_column;
	ram.map_column_blocks_left = 8u;
	do
	{
		ram.window_bank = ram.map_bank;
		set_lines(ram.window_bank);
		map_word = mem_read16(leftover_y);
		ram.column_map_cell = leftover_y;
		block_number = (((map_word >> 8) & 3u) << 8) | (uint8_t)map_word;
		block = find_map_block(block_number);
		tile_column = (block_number & 0xFFu) | ((uint32_t)ram.block_tile_column << 8);
		tile_place = draw_block_column(block, tile_place, tile_column);
		drawn_scroll = ram.map_draw_scroll;
		next_scroll = drawn_scroll + 0x20u;
		next_scroll_low = (uint8_t)next_scroll;
		wrapped = (next_scroll >> 8) ^ (uint8_t)(ram.map_draw_scroll >> 8u);
		if ((wrapped & 1u) != 0u)
			tile_place -= 0x800u;
		ram.map_draw_scroll = ((uint32_t)wrapped << 8) | next_scroll_low;
		leftover_y = ram.column_map_cell + 0x10u;
		blocks_left_before = ram.map_column_blocks_left;
		ram.map_column_blocks_left = blocks_left_before - 1u;
	} while (blocks_left_before != 1u);
	return tile_place;
}

/* Fills a column of the floor map from 8 map blocks' floor patterns (256 pixels), wrapping at its 32nd
   row, with the board's sprite RAM view switched in meanwhile. */
void fill_floor_map_column(uint8_t block_column)
{
	uint8_t control = 0, next_scroll_low = 0, wrapped = 0;
	uint16_t block = 0, block_number = 0, floor_place = 0, tile_column = 0;
	uint8_t blocks_left_before = 0;
	uint16_t map_word = 0, drawn_scroll = 0, next_scroll = 0;

	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	ram.block_tile_column = block_column;
	ram.map_column_blocks_left = 8u;
	do
	{
		ram.window_bank = ram.map_bank;
		set_lines(ram.window_bank);
		map_word = mem_read16(leftover_y);
		ram.column_map_cell = leftover_y;
		block_number = map_word;
		block = find_map_block(block_number);
		floor_place = ram.floor_map_place;
		tile_column = (block_number & 0xFFu) | ((uint32_t)ram.block_tile_column << 8);
		floor_place = copy_block_floor_column(block, FLOOR_MAP_CELL(floor_place), tile_column);
		drawn_scroll = ram.map_draw_scroll;
		next_scroll = drawn_scroll + 0x20u;
		next_scroll_low = (uint8_t)next_scroll;
		wrapped = (next_scroll >> 8) ^ (uint8_t)(ram.map_draw_scroll >> 8u);
		if ((wrapped & 1u) != 0u)
			floor_place -= 0x800u;
		ram.map_draw_scroll = ((uint32_t)wrapped << 8) | next_scroll_low;
		ram.floor_map_place = floor_place;
		leftover_y = ram.column_map_cell + 0x10u;
		blocks_left_before = ram.map_column_blocks_left;
		ram.map_column_blocks_left = blocks_left_before - 1u;
	} while (blocks_left_before != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
}

/* Draws a row of 12 map blocks of tiles across the tile RAM from the map's cells, wrapping at its right
   edge and going on into the next strip of the map. */
void draw_map_row(uint16_t map_cell, uint16_t tile_place, uint8_t block_row)
{
	uint8_t wrapped = 0;
	uint16_t block = 0, block_number = 0, tile_row = 0;
	uint8_t next_cell_low = 0, next_cell_high = 0;
	uint8_t blocks_left_before = 0;
	uint16_t map_cell_at = 0, map_word = 0, drawn_scroll = 0, next_scroll = 0, strip_jump = 0, new_draw_scroll = 0;

	ram.block_tile_row = block_row;
	ram.map_row_blocks_left = 0xCu;
	do
	{
		ram.window_bank = ram.map_bank;
		set_lines(ram.window_bank);
		map_cell_at = map_cell;
		map_cell = map_cell_at + 2u;
		map_word = mem_read16(map_cell_at);
		next_cell_high = map_cell >> 8;
		next_cell_low = (uint8_t)map_cell;
		block_number = (((map_word >> 8) & 3u) << 8) | (uint8_t)map_word;
		block = find_map_block(block_number);
		tile_row = (block_number & 0xFFu) | ((uint32_t)ram.block_tile_row << 8);
		tile_place = draw_block_row(block, tile_place, tile_row);
		drawn_scroll = ram.map_draw_scroll;
		next_scroll = drawn_scroll + 0x20u;
		wrapped = (uint8_t)(next_scroll >> 8);
		ram.map_next_scroll = ((uint32_t)wrapped << 8) | (uint8_t)next_scroll;
		wrapped ^= (uint8_t)(ram.map_draw_scroll >> 8u);
		if ((wrapped & 2u) != 0u)
			tile_place -= 0x40u;
		map_cell = ((uint32_t)next_cell_high << 8) | next_cell_low;
		if ((wrapped & 1u) != 0u)
		{
			strip_jump = ram.map_strip_step;
			map_cell += strip_jump;
		}
		new_draw_scroll = ram.map_next_scroll;
		ram.map_draw_scroll = new_draw_scroll;
		blocks_left_before = ram.map_row_blocks_left;
		ram.map_row_blocks_left = blocks_left_before - 1u;
	} while (blocks_left_before != 1u);
}

/* Fills a row of the floor map from 11 map blocks' floor patterns, wrapping at its right edge and going
   on into the next strip of the map. */
void fill_floor_map_row(uint16_t map_cell, uint8_t block_row)
{
	uint8_t control = 0, wrapped = 0;
	uint16_t block = 0, block_number = 0, floor_place = 0;
	uint8_t next_cell_low = 0, next_cell_high = 0;
	uint8_t blocks_left_before = 0;
	uint16_t map_cell_at = 0, map_word = 0, drawn_scroll = 0, next_scroll = 0, strip_jump = 0, new_draw_scroll = 0;

	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	ram.block_tile_row = block_row;
	ram.map_row_blocks_left = 0xBu;
	do
	{
		ram.window_bank = ram.map_bank;
		set_lines(ram.window_bank);
		map_cell_at = map_cell;
		map_cell = map_cell_at + 2u;
		map_word = mem_read16(map_cell_at);
		next_cell_high = map_cell >> 8;
		next_cell_low = (uint8_t)map_cell;
		block_number = map_word;
		block = find_map_block(block_number);
		floor_place = ram.floor_map_place;
		floor_place = copy_block_floor_row(block, floor_place);
		drawn_scroll = ram.map_draw_scroll;
		next_scroll = drawn_scroll + 0x20u;
		wrapped = (uint8_t)(next_scroll >> 8);
		ram.map_next_scroll = ((uint32_t)wrapped << 8) | (uint8_t)next_scroll;
		wrapped ^= (uint8_t)(ram.map_draw_scroll >> 8u);
		if ((wrapped & 2u) != 0u)
			floor_place -= 0x40u;
		ram.floor_map_place = floor_place;
		map_cell = ((uint32_t)next_cell_high << 8) | next_cell_low;
		if ((wrapped & 1u) != 0u)
		{
			strip_jump = ram.map_strip_step;
			map_cell += strip_jump;
		}
		new_draw_scroll = ram.map_next_scroll;
		ram.map_draw_scroll = new_draw_scroll;
		blocks_left_before = ram.map_row_blocks_left;
		ram.map_row_blocks_left = blocks_left_before - 1u;
	} while (blocks_left_before != 1u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
}

/* The address of a map block by its number, in the block array of the layer the map is being drawn for
   (its bank switched in). */
uint16_t find_map_block(uint16_t block_number)
{
	ram.map_block = block_number;
	switch ((int8_t)(uint8_t)((uint32_t)ram.map_layer << 1))
	{
	case 0:
		return find_layer_a_block();
	case 2:
		return find_layer_b_block();
	}
	unreachable();
}

/* The address of one of layer A's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_a), its bank switched in. */
uint16_t find_layer_a_block(void)
{
	uint32_t carry = 0;
	uint8_t block_offset_high = 0, block_offset_low = 0, scene_number = 0;
	uint16_t address = 0, block = 0, scene_area = 0, scene_lists = 0;
	uint8_t scene_byte = 0, bank = 0;
	uint16_t block_number = 0, block_offset = 0;

	scene_lists = block_scenes_a_ADDRESS;
	scene_byte = ram.map_scene;
	scene_number = scene_byte;
	if ((int8_t)scene_byte < 0)
	{
		scene_lists = block_scenes_a_high_ADDRESS;
		scene_number &= 0x7Fu;
	}
	scene_area = SCENE_AREA_LIST(scene_lists + (int8_t)((uint32_t)scene_number << 1)) + (int8_t)(((uint32_t)ram.map_area << 1) << 1);
	bank = SCENE_AREA(scene_area)->bank;
	ram.window_bank = bank;
	set_lines(ram.window_bank);
	address = SCENE_AREA(scene_area)->address;
	block_number = ram.map_block;
	block_offset_low = (uint8_t)block_number;
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)(block_number >> 8) << 1) | carry);
	ram.map_block = ((uint32_t)block_offset_high << 8) | block_offset_low;
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)block_offset_high << 1) | carry);
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)block_offset_high << 1) | carry);
	carry = (int8_t)block_offset_low < 0;
	block_offset = (((uint32_t)(uint8_t)(((uint32_t)block_offset_high << 1) | carry) << 8) | (uint8_t)((uint32_t)block_offset_low << 1)) + ram.map_block;
	block = address + block_offset;
	return block;
}

/* The address of one of layer B's map blocks (18 bytes each) in the scene's area's block array
   (block_scenes_b), its bank switched in. */
uint16_t find_layer_b_block(void)
{
	uint32_t carry = 0;
	uint8_t block_offset_high = 0, block_offset_low = 0, scene_number = 0;
	uint16_t address = 0, block = 0, scene_area = 0, scene_lists = 0;
	uint8_t scene_byte = 0, bank = 0;
	uint16_t block_number = 0, block_offset = 0;

	scene_lists = block_scenes_b_ADDRESS;
	scene_byte = ram.map_scene;
	scene_number = scene_byte;
	if ((int8_t)scene_byte < 0)
	{
		scene_lists = block_scenes_b_high_ADDRESS;
		scene_number &= 0x7Fu;
	}
	scene_area = SCENE_AREA_LIST(scene_lists + (int8_t)((uint32_t)scene_number << 1)) + (int8_t)(((uint32_t)ram.map_area << 1) << 1);
	bank = SCENE_AREA(scene_area)->bank;
	ram.window_bank = bank;
	set_lines(ram.window_bank);
	address = SCENE_AREA(scene_area)->address;
	block_number = ram.map_block;
	block_offset_low = (uint8_t)block_number;
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)(block_number >> 8) << 1) | carry);
	ram.map_block = ((uint32_t)block_offset_high << 8) | block_offset_low;
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)block_offset_high << 1) | carry);
	carry = (int8_t)block_offset_low < 0;
	block_offset_low = (uint32_t)block_offset_low << 1;
	block_offset_high = (uint8_t)(((uint32_t)block_offset_high << 1) | carry);
	carry = (int8_t)block_offset_low < 0;
	block_offset = (((uint32_t)(uint8_t)(((uint32_t)block_offset_high << 1) | carry) << 8) | (uint8_t)((uint32_t)block_offset_low << 1)) + ram.map_block;
	block = address + block_offset;
	return block;
}

/* Sets the K052109's tile ROM banks for the map's scene and area (layer_modes). */
void set_area_tile_banks(void)
{
	uint8_t scene_number = 0, tile_banks = 0;
	uint16_t mode_lists = 0;
	uint8_t scene_byte = 0;
	uint16_t area_mode = 0;

	mode_lists = layer_modes_ADDRESS;
	scene_byte = ram.map_scene;
	scene_number = scene_byte;
	if ((int8_t)scene_byte < 0)
	{
		mode_lists = layer_modes_high_ADDRESS;
		scene_number &= 0x7Fu;
	}
	area_mode = LAYER_MODE_LIST(mode_lists + (int8_t)((uint32_t)scene_number << 1)) + (int8_t)((uint32_t)ram.map_area << 1);
	io_write8(tile_chip_banks_0_1, LAYER_MODE(area_mode)->tile_banks_01);
	tile_banks = LAYER_MODE(area_mode)->tile_banks_23;
	io_write8(tile_chip_banks_2_3, tile_banks);
}
