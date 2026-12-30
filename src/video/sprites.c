/**
 *    Name:        video/sprites.c
 *    Description: the sprite engine: the objects' animations, their moves, the depth sort and their sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* At each frame, unless the sprites are frozen: sets the step's sprite priority, then animates every
   object, moves them and their sprites and orders their sprites by depth. */
void update_sprites(void)
{
	if (ram.objects_frozen != 0u)
		return;
	set_step_sprite_priority();
	animate_objects();
	move_objects();
	sort_objects_by_depth();
}

/* Runs the animation of each object that is on and clears the sprites of those that are off. */
void animate_objects(void)
{
	struct object *object = NULL;
	uint8_t flags = 0;

	for (object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
	{
		flags = object->flags;
		if (flags == OBJECT_FREE)
			clear_object_sprites(object);
		else if (flags != OBJECT_LENDS_SPRITES)
			object = animate_object(object);
	}
}

/* Clears the object's sprites, and those of the objects that lent it more. */
void clear_object_sprites(struct object *object)
{
	struct sprite_entry *sprite = NULL;
	struct object *next_lender = NULL;

	sprite = SPRITE_ENTRY(object->sprites);
	ram.clear_slots_left = 8u;
	while (sprite->flags != 0u)
	{
		sprite->flags = 0u;
		sprite->depth = 0u;
		sprite = AFTER(sprite, 1);
		if (--ram.clear_slots_left != 0u)
			continue;
		next_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
		if (ADDRESS(next_lender) == 0u)
			break;
		ram.clear_slots_left = 8u;
		AFTER(sprite, -1)->borrowed_object = 0u;
		next_lender->flags = OBJECT_FREE;
		sprite = SPRITE_ENTRY(next_lender->sprites);
	}
}

/* Draws the object's animation when its frame changes, a new animation starts, it is zoomed or asked to;
   otherwise counts its frame's time down. */
struct object *animate_object(struct object *object)
{
	struct sprite_entry *sprites = NULL;
	uint8_t animation_flags = 0;

	if ((object->animation & 0x80u) != 0u)
	{
		sprites = SPRITE_ENTRY(object->sprites);
		object = draw_object(object, sprites);
		return object;
	}
	animation_flags = object->animation_flags;
	if ((animation_flags & 0x80u) != 0u)
	{
		sprites = SPRITE_ENTRY(object->sprites);
		if (object->frame_time == 0u)
			return draw_object(object, sprites);
		object = draw_object(object, sprites);
		object->frame_time--;
		return object;
	}
	if ((animation_flags & ANIMATION_HELD) != 0u)
	{
		object->animation_flags = 0u;
		return object;
	}
	if ((object->flags & OBJECT_ZOOMED) != 0u)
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
	int16_t camera_step_x = 0, camera_step_y = 0, object_z_speed = 0, sprite_step = 0, sprite_shift_x = 0, floor_shift_y = 0, z_speed = 0, sprite_shift_y = 0;
	struct object *object = NULL;
	struct sprite_entry *sprite = NULL;
	uint16_t screen_step_x = 0, screen_step_y = 0, height_shift = 0;
	struct object *x_lender_found = NULL, *y_lender_found = NULL;
	uint32_t moved_object_x = 0, moved_object_y = 0, moved_object_z = 0;

	if (ram.camera_x_speed < 0)
		camera_step_x = (int8_t)(ram.last_stage_scroll_x - ram.camera_x);
	else
		camera_step_x = (int8_t)(ram.last_stage_scroll_x - ram.camera_x);
	ram.camera_move_x = camera_step_x;
	if (ram.camera_y_speed < 0)
		camera_step_y = (int8_t)(ram.camera_y - ram.last_stage_scroll_y);
	else
		camera_step_y = (int8_t)(ram.camera_y - ram.last_stage_scroll_y);
	ram.camera_move_y = camera_step_y;
	for (object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			screen_step_x = ((uint8_t)ram.camera_move_x << 8) + object->x_speed;
			if (screen_step_x != 0u)
			{
				sprite_shift_x = (int8_t)(((screen_step_x + (((object->x & 0xFFu) << 8) | object->x_fraction)) >> 8) - object->x);
				ram.sprite_move = sprite_shift_x;
				ram.move_slots_left = 8u;
				sprite = SPRITE_ENTRY(object->sprites);
				while (sprite->flags != 0u)
				{
					sprite->x += ram.sprite_move;
					sprite = AFTER(sprite, 1);
					if (--ram.move_slots_left != 0u)
						continue;
					x_lender_found = OBJECT(AFTER(sprite, -1)->borrowed_object);
					if (ADDRESS(x_lender_found) == 0u)
						break;
					sprite = SPRITE_ENTRY(x_lender_found->sprites);
					ram.move_slots_left = 8u;
				}
			}
			moved_object_x = ((object->x << 8) | object->x_fraction) + object->x_speed;
			object->x = moved_object_x >> 8;
			object->x_fraction = moved_object_x;
			object->x = ram.camera_move_x + (moved_object_x >> 8);
			screen_step_y = ((uint8_t)ram.camera_move_y << 8) + object->y_speed;
			floor_shift_y = (int8_t)(((screen_step_y + (((object->y & 0xFFu) << 8) | object->y_fraction)) >> 8) - object->y);
			ram.shadow_move_y = floor_shift_y;
			z_speed = object->z_speed;
			height_shift = (int8_t)(((z_speed + (((object->z & 0xFFu) << 8) | object->z_fraction)) >> 8) - object->z);
			sprite_shift_y = height_shift + ram.shadow_move_y;
			ram.sprite_move = sprite_shift_y;
			if (sprite_shift_y != 0u || (object->flags & OBJECT_IN_AIR) != 0u)
			{
				ram.move_slots_left = 8u;
				sprite = SPRITE_ENTRY(object->sprites);
				while (sprite->flags != 0u)
				{
					sprite_step = ram.sprite_move;
					if ((sprite->priority_and_colour & 0x8000u) != 0u)
						sprite_step = ram.shadow_move_y;
					sprite->y += sprite_step;
					sprite = AFTER(sprite, 1);
					if (--ram.move_slots_left != 0u)
						continue;
					y_lender_found = OBJECT(AFTER(sprite, -1)->borrowed_object);
					if (ADDRESS(y_lender_found) == 0u)
						break;
					sprite = SPRITE_ENTRY(y_lender_found->sprites);
					ram.move_slots_left = 8u;
				}
			}
			moved_object_y = (((uint16_t)object->y << 8) | object->y_fraction) + object->y_speed;
			object->y = moved_object_y >> 8;
			object->y_fraction = moved_object_y;
			object->y = ram.camera_move_y + (moved_object_y >> 8);
			object_z_speed = object->z_speed;
			if (object_z_speed != 0u)
			{
				moved_object_z = object_z_speed + (((uint16_t)object->z << 8) | object->z_fraction);
				object->z = moved_object_z >> 8;
				object->z_fraction = moved_object_z;
			}
		}
}

/* Orders the shown objects by their y, a row of the depth table for every 2 lines, and numbers their
   sprites in that order for the screen. */
void sort_objects_by_depth(void)
{
	uint8_t sprite_order = 0;
	uint16_t object_row = 0;
	struct depth_row *row_place = NULL;
	struct object *last_in_row = NULL, *object = NULL, *row_object = NULL;
	struct sprite_entry *sprite = NULL;
	int16_t object_y = 0;
	struct object *sort_lender = NULL, *next_drawn_read = NULL;

	for (object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			object_y = object->y;
			if (object_y >= 0)
			{
				if (object_y <= 0x17F)
					object_row = object->y;
				else
					object_row = 0x17Fu;
			}
			else
				object_row = 0u;
			object_row &= ~1u;
			row_place = AFTER(DEPTH_ROW(MEMORY_DEPTH_ROWS), object_row / 2u);
			if (row_place->first == 0u)
				row_place->first = ADDRESS(object);
			else
			{
				last_in_row = OBJECT(row_place->first);
				while (last_in_row->draw_next != 0u)
					last_in_row = OBJECT(last_in_row->draw_next);
				last_in_row->draw_next = ADDRESS(object);
			}
		}
	row_place = DEPTH_ROW(MEMORY_DEPTH_ROWS);
	ram.next_sprite_number = 1u;
	for (ram.depth_rows_left = 0xC0u; ram.depth_rows_left != 0u; ram.depth_rows_left--)
	{
		row_object = OBJECT(row_place->first);
		row_place = AFTER(row_place, 1);
		if (ADDRESS(row_object) != 0u)
		{
			AFTER(row_place, -1)->first = 0u;
			for (;;)
			{
				sprite = SPRITE_ENTRY(row_object->sprites);
				ram.sort_slots_left = 8u;
				while (sprite->flags != 0u)
				{
					sprite_order = ram.next_sprite_number;
					if ((row_object->flags & 0x80u) == 0u)
						sprite_order = 0u;
					sprite->depth = sprite_order;
					ram.next_sprite_number++;
					sprite = AFTER(sprite, 1);
					if (--ram.sort_slots_left != 0u)
						continue;
					sort_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
					if (ADDRESS(sort_lender) == 0u)
						break;
					sprite = SPRITE_ENTRY(sort_lender->sprites);
					ram.sort_slots_left = 8u;
				}
				next_drawn_read = OBJECT(row_object->draw_next);
				if (ADDRESS(next_drawn_read) == 0u)
					break;
				row_object->draw_next = 0u;
				row_object = next_drawn_read;
			}
		}
	}
}

/* Sets the sprites' default priority for the story's step. */
void set_step_sprite_priority(void)
{
	ram.step_sprite_priority = step_sprite_priorities[ram.game_step];
}

/* Steps the object's animation and writes its frame's sprites and shadow into its slots, borrowing
   another object's sprites when the 8 are not enough. */
struct object *draw_object(struct object *object, struct sprite_entry *sprites)
{
	const struct animation_end *end = NULL;
	uint32_t object_borrowed = 0;
	uint8_t animation = 0, frame_flags = 0, index = 0, animation_data = 0, kind = 0, frame_head = 0;
	const uint16_t *animations = NULL;
	const struct animation_frame *frame_record = NULL;
	const struct listed_sprite *list = NULL;
	struct object *lender = NULL;
	uint16_t frame_at = 0;

	ram.draw_shadow_sprite = 0u;
	ram.sprite_slot = 0u;
	if ((object->flags & OBJECT_IN_AIR) != 0u)
		ram.draw_shadow_sprite++;
	ram.drawn_animation_flags = object->animation_flags;
	object->animation_flags = 0u;
	kind = object->kind;
	if ((kind & 0x80u) != 0u)
	{
		animation_data = animation_sets_high[kind & 0x7Fu].bank;
		ram.window_bank = animation_data;
		index = animation_sets_high[kind & 0x7Fu].index;
	}
	else
	{
		animation_data = animation_sets[kind].bank;
		ram.window_bank = animation_data;
		index = animation_sets[kind].index;
	}
	if (object->frame_time == 0u)
		object->frame++;
	animations = LIST_OF(animation_data, uint16_t, *DATA_OF(animation_data, uint16_t, BANK_WINDOW + index));
	ram.frame_attributes = 0xC0u;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
		ram.frame_attributes |= 0x10u;
	animation = object->animation;
	if ((animation & 0x80u) != 0u)
	{
		object->frame_time = 0u;
		object->frame = 0u;
		animation &= ~ANIMATION_RESTART;
		object->animation = animation;
	}
	frame_at = animations[animation] + (int8_t)(object->frame << 2);
	frame_record = DATA_OF(animation_data, struct animation_frame, frame_at);
	frame_head = frame_record->sprites;
	if ((frame_head & 0x80u) != 0u)
	{
		object->animation_flags |= ANIMATION_ENDED;
		end = DATA_OF(animation_data, struct animation_end, frame_at);
		if ((frame_head & 1u) != 0u)
			object->frame = end->argument;
		else
		{
			object->frame = 0u;
			object->animation = end->argument;
		}
		frame_record = DATA_OF(animation_data, struct animation_frame, end->address);
		frame_flags = frame_record->sprites;
		ram.frame_marked = frame_flags & 0x10u;
		ram.frame_sprites_left = frame_flags & 0xFu;
		object->frame_time = frame_record->time;
	}
	else
	{
		ram.frame_marked = frame_head & 0x10u;
		ram.frame_sprites_left = frame_head & 0xFu;
		if (object->frame_time == 0u)
			object->frame_time = frame_record->time;
	}
	if (ram.frame_marked != 0u)
		object->animation_flags |= ANIMATION_MARK;
	list = LIST_OF(animation_data, struct listed_sprite, frame_record->list);
	set_object_priority(object);
	ram.sprite_slot = 0u;
	if ((uint8_t)(ram.frame_sprites_left + ram.draw_shadow_sprite) < 8u)
		return write_object_sprites(object, sprites, list);
	lender = OBJECT(AFTER(sprites, 7)->borrowed_object);
	if (ADDRESS(lender) != 0u)
	{
		AFTER(sprites, 7)->borrowed_object = ADDRESS(lender);
		return write_object_sprites(object, sprites, list);
	}
	borrow_object_for_sprites(&lender, &object_borrowed);
	if (object_borrowed)
	{
		AFTER(sprites, 7)->borrowed_object = ADDRESS(lender);
		return write_object_sprites(object, sprites, list);
	}
	clear_object_sprites(object);
	return object;
}

/* Writes the frame's listed sprites into the object's slots (code, colour, attributes and place, zoomed
   if flagged), then its shadow, and clears the slots left over. */
struct object *write_object_sprites(struct object *object, struct sprite_entry *sprite, const struct listed_sprite *list)
{
	uint32_t negative_offset = 0, zoomed_product_x = 0, zoomed_product_y = 0;
	uint8_t colour_bits = 0, offset_size_x = 0, offset_size_y = 0, zoom_x = 0, zoom_y = 0, saved_bank = 0;
	int8_t plain_offset = 0;
	int16_t new_y = 0, listed_code = 0;
	const uint16_t *step_table = NULL;
	struct object *saved_lender = NULL;
	struct object *spare_block_object = NULL;

	do
	{
		ram.sprite_flipped = 0u;
		listed_code = list->code;
		if (listed_code >= 0)
			sprite->code = listed_code;
		else
		{
			sprite->code = listed_code & 0x7FFFu;
			ram.sprite_flipped = 0x10u;
		}
		colour_bits = object->attributes;
		if ((colour_bits & 0x80u) != 0u)
			colour_bits &= 0xFu;
		else
			colour_bits = list->colour;
		sprite->priority_and_colour = (ram.object_sprite_priority << 8) | colour_bits;
		sprite->flags = (ram.frame_attributes ^ ram.sprite_flipped) | list->attributes;
		if ((object->flags & OBJECT_ZOOMED) != 0u)
		{
			saved_bank = ram.window_bank;
			sprite->flags &= 0xBFu;
			zoom_x = object->zoom_x;
			if (zoom_x < 0x10u)
				zoom_x = 0x10u;
			sprite->zoom_x = zoom_x;
			zoom_x -= 0x10u;
			ram.zoom_offset_negative = 0u;
			offset_size_x = list->x;
			negative_offset = offset_size_x >> 7;
			if (offset_size_x == 0u)
				sprite->x = object->x;
			else
			{
				if (negative_offset)
				{
					offset_size_x = -offset_size_x;
					ram.zoom_offset_negative--;
				}
				ram.zoom_offset = offset_size_x;
				ram.zoomed_object = ADDRESS(object);
				ram.window_bank = STAGE_8_BOSSES_DATA;
				step_table = zoom_steps;
				zoomed_product_x = step_table[zoom_x] * ram.zoom_offset;
				ram.zoomed_offset = ((zoomed_product_x >> 16) << 8) | ((uint16_t)zoomed_product_x >> 8);
				object = OBJECT(ram.zoomed_object);
				if (((ram.frame_attributes ^ ram.zoom_offset_negative) & 0x10u) != 0u)
					sprite->x = object->x - ram.zoomed_offset;
				else
					sprite->x = object->x + ram.zoomed_offset;
			}
			ram.window_bank = saved_bank;
			zoom_y = object->zoom_y;
			if (zoom_y < 0x10u)
				zoom_y = 0x10u;
			sprite->zoom_y = zoom_y;
			zoom_y -= 0x10u;
			ram.zoom_offset_negative = 0u;
			offset_size_y = list->y;
			negative_offset = offset_size_y >> 7;
			if (offset_size_y == 0u)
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
				ram.window_bank = STAGE_8_BOSSES_DATA;
				step_table = zoom_steps;
				zoomed_product_y = step_table[zoom_y] * ram.zoom_offset;
				ram.zoomed_offset = ((zoomed_product_y >> 16) << 8) | ((uint16_t)zoomed_product_y >> 8);
				object = OBJECT(ram.zoomed_object);
				if (ram.zoom_offset_negative != 0u)
					new_y = object->y - ram.zoomed_offset;
				else
					new_y = object->y + ram.zoomed_offset;
			}
			sprite->y = new_y + object->z;
			ram.window_bank = saved_bank;
		}
		else
		{
			plain_offset = list->x;
			if ((ram.frame_attributes & 0x10u) != 0u)
				plain_offset = -plain_offset;
			sprite->x = plain_offset + object->x;
			sprite->y = list->y + object->y + object->z;
			sprite->zoom_y = 0x40u;
		}
		sprite = AFTER(sprite, 1);
		if (++ram.sprite_slot == 8u)
		{
			saved_lender = OBJECT(AFTER(sprite, -1)->borrowed_object);
			sprite = SPRITE_ENTRY(saved_lender->sprites);
			ram.sprite_slot = 0u;
		}
		list++;
	} while (--ram.frame_sprites_left >= 0);
	object->flags &= ~OBJECT_ZOOMED;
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
			if (ADDRESS(spare_block_object) == 0u)
				break;
			AFTER(sprite, -1)->borrowed_object = 0u;
			spare_block_object->flags = OBJECT_FREE;
			sprite = SPRITE_ENTRY(spare_block_object->sprites);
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

/* Takes the last free object, from the end of the object table down, to lend its sprites, and reports
   whether there was one. */
void borrow_object_for_sprites(struct object **p_object, uint32_t *p_object_borrowed)
{
	uint32_t object_borrowed = 0;
	struct object *object = NULL;

	object = OBJECT_NUMBER(31);
	for (;;)
	{
		if (object->flags == OBJECT_FREE)
		{
			object->flags = OBJECT_LENDS_SPRITES;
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

	priority = object->attributes & OBJECT_PRIORITY;
	if (priority == 0u)
	{
		ram.object_sprite_priority = ram.step_sprite_priority;
		return;
	}
	priority >>= 2;
	ram.object_sprite_priority = priority;
	ram.object_sprite_priority |= priority >> 2;
}

/* Writes the object's shadow as a sprite on the floor under it, using the shadow_sprites entry that
   shadow_player names. */
struct sprite_entry *write_shadow_sprite(struct object *object, struct sprite_entry *sprite)
{
	const struct shadow_sprite *shadow_record = NULL;

	sprite->y = object->floor_z + object->y;
	sprite->x = object->x;
	shadow_record = &shadow_sprites[object->shadow_player & SHADOW];
	sprite->flags = shadow_record->attributes;
	set_object_priority(object);
	sprite->priority_and_colour = (ram.object_sprite_priority | 0x80u) << 8;
	sprite->code = shadow_record->code;
	sprite->zoom_y = 0x40u;
	sprite = AFTER(sprite, 1);
	return sprite;
}
