/**
 *    Name:        video/sprites.c
 *    Description: the sprite engine: the objects' animations, their moves, the depth sort and their sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* At each IRQ, unless the sprites are frozen: sets the step's sprite priority, then with the sprite RAM
   in view animates every object, moves them and their sprites and orders their sprites by depth. */
void update_sprites(void)
{
	uint8_t control = 0;

	if (ram.objects_frozen != 0u)
		return;
	set_step_sprite_priority();
	control = ram.board_control | 2u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	animate_objects();
	move_objects();
	sort_objects_by_depth();
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
}

/* Runs the animation of each object that is on and clears the sprites of those that are off. */
void animate_objects(void)
{
	uint8_t slot_flags = 0;
	struct object *object = NULL;
	uint8_t flags = 0;

	object = OBJECT_NUMBER(0);
	do
	{
		flags = object->flags;
		slot_flags = flags;
		if (flags == 0u)
			clear_object_sprites(object);
		else if (slot_flags != 1u)
			object = animate_object(object);
		object = AFTER(object, 1);
	} while (object != OBJECT_NUMBER(32));
}

/* Clears the object's sprites in the sprite RAM, and those of the objects that lent it more. */
void clear_object_sprites(struct object *object)
{
	uint8_t blank_flags = 0, blank_word = 0;
	struct object *lender = NULL;
	struct sprite_entry *sprite = NULL;
	uint8_t slots_left_was = 0;
	struct object *next_lender = NULL;
	uint32_t flags_halfword = 0;

	sprite = SPRITE_ENTRY(object->sprites);
	ram.clear_slots_left = 8u;
	blank_word = 0u;
	blank_flags = 0u;
	while (sprite->flags != 0u)
	{
		flags_halfword = blank_flags << 8;
		sprite->flags = (uint8_t)(flags_halfword >> 8);
		sprite->depth = (uint8_t)flags_halfword;
		sprite = AFTER(sprite, 1);
		slots_left_was = ram.clear_slots_left;
		ram.clear_slots_left = slots_left_was - 1u;
		if (slots_left_was != 1u)
			continue;
		next_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
		lender = next_lender;
		if (ADDRESS(next_lender) == 0u)
			break;
		ram.clear_slots_left = 8u;
		blank_word = 0u;
		blank_flags = 0u;
		AFTER(sprite, -1)->borrowed_object = 0u;
		lender->flags = 0u;
		sprite = SPRITE_ENTRY(lender->sprites);
	}
}

/* Draws the object's animation when its frame changes, a new animation starts, it is zoomed or asked to;
   otherwise counts its frame's time down. */
struct object *animate_object(struct object *object)
{
	uint8_t animation_flags_now = 0;
	struct sprite_entry *sprites = NULL;
	uint8_t animation_flags = 0;

	if ((int8_t)object->animation < 0)
	{
		sprites = SPRITE_ENTRY(object->sprites);
		object = draw_object(object, sprites);
		return object;
	}
	animation_flags = object->animation_flags;
	animation_flags_now = animation_flags;
	if ((int8_t)animation_flags < 0)
	{
		sprites = SPRITE_ENTRY(object->sprites);
		if (object->frame_time == 0u)
			return draw_object(object, sprites);
		object = draw_object(object, sprites);
		object->frame_time--;
		return object;
	}
	if ((animation_flags_now & 0x40u) != 0u)
	{
		object->animation_flags = 0u;
		return object;
	}
	if ((object->flags & 0x10u) != 0u)
	{
		sprites = SPRITE_ENTRY(object->sprites);
		if (object->frame_time == 0u)
			return draw_object(object, sprites);
		object = draw_object(object, sprites);
		object->frame_time--;
		return object;
	}
	if (object->frame_time != 0u)
	{
		object->frame_time--;
		object->animation_flags = 0u;
		return object;
	}
	sprites = SPRITE_ENTRY(object->sprites);
	object = draw_object(object, sprites);
	return object;
}

/* Moves every object that is on by its x, y and z speeds and by the camera's move, and moves its sprites
   with it without drawing them again. */
void move_objects(void)
{
	uint16_t camera_step_x = 0, camera_step_y = 0, object_step_x = 0, object_z_speed = 0, sprite_step = 0;
	struct object *lender = NULL, *object = NULL;
	struct sprite_entry *sprite = NULL;
	uint8_t x_slots_left_was = 0, y_slots_left_was = 0;
	uint16_t screen_step_x = 0, sprite_shift_x = 0, x_shift = 0, new_sprite_x = 0, camera_shift_x = 0, shifted_x = 0, screen_step_y = 0, floor_shift_y = 0, z_speed = 0, height_shift = 0, sprite_shift_y = 0, y_shift = 0, new_sprite_y = 0, camera_shift_y = 0, shifted_y = 0, z_speed_2 = 0;
	struct object *x_lender_found = NULL, *y_lender_found = NULL;
	uint32_t moved_object_x = 0, moved_object_y = 0, moved_object_z = 0;

	if (ram.camera_x_speed < 0)
		camera_step_x = (int8_t)((uint8_t)ram.last_stage_scroll_x - (uint8_t)ram.camera_x);
	else
		camera_step_x = (int8_t)((uint8_t)ram.last_stage_scroll_x - (uint8_t)ram.camera_x);
	ram.camera_move_x = camera_step_x;
	if (ram.camera_y_speed < 0)
		camera_step_y = (int8_t)((uint8_t)ram.camera_y - (uint8_t)ram.last_stage_scroll_y);
	else
		camera_step_y = (int8_t)((uint8_t)ram.camera_y - (uint8_t)ram.last_stage_scroll_y);
	ram.camera_move_y = camera_step_y;
	object = OBJECT_NUMBER(0);
	do
	{
		if (object->flags > 1u)
		{
			screen_step_x = ((uint8_t)ram.camera_move_x << 8) + object->x_speed;
			object_step_x = screen_step_x;
			if (screen_step_x != 0u)
			{
				sprite_shift_x = (int8_t)(((uint16_t)(object_step_x + (((object->x & 0xFFu) << 8) | object->x_fraction)) >> 8) - (uint8_t)object->x);
				ram.sprite_move = sprite_shift_x;
				ram.move_slots_left = 8u;
				sprite = SPRITE_ENTRY(object->sprites);
				while (sprite->flags != 0u)
				{
					x_shift = ram.sprite_move;
					new_sprite_x = x_shift + sprite->x;
					sprite->x = new_sprite_x;
					sprite = AFTER(sprite, 1);
					x_slots_left_was = ram.move_slots_left;
					ram.move_slots_left = x_slots_left_was - 1u;
					if (x_slots_left_was != 1u)
						continue;
					x_lender_found = OBJECT(AFTER(sprite, -1)->borrowed_object);
					lender = x_lender_found;
					if (ADDRESS(x_lender_found) == 0u)
						break;
					sprite = SPRITE_ENTRY(lender->sprites);
					ram.move_slots_left = 8u;
				}
			}
			moved_object_x = (((uint32_t)object->x << 8) | object->x_fraction) + object->x_speed;
			object->x = moved_object_x >> 8;
			object->x_fraction = moved_object_x;
			camera_shift_x = ram.camera_move_x;
			shifted_x = camera_shift_x + (moved_object_x >> 8);
			object->x = shifted_x;
			screen_step_y = ((uint8_t)ram.camera_move_y << 8) + object->y_speed;
			floor_shift_y = (int8_t)(((uint16_t)(screen_step_y + (((object->y & 0xFFu) << 8) | object->y_fraction)) >> 8) - (uint8_t)object->y);
			ram.shadow_move_y = floor_shift_y;
			z_speed = object->z_speed;
			height_shift = (int8_t)(((uint16_t)(z_speed + (((object->z & 0xFFu) << 8) | object->z_fraction)) >> 8) - (uint8_t)object->z);
			sprite_shift_y = height_shift + ram.shadow_move_y;
			y_shift = sprite_shift_y;
			ram.sprite_move = y_shift;
			if (y_shift != 0u || (object->flags & 8u) != 0u)
			{
				ram.move_slots_left = 8u;
				sprite = SPRITE_ENTRY(object->sprites);
				while (sprite->flags != 0u)
				{
					sprite_step = ram.sprite_move;
					if ((int8_t)(sprite->priority_and_colour >> 8) < 0)
						sprite_step = ram.shadow_move_y;
					new_sprite_y = sprite_step + sprite->y;
					sprite->y = new_sprite_y;
					sprite = AFTER(sprite, 1);
					y_slots_left_was = ram.move_slots_left;
					ram.move_slots_left = y_slots_left_was - 1u;
					if (y_slots_left_was != 1u)
						continue;
					y_lender_found = OBJECT(AFTER(sprite, -1)->borrowed_object);
					lender = y_lender_found;
					if (ADDRESS(y_lender_found) == 0u)
						break;
					sprite = SPRITE_ENTRY(lender->sprites);
					ram.move_slots_left = 8u;
				}
			}
			moved_object_y = (((uint32_t)object->y << 8) | object->y_fraction) + object->y_speed;
			object->y = moved_object_y >> 8;
			object->y_fraction = moved_object_y;
			camera_shift_y = ram.camera_move_y;
			shifted_y = camera_shift_y + (moved_object_y >> 8);
			object->y = shifted_y;
			z_speed_2 = object->z_speed;
			object_z_speed = z_speed_2;
			if (z_speed_2 != 0u)
			{
				moved_object_z = (int16_t)object_z_speed + (((uint32_t)object->z << 8) | object->z_fraction);
				object->z = moved_object_z >> 8;
				object->z_fraction = moved_object_z;
			}
		}
		object = AFTER(object, 1);
	} while (object != OBJECT_NUMBER(32));
}

/* Orders the objects by their y, a row of the table at 3000 a line, and numbers their sprites in that
   order for the sprite chip. */
void sort_objects_by_depth(void)
{
	uint8_t sprite_order = 0;
	uint16_t object_row = 0, rows = 0;
	struct depth_row *row_place = NULL;
	struct object *last_in_row = NULL, *lender_at = NULL, *next_in_row = NULL, *next_linked = NULL, *object = NULL, *row_object = NULL;
	struct sprite_entry *sprite = NULL;
	struct object *first_in_row = NULL, *kept_lender = NULL, *linked_object = NULL;
	uint8_t sort_slots_left_was = 0, rows_left_was = 0;
	uint16_t object_y = 0, row_head = 0;
	struct depth_row *row_at = NULL;
	struct object *next_drawn = NULL, *row_first = NULL, *sort_lender = NULL, *next_drawn_read = NULL;

	object = OBJECT_NUMBER(0);
	rows = 0x3000u;
	do
	{
		if (object->flags > 1u)
		{
			object_y = object->y;
			object_row = object_y;
			if ((int16_t)object_y >= 0)
			{
				if ((int16_t)object_row <= 0x17F)
					object_row = object->y;
				else
					object_row = 0x17Fu;
			}
			else
				object_row = 0u;
			object_row &= ~1u;
			row_head = io_read16(rows + object_row);
			last_in_row = OBJECT(row_head);
			if (row_head == 0u)
				io_write16(rows + object_row, ADDRESS(object));
			else
			{
				first_in_row = last_in_row;
				next_linked = first_in_row;
				do
				{
					linked_object = next_linked;
					last_in_row = linked_object;
					next_drawn = OBJECT(last_in_row->draw_next);
					next_linked = next_drawn;
				} while (ADDRESS(next_drawn) != 0u);
				last_in_row->draw_next = ADDRESS(object);
			}
		}
		object = AFTER(object, 1);
	} while (object != OBJECT_NUMBER(32));
	row_place = DEPTH_ROW(0x3000u);
	ram.next_sprite_number = 1u;
	ram.depth_rows_left = 0xC0u;
	do
	{
		row_at = row_place;
		row_place = AFTER(row_at, 1);
		row_first = OBJECT(row_at->first);
		row_object = row_first;
		if (ADDRESS(row_first) != 0u)
		{
			AFTER(row_place, -1)->first = 0u;
			for (;;)
			{
				sprite = SPRITE_ENTRY(row_object->sprites);
				ram.sort_slots_left = 8u;
				while (sprite->flags != 0u)
				{
					sprite_order = ram.next_sprite_number;
					if ((int8_t)row_object->flags >= 0)
						sprite_order = 0u;
					sprite->depth = sprite_order;
					ram.next_sprite_number++;
					sprite = AFTER(sprite, 1);
					sort_slots_left_was = ram.sort_slots_left;
					ram.sort_slots_left = sort_slots_left_was - 1u;
					if (sort_slots_left_was != 1u)
						continue;
					sort_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
					lender_at = sort_lender;
					if (ADDRESS(sort_lender) == 0u)
						break;
					kept_lender = lender_at;
					sprite = SPRITE_ENTRY(kept_lender->sprites);
					ram.sort_slots_left = 8u;
				}
				next_drawn_read = OBJECT(row_object->draw_next);
				next_in_row = next_drawn_read;
				if (ADDRESS(next_drawn_read) == 0u)
					break;
				row_object->draw_next = 0u;
				row_object = next_in_row;
			}
		}
		rows_left_was = ram.depth_rows_left;
		ram.depth_rows_left = rows_left_was - 1u;
	} while (rows_left_was != 1u);
}

/* Sets the sprites' default priority for the story's step. */
void set_step_sprite_priority(void)
{
	ram.step_sprite_priority = step_sprite_priorities[(int8_t)ram.game_step];
}

/* Steps the object's animation and writes its frame's sprites (and its shadow's) in the sprite RAM at Y,
   borrowing another object's sprites when it needs more than 8. */
struct object *draw_object(struct object *object, struct sprite_entry *sprites)
{
	uint32_t carry = 0;
	uint8_t animation = 0, frame_flags = 0, index = 0, index_high = 0, kind_number = 0, time = 0;
	uint16_t animations = 0, frame_record = 0, list = 0;
	struct object *lender = NULL;
	struct object *saved_object = NULL;
	uint8_t kind = 0, animation_2 = 0, frame_head = 0;
	uint16_t high_set_record = 0, set_record = 0, frame_at = 0, new_frame_time_at = 0, frame_time_at = 0;
	struct object *lender_found = NULL;

	ram.draw_shadow_sprite = 0u;
	ram.sprite_slot = 0u;
	if ((object->flags & 8u) != 0u)
		ram.draw_shadow_sprite++;
	ram.drawn_animation_flags = object->animation_flags;
	object->animation_flags = 0u;
	index_high = 0u;
	kind = object->kind;
	kind_number = kind;
	if ((int8_t)kind < 0)
	{
		kind_number &= 0x7Fu;
		carry = (int8_t)kind_number < 0;
		high_set_record = animation_sets_high_ADDRESS + ((((index_high << 1) | carry) << 8) | (uint8_t)(kind_number << 1));
		ram.window_bank = ANIMATION_SET(high_set_record)->bank;
		set_lines(ram.window_bank);
		index = ANIMATION_SET(high_set_record)->index;
	}
	else
	{
		carry = (int8_t)kind_number < 0;
		set_record = animation_sets_ADDRESS + ((((index_high << 1) | carry) << 8) | (uint8_t)(kind_number << 1));
		ram.window_bank = ANIMATION_SET(set_record)->bank;
		set_lines(ram.window_bank);
		index = ANIMATION_SET(set_record)->index;
	}
	if (object->frame_time == 0u)
		object->frame++;
	animations = ANIMATION_SET_INDEX(BANK_WINDOW + index);
	ram.frame_attributes = 0xC0u;
	if ((object->attributes & 0x40u) != 0u)
		ram.frame_attributes |= 0x10u;
	index_high = 0u;
	animation_2 = object->animation;
	animation = animation_2;
	if ((int8_t)animation_2 < 0)
	{
		object->frame_time = 0u;
		object->frame = 0u;
		animation &= 0x7Fu;
		object->animation = animation;
	}
	carry = (int8_t)animation < 0;
	frame_at = ANIMATION_TABLE(animations + ((((index_high << 1) | carry) << 8) | (uint8_t)(animation << 1))) + (int8_t)(object->frame << 2);
	frame_record = frame_at + 1u;
	frame_head = ANIMATION_FRAME(frame_at)->sprites;
	frame_flags = frame_head;
	if ((int8_t)frame_head < 0)
	{
		object->animation_flags |= 1u;
		if ((frame_flags & 1u) != 0u)
		{
			object->frame = ANIMATION_END(frame_record - 0x1u)->argument;
			frame_record = ANIMATION_END(frame_record - 0x1u)->address;
		}
		else
		{
			object->frame = 0u;
			object->animation = ANIMATION_END(frame_record - 0x1u)->argument;
			frame_record = ANIMATION_END(frame_record - 0x1u)->address;
		}
		frame_flags = ANIMATION_FRAME(frame_record)->sprites;
		ram.frame_marked = frame_flags & 0x10u;
		ram.frame_sprites_left = frame_flags & 0xFu;
		new_frame_time_at = frame_record + 1u;
		frame_record = new_frame_time_at + 1u;
		object->frame_time = ANIMATION_FRAME(new_frame_time_at - 0x1u)->time;
	}
	else
	{
		ram.frame_marked = frame_flags & 0x10u;
		ram.frame_sprites_left = frame_flags & 0xFu;
		frame_time_at = frame_record;
		frame_record = frame_time_at + 1u;
		time = ANIMATION_FRAME(frame_time_at - 0x1u)->time;
		if (object->frame_time == 0u)
			object->frame_time = time;
	}
	if (ram.frame_marked != 0u)
		object->animation_flags |= 2u;
	list = ANIMATION_FRAME(frame_record - 0x2u)->list;
	set_object_priority(object);
	ram.sprite_slot = 0u;
	if ((uint8_t)(ram.frame_sprites_left + ram.draw_shadow_sprite) < 8u)
		return write_object_sprites(object, sprites, list);
	saved_object = object;
	lender_found = OBJECT(AFTER(sprites, 7)->borrowed_object);
	lender = lender_found;
	if (ADDRESS(lender_found) != 0u)
	{
		AFTER(sprites, 7)->borrowed_object = ADDRESS(lender);
		object = saved_object;
		return write_object_sprites(object, sprites, list);
	}
	borrow_object_for_sprites(&lender, &carry);
	if (carry)
	{
		AFTER(sprites, 7)->borrowed_object = ADDRESS(lender);
		object = saved_object;
		return write_object_sprites(object, sprites, list);
	}
	object = saved_object;
	clear_object_sprites(object);
	return object;
}

/* Writes the sprites of the frame's list at U for the object into its slots from Y: code, colour,
   attributes and place, zoomed when its flags say, then its shadow, and clears the slots left over. */
struct object *write_object_sprites(struct object *object, struct sprite_entry *sprite, uint16_t list)
{
	uint32_t negative_offset = 0, carry = 0;
	uint8_t colour_bits = 0, offset_size_x = 0, offset_size_y = 0, plain_offset = 0, priority = 0, zoom_level = 0, zoom_x = 0, zoom_y = 0;
	uint16_t new_x = 0, new_y = 0, sprite_code = 0, step_table = 0;
	struct object *lender = NULL, *lender_object = NULL;
	uint8_t saved_bank = 0, kept_zoom = 0;
	uint16_t scaled_offset_2 = 0, listed_offset = 0, scaled_offset = 0, saved_list = 0, listed_offset_2 = 0;
	struct object *saved_lender = NULL;
	struct sprite_entry *kept_sprite = NULL, *saved_sprite = NULL;
	uint8_t object_attributes = 0, listed_offset_x = 0, listed_offset_y = 0, sprites_left_was = 0;
	uint16_t code_at = 0, listed_code = 0, colour_at = 0, size_at = 0, offset_x_at = 0, x_before_minus = 0, x_before_plus = 0, offset_y_at = 0, y_before_minus = 0, y_before_plus = 0, zoomed_sprite_y = 0, plain_offset_x_at = 0, offset_x = 0, sprite_x = 0, plain_offset_y_at = 0, offset_y = 0, ground_y = 0, sprite_y = 0;
	struct object *spare_block_object = NULL;
	uint32_t zoomed_product_x = 0, zoomed_product_y = 0;

	do
	{
		ram.sprite_flipped = 0u;
		code_at = list;
		list = code_at + 2u;
		listed_code = LISTED_SPRITE(code_at)->code;
		sprite_code = listed_code;
		if ((int16_t)listed_code >= 0)
			sprite->code = sprite_code;
		else
		{
			sprite->code = sprite_code & 0x7FFFu;
			ram.sprite_flipped = 0x10u;
		}
		priority = ram.object_sprite_priority;
		object_attributes = object->attributes;
		colour_bits = object_attributes;
		if ((int8_t)object_attributes < 0)
		{
			list++;
			colour_bits &= 0xFu;
		}
		else
		{
			colour_at = list;
			list = colour_at + 1u;
			colour_bits = LISTED_SPRITE(colour_at - 0x2u)->colour;
		}
		sprite->priority_and_colour = (priority << 8) | colour_bits;
		size_at = list;
		list = size_at + 1u;
		sprite->flags = (ram.frame_attributes ^ ram.sprite_flipped) | LISTED_SPRITE(size_at - 0x3u)->attributes;
		if ((object->flags & 0x10u) != 0u)
		{
			saved_bank = ram.window_bank;
			sprite->flags &= 0xBFu;
			zoom_x = object->zoom_x;
			if (zoom_x < 0x10u)
				zoom_x = 0x10u;
			sprite->zoom_x = zoom_x;
			zoom_x -= 0x10u;
			ram.zoom_offset_negative = 0u;
			offset_x_at = list;
			list = offset_x_at + 1u;
			listed_offset_x = LISTED_SPRITE(offset_x_at - 0x4u)->x;
			negative_offset = listed_offset_x >> 7;
			offset_size_x = listed_offset_x;
			if (listed_offset_x == 0u)
				new_x = object->x;
			else
			{
				if (negative_offset)
				{
					offset_size_x = -offset_size_x;
					ram.zoom_offset_negative--;
				}
				ram.zoom_offset = offset_size_x;
				ram.zoomed_object = ADDRESS(object);
				saved_sprite = sprite;
				kept_zoom = zoom_x;
				ram.window_bank = 0x1Du;
				set_lines(ram.window_bank);
				zoom_level = kept_zoom;
				step_table = zoom_steps_address[0];
				carry = (int8_t)zoom_level < 0;
				listed_offset = ram.zoom_offset;
				zoomed_product_x = (uint32_t)ZOOM_STEP_VALUE(step_table + ((carry << 8) | (uint8_t)(zoom_level << 1))) * listed_offset;
				scaled_offset = ((zoomed_product_x >> 16) << 8) | ((uint16_t)zoomed_product_x >> 8);
				ram.zoomed_offset = scaled_offset;
				sprite = saved_sprite;
				object = OBJECT(ram.zoomed_object);
				if (((ram.frame_attributes ^ ram.zoom_offset_negative) & 0x10u) != 0u)
				{
					x_before_minus = object->x;
					new_x = x_before_minus - ram.zoomed_offset;
				}
				else
				{
					x_before_plus = object->x;
					new_x = x_before_plus + ram.zoomed_offset;
				}
			}
			sprite->x = new_x;
			saved_list = list;
			ram.window_bank = saved_bank;
			set_lines(ram.window_bank);
			list = saved_list;
			zoom_y = object->zoom_y;
			if (zoom_y < 0x10u)
				zoom_y = 0x10u;
			sprite->zoom_y = zoom_y;
			zoom_y -= 0x10u;
			ram.zoom_offset_negative = 0u;
			offset_y_at = list;
			list = offset_y_at + 1u;
			listed_offset_y = LISTED_SPRITE(offset_y_at - 0x5u)->y;
			negative_offset = listed_offset_y >> 7;
			offset_size_y = listed_offset_y;
			if (listed_offset_y == 0u)
				new_y = object->y;
			else
			{
				if (negative_offset)
				{
					offset_size_y = -offset_size_y;
					ram.zoom_offset_negative--;
				}
				ram.zoom_offset = offset_size_y;
				ram.zoomed_object = ADDRESS(object);
				kept_sprite = sprite;
				kept_zoom = zoom_y;
				ram.window_bank = 0x1Du;
				set_lines(ram.window_bank);
				zoom_level = kept_zoom;
				step_table = zoom_steps_address[0];
				carry = (int8_t)zoom_level < 0;
				listed_offset_2 = ram.zoom_offset;
				zoomed_product_y = (uint32_t)ZOOM_STEP_VALUE(step_table + ((carry << 8) | (uint8_t)(zoom_level << 1))) * listed_offset_2;
				scaled_offset_2 = ((zoomed_product_y >> 16) << 8) | ((uint16_t)zoomed_product_y >> 8);
				ram.zoomed_offset = scaled_offset_2;
				sprite = kept_sprite;
				object = OBJECT(ram.zoomed_object);
				if (ram.zoom_offset_negative != 0u)
				{
					y_before_minus = object->y;
					new_y = y_before_minus - ram.zoomed_offset;
				}
				else
				{
					y_before_plus = object->y;
					new_y = y_before_plus + ram.zoomed_offset;
				}
			}
			zoomed_sprite_y = new_y + object->z;
			sprite->y = zoomed_sprite_y;
			ram.window_bank = saved_bank;
			set_lines(ram.window_bank);
		}
		else
		{
			plain_offset_x_at = list;
			list = plain_offset_x_at + 1u;
			plain_offset = LISTED_SPRITE(plain_offset_x_at - 0x4u)->x;
			if ((ram.frame_attributes & 0x10u) != 0u)
				plain_offset = -plain_offset;
			offset_x = (int8_t)plain_offset;
			sprite_x = offset_x + object->x;
			sprite->x = sprite_x;
			plain_offset_y_at = list;
			list = plain_offset_y_at + 1u;
			offset_y = LISTED_SPRITE(plain_offset_y_at - 0x5u)->y;
			ground_y = offset_y + object->y;
			sprite_y = ground_y + object->z;
			sprite->y = sprite_y;
			sprite->zoom_y = 0x40u;
		}
		sprite = AFTER(sprite, 1);
		ram.sprite_slot++;
		if (ram.sprite_slot == 8u)
		{
			saved_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
			sprite = SPRITE_ENTRY(saved_lender->sprites);
			ram.sprite_slot = 0u;
		}
		sprites_left_was = ram.frame_sprites_left - 1u;
		ram.frame_sprites_left = sprites_left_was;
	} while ((int8_t)sprites_left_was >= 0);
	object->flags &= 0xEFu;
	if (ram.draw_shadow_sprite != 0u)
	{
		sprite = write_shadow_sprite(object, sprite);
		ram.sprite_slot++;
	}
	for (;;)
	{
		if (ram.sprite_slot == 8u)
		{
			spare_block_object = OBJECT(AFTER(sprite, -1)->borrowed_object);
			lender = spare_block_object;
			if (ADDRESS(spare_block_object) == 0u)
				break;
			AFTER(sprite, -1)->borrowed_object = 0u;
			lender_object = lender;
			lender_object->flags = 0u;
			sprite = SPRITE_ENTRY(lender_object->sprites);
			ram.sprite_slot = 0u;
		}
		if (sprite->flags == 0u)
			break;
		sprite->flags = 0u;
		sprite->depth = 0u;
		sprite = AFTER(sprite, 1);
		ram.sprite_slot++;
	}
	return object;
}

/* Takes the last free object of the lists (from 55E0 down) to lend its sprites (flags 1); carry and X
   when there was one. */
void borrow_object_for_sprites(struct object **p_object, uint32_t *p_object_borrowed)
{
	uint32_t object_borrowed = *p_object_borrowed;
	struct object *object = NULL;

	object = OBJECT_NUMBER(31);
	for (;;)
	{
		if (object->flags == 0u)
		{
			object->flags = 1u;
			object_borrowed = 1u;
			break;
		}
		object = AFTER(object, -1);
		if (object == OBJECT_NUMBER(8))
		{
			object_borrowed = 0u;
			break;
		}
	}
	*p_object = object;
	*p_object_borrowed = object_borrowed;
}

/* Sets the priority the object's sprites get against the layers: its attributes' bits 4-5, or the step's
   default. */
void set_object_priority(struct object *object)
{
	uint8_t priority = 0;
	uint8_t attribute_priority_bits = 0;

	attribute_priority_bits = object->attributes & 0x30u;
	priority = attribute_priority_bits;
	if (attribute_priority_bits == 0u)
	{
		ram.object_sprite_priority = ram.step_sprite_priority;
		return;
	}
	priority >>= 2;
	ram.object_sprite_priority = priority;
	ram.object_sprite_priority |= priority >> 2;
}

/* Writes the object's shadow as a sprite at Y: the shadow_sprites entry its field shadow_player names,
   on the floor under it. */
struct sprite_entry *write_shadow_sprite(struct object *object, struct sprite_entry *sprite)
{
	uint16_t shadow_sprite = 0;
	uint16_t floor_z = 0, shadow_y = 0, shadow_x = 0, shadow_record = 0, code = 0;

	floor_z = object->floor_z;
	shadow_y = floor_z + object->y;
	sprite->y = shadow_y;
	shadow_x = object->x;
	sprite->x = shadow_x;
	shadow_record = shadow_sprites_ADDRESS + (uint8_t)((object->shadow_player & 0xFu) << 2);
	shadow_sprite = shadow_record + 1u;
	sprite->flags = SHADOW_SPRITE(shadow_record)->attributes;
	set_object_priority(object);
	sprite->priority_and_colour = (ram.object_sprite_priority | 0x80u) << 8;
	code = SHADOW_SPRITE(shadow_sprite - 0x1u)->code;
	sprite->code = code;
	sprite->zoom_y = 0x40u;
	sprite = AFTER(sprite, 1);
	return sprite;
}
