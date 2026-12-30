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

/* Takes A objects from X out of the game (flags 1) and gives their sprites fixed orders from FF down, so
   a screen can draw with them. */
void reserve_objects_for_sprites(struct object *object, uint8_t object_count)
{
	uint8_t objects_left = object_count;
	uint8_t order = 0xFF;

	do
	{
		struct sprite_entry *sprite_place = sprites_of(object);

		for (uint8_t sprites_left = 8; sprites_left != 0; sprites_left--)
		{
			object->flags = OBJECT_LENDS_SPRITES;
			sprite_place->depth = order;
			sprite_place = AFTER(sprite_place, 1);
			order--;
		}
		object = AFTER(object, 1);
		objects_left--;
	} while (objects_left != 0);
}

/* At each frame, unless the sprites are frozen: sets the step's sprite priority, then animates every
   object, moves them and their sprites and orders their sprites by depth. */
void update_sprites(void)
{
	if (ram.objects_frozen)
		return;
	set_step_sprite_priority();
	animate_objects();
	move_objects();
	sort_objects_by_depth();
}

/* Runs the animation of each object that is on and clears the sprites of those that are off. */
void animate_objects(void)
{
	for (struct object *object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
	{
		uint8_t flags = object->flags;

		if (flags == OBJECT_FREE)
			clear_object_sprites(object);
		else if (flags != OBJECT_LENDS_SPRITES)
			object = animate_object(object);
	}
}

/* Clears the object's sprites, and those of the objects that lent it more. */
void clear_object_sprites(struct object *object)
{
	struct sprite_entry *sprite = sprites_of(object);

	ram.clear_slots_left = 8;
	while (sprite->flags != 0)
	{
		sprite->flags = 0;
		sprite->depth = 0;
		sprite = AFTER(sprite, 1);
		if (--ram.clear_slots_left != 0)
			continue;
		struct object *next_lender = borrowed_object_of(AFTER(sprite, -1));
		if (next_lender == NO_OBJECT)
			break;
		ram.clear_slots_left = 8;
		set_borrowed_object(AFTER(sprite, -1), NO_OBJECT);
		next_lender->flags = OBJECT_FREE;
		sprite = sprites_of(next_lender);
	}
}

/* Draws the object and counts its frame's time down. */
static struct object *draw_object_and_count(struct object *object)
{
	struct sprite_entry *sprites = sprites_of(object);

	if (object->frame_time == 0)
		return draw_object(object, sprites);
	object = draw_object(object, sprites);
	object->frame_time--;
	return object;
}

/* Draws the object's animation when its frame changes, a new animation starts, it is zoomed or asked to;
   otherwise counts its frame's time down. */
struct object *animate_object(struct object *object)
{
	if (object->animation & 0x80)
		return draw_object(object, sprites_of(object));
	uint8_t animation_flags = object->animation_flags;
	if (animation_flags & 0x80)
		return draw_object_and_count(object);
	if (animation_flags & ANIMATION_HELD)
	{
		object->animation_flags = 0;
		return object;
	}
	if (object->flags & OBJECT_ZOOMED)
		return draw_object_and_count(object);
	if (object->frame_time != 0)
	{
		object->frame_time--;
		object->animation_flags = 0;
		return object;
	}
	return draw_object(object, sprites_of(object));
}

/* Moves all of an object's sprites to the side, the borrowed ones too. */
static void shift_sprites_across(struct object *object)
{
	ram.move_slots_left = 8;
	struct sprite_entry *sprite = sprites_of(object);
	while (sprite->flags != 0)
	{
		sprite->x += ram.sprite_move;
		sprite = AFTER(sprite, 1);
		if (--ram.move_slots_left != 0)
			continue;
		struct object *x_lender_found = borrowed_object_of(AFTER(sprite, -1));
		if (x_lender_found == NO_OBJECT)
			break;
		sprite = sprites_of(x_lender_found);
		ram.move_slots_left = 8;
	}
}

/* Moves all of an object's sprites up or down, the borrowed ones too; its shadow only with the floor. */
static void shift_sprites_down(struct object *object)
{
	ram.move_slots_left = 8;
	struct sprite_entry *sprite = sprites_of(object);
	while (sprite->flags != 0)
	{
		int16_t sprite_step = ram.sprite_move;

		if (sprite->priority_and_colour & 0x8000)
			sprite_step = ram.shadow_move_y;
		sprite->y += sprite_step;
		sprite = AFTER(sprite, 1);
		if (--ram.move_slots_left != 0)
			continue;
		struct object *y_lender_found = borrowed_object_of(AFTER(sprite, -1));
		if (y_lender_found == NO_OBJECT)
			break;
		sprite = sprites_of(y_lender_found);
		ram.move_slots_left = 8;
	}
}

/* Moves every object that is on by its x, y and z speeds and by the camera's move, and moves its sprites
   with it without drawing them again. */
void move_objects(void)
{
	ram.camera_move_x = (int8_t)(ram.last_stage_scroll_x - ram.camera_x);
	ram.camera_move_y = (int8_t)(ram.camera_y - ram.last_stage_scroll_y);
	for (struct object *object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			uint16_t screen_step_x = ((uint8_t)ram.camera_move_x << 8) + object->x_speed;

			if (screen_step_x != 0)
			{
				int16_t sprite_shift_x = (int8_t)(((screen_step_x + (((object->x & 0xFF) << 8) | object->x_fraction)) >> 8) - object->x);

				ram.sprite_move = sprite_shift_x;
				shift_sprites_across(object);
			}
			uint32_t moved_object_x = ((object->x << 8) | object->x_fraction) + object->x_speed;
			object->x = moved_object_x >> 8;
			object->x_fraction = moved_object_x;
			object->x = ram.camera_move_x + (moved_object_x >> 8);
			uint16_t screen_step_y = ((uint8_t)ram.camera_move_y << 8) + object->y_speed;
			int16_t floor_shift_y = (int8_t)(((screen_step_y + (((object->y & 0xFF) << 8) | object->y_fraction)) >> 8) - object->y);
			ram.shadow_move_y = floor_shift_y;
			int16_t z_speed = object->z_speed;
			uint16_t height_shift = (int8_t)(((z_speed + (((object->z & 0xFFu) << 8) | object->z_fraction)) >> 8) - object->z);
			int16_t sprite_shift_y = height_shift + ram.shadow_move_y;
			ram.sprite_move = sprite_shift_y;
			if (sprite_shift_y != 0 || (object->flags & OBJECT_IN_AIR))
				shift_sprites_down(object);
			uint32_t moved_object_y = (((uint16_t)object->y << 8) | object->y_fraction) + object->y_speed;
			object->y = moved_object_y >> 8;
			object->y_fraction = moved_object_y;
			object->y = ram.camera_move_y + (moved_object_y >> 8);
			int16_t object_z_speed = object->z_speed;
			if (object_z_speed != 0)
			{
				uint32_t moved_object_z = object_z_speed + (((uint16_t)object->z << 8) | object->z_fraction);

				object->z = moved_object_z >> 8;
				object->z_fraction = moved_object_z;
			}
		}
}

/* Puts each object that is on in the row of its y, after those already there. */
static void put_objects_in_depth_rows(void)
{
	for (struct object *object = OBJECT_NUMBER(0); object != OBJECT_NUMBER(32); object = AFTER(object, 1))
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			int16_t object_y = object->y;
			uint16_t object_row;

			if (object_y >= 0)
			{
				if (object_y <= 383)
					object_row = object->y;
				else
					object_row = 383;
			}
			else
				object_row = 0;
			object_row &= ~1;
			struct depth_row *row_place = DEPTH_ROW_NUMBER(object_row / 2);
			if (first_object_of(row_place) == NO_OBJECT)
				set_first_object(row_place, object);
			else
			{
				struct object *last_in_row = first_object_of(row_place);

				while (draw_next_of(last_in_row) != NO_OBJECT)
					last_in_row = draw_next_of(last_in_row);
				set_draw_next(last_in_row, object);
			}
		}
}

/* Numbers the objects' sprites row by row, and empties the rows. */
static void number_sprites_by_depth(void)
{
	struct depth_row *row_place = DEPTH_ROW_NUMBER(0);

	ram.next_sprite_number = 1;
	for (ram.depth_rows_left = 192; ram.depth_rows_left != 0; ram.depth_rows_left--)
	{
		struct object *row_object = first_object_of(row_place);

		row_place = AFTER(row_place, 1);
		if (row_object != NO_OBJECT)
		{
			set_first_object(AFTER(row_place, -1), NO_OBJECT);
			for (;;)
			{
				struct sprite_entry *sprite = sprites_of(row_object);

				ram.sort_slots_left = 8;
				while (sprite->flags != 0)
				{
					uint8_t sprite_order = ram.next_sprite_number;

					if (!(row_object->flags & 0x80))
						sprite_order = 0;
					sprite->depth = sprite_order;
					ram.next_sprite_number++;
					sprite = AFTER(sprite, 1);
					if (--ram.sort_slots_left != 0)
						continue;
					struct object *sort_lender = borrowed_object_of(AFTER(sprite, -1));
					if (sort_lender == NO_OBJECT)
						break;
					sprite = sprites_of(sort_lender);
					ram.sort_slots_left = 8;
				}
				struct object *next_drawn_read = draw_next_of(row_object);
				if (next_drawn_read == NO_OBJECT)
					break;
				set_draw_next(row_object, NO_OBJECT);
				row_object = next_drawn_read;
			}
		}
	}
}

/* Orders the shown objects by their y, a row of the depth table for every 2 lines, and numbers their
   sprites in that order for the screen. */
void sort_objects_by_depth(void)
{
	put_objects_in_depth_rows();
	number_sprites_by_depth();
}

/* Sets the sprites' default priority for the story's step. */
void set_step_sprite_priority(void)
{
	ram.step_sprite_priority = step_sprite_priorities[ram.game_step];
}

/* Writes the sprites of the object's frame; when they are more than 8 it borrows another object's slots,
   and with none free it draws nothing. */
static struct object *write_frame_sprites(struct object *object, struct sprite_entry *sprites, const struct listed_sprite *list)
{
	if ((uint8_t)(ram.frame_sprites_left + ram.draw_shadow_sprite) < 8)
		return write_object_sprites(object, sprites, list);
	struct object *lender = borrowed_object_of(AFTER(sprites, 7));
	if (lender != NO_OBJECT)
	{
		set_borrowed_object(AFTER(sprites, 7), lender);
		return write_object_sprites(object, sprites, list);
	}
	lender = borrow_object_for_sprites();
	if (lender != NULL)
	{
		set_borrowed_object(AFTER(sprites, 7), lender);
		return write_object_sprites(object, sprites, list);
	}
	clear_object_sprites(object);
	return object;
}

/* Steps the object's animation and writes its frame's sprites and shadow into its slots, borrowing
   another object's sprites when the 8 are not enough. */
struct object *draw_object(struct object *object, struct sprite_entry *sprites)
{
	ram.draw_shadow_sprite = 0;
	ram.sprite_slot = 0;
	if (object->flags & OBJECT_IN_AIR)
		ram.draw_shadow_sprite++;
	ram.drawn_animation_flags = object->animation_flags;
	object->animation_flags = 0;
	uint8_t kind = object->kind;
	uint8_t animation_data, index;
	if (kind & 0x80)
	{
		animation_data = animation_sets_high[kind & 0x7F].bank;
		index = animation_sets_high[kind & 0x7F].index;
	}
	else
	{
		animation_data = animation_sets[kind].bank;
		index = animation_sets[kind].index;
	}
	if (object->frame_time == 0)
		object->frame++;
	const uint16_t *animations = LIST_OF(animation_data, uint16_t, *DATA_OF(animation_data, uint16_t, BANK_WINDOW + index));
	ram.frame_attributes = 0xC0;
	if (object->attributes & OBJECT_FACES_LEFT)
		ram.frame_attributes |= 0x10;
	uint8_t animation = object->animation;
	if (animation & 0x80)
	{
		object->frame_time = 0;
		object->frame = 0;
		animation &= ~ANIMATION_RESTART;
		object->animation = animation;
	}
	uint16_t frame_at = animations[animation] + (int8_t)(object->frame << 2);
	const struct animation_frame *frame_record = DATA_OF(animation_data, struct animation_frame, frame_at);
	uint8_t frame_head = frame_record->sprites;
	if (frame_head & 0x80)
	{
		object->animation_flags |= ANIMATION_ENDED;
		const struct animation_end *end = DATA_OF(animation_data, struct animation_end, frame_at);
		if (frame_head & 1)
			object->frame = end->argument;
		else
		{
			object->frame = 0;
			object->animation = end->argument;
		}
		frame_record = DATA_OF(animation_data, struct animation_frame, end->address);
		uint8_t frame_flags = frame_record->sprites;
		ram.frame_marked = frame_flags & 0x10;
		ram.frame_sprites_left = frame_flags & 0xF;
		object->frame_time = frame_record->time;
	}
	else
	{
		ram.frame_marked = frame_head & 0x10;
		ram.frame_sprites_left = frame_head & 0xF;
		if (object->frame_time == 0)
			object->frame_time = frame_record->time;
	}
	if (ram.frame_marked)
		object->animation_flags |= ANIMATION_MARK;
	set_object_priority(object);
	ram.sprite_slot = 0;
	return write_frame_sprites(object, sprites, LIST_OF(animation_data, struct listed_sprite, frame_record->list));
}

/* Scales a sprite's offset by its object's zoom. */
static struct object *sprite_zoom_offset(struct object *object, bool negative_offset, uint8_t offset_size_x, uint8_t zoom_x)
{
	if (negative_offset)
	{
		offset_size_x = -offset_size_x;
		ram.zoom_offset_negative--;
	}
	ram.zoom_offset = offset_size_x;
	set_zoomed_object(object);
	uint32_t zoomed_product_x = zoom_steps[zoom_x] * ram.zoom_offset;
	ram.zoomed_offset = ((zoomed_product_x >> 16) << 8) | ((uint16_t)zoomed_product_x >> 8);
	return zoomed_object();
}

/* Clears the slots a frame left over, and frees the objects whose slots it had borrowed. */
static void clear_sprites_left_over(struct sprite_entry *sprite)
{
	for (;;)
	{
		if (ram.sprite_slot == 8)
		{
			struct object *spare_block_object = borrowed_object_of(AFTER(sprite, -1));

			if (spare_block_object == NO_OBJECT)
				break;
			set_borrowed_object(AFTER(sprite, -1), NO_OBJECT);
			spare_block_object->flags = OBJECT_FREE;
			sprite = sprites_of(spare_block_object);
			ram.sprite_slot = 0;
		}
		if (sprite->flags == 0)
			break;
		sprite->flags = 0;
		sprite->depth = 0;
		sprite = AFTER(sprite, 1);
		ram.sprite_slot++;
	}
}

/* The zoom and the place of a zoomed object's sprite: how far it is from the object is zoomed too. Gives
   the object. */
static struct object *write_zoomed_sprite(struct object *object, struct sprite_entry *sprite, const struct listed_sprite *list)
{
	sprite->flags &= 0xBF;
	uint8_t zoom_x = object->zoom_x;
	if (zoom_x < NORMAL_SIZE / 4)
		zoom_x = NORMAL_SIZE / 4;
	sprite->zoom_x = zoom_x;
	zoom_x -= NORMAL_SIZE / 4;
	ram.zoom_offset_negative = 0;
	uint8_t offset_size_x = list->x;
	if (offset_size_x == 0)
		sprite->x = object->x;
	else
	{
		object = sprite_zoom_offset(object, (offset_size_x & 0x80) != 0, offset_size_x, zoom_x);
		if ((ram.frame_attributes ^ ram.zoom_offset_negative) & 0x10)
			sprite->x = object->x - ram.zoomed_offset;
		else
			sprite->x = object->x + ram.zoomed_offset;
	}
	uint8_t zoom_y = object->zoom_y;
	if (zoom_y < NORMAL_SIZE / 4)
		zoom_y = NORMAL_SIZE / 4;
	sprite->zoom_y = zoom_y;
	zoom_y -= NORMAL_SIZE / 4;
	ram.zoom_offset_negative = 0;
	uint8_t offset_size_y = list->y;
	int16_t new_y;
	if (offset_size_y == 0)
		new_y = object->y;
	else
	{
		object = sprite_zoom_offset(object, (offset_size_y & 0x80) != 0, offset_size_y, zoom_y);
		if (ram.zoom_offset_negative != 0)
			new_y = object->y - ram.zoomed_offset;
		else
			new_y = object->y + ram.zoomed_offset;
	}
	sprite->y = new_y + object->z;
	return object;
}

/* Writes the frame's listed sprites into the object's slots (code, colour, attributes and place, zoomed
   if flagged), then its shadow, and clears the slots left over. */
struct object *write_object_sprites(struct object *object, struct sprite_entry *sprite, const struct listed_sprite *list)
{
	do
	{
		ram.sprite_flipped = 0;
		int16_t listed_code = list->code;
		if (listed_code >= 0)
			sprite->code = listed_code;
		else
		{
			sprite->code = listed_code & 0x7FFF;
			ram.sprite_flipped = 0x10;
		}
		uint8_t colour_bits = object->attributes;
		if (colour_bits & 0x80)
			colour_bits &= 0xF;
		else
			colour_bits = list->colour;
		sprite->priority_and_colour = (ram.object_sprite_priority << 8) | colour_bits;
		sprite->flags = (ram.frame_attributes ^ ram.sprite_flipped) | list->attributes;
		if (object->flags & OBJECT_ZOOMED)
			object = write_zoomed_sprite(object, sprite, list);
		else
		{
			int8_t plain_offset = list->x;

			if (ram.frame_attributes & 0x10)
				plain_offset = -plain_offset;
			sprite->x = plain_offset + object->x;
			sprite->y = list->y + object->y + object->z;
			sprite->zoom_y = NORMAL_SIZE;
		}
		sprite = AFTER(sprite, 1);
		if (++ram.sprite_slot == 8)
		{
			sprite = sprites_of(borrowed_object_of(AFTER(sprite, -1)));
			ram.sprite_slot = 0;
		}
		list++;
	} while (--ram.frame_sprites_left >= 0);
	object->flags &= ~OBJECT_ZOOMED;
	if (ram.draw_shadow_sprite != 0)
	{
		sprite = write_shadow_sprite(object, sprite);
		ram.sprite_slot++;
	}
	clear_sprites_left_over(sprite);
	return object;
}

/* Takes the last free object, from the end of the object table down, to lend its sprites; NULL when
   there is none. */
struct object *borrow_object_for_sprites(void)
{
	struct object *object = OBJECT_NUMBER(31);

	for (;;)
	{
		if (object->flags == OBJECT_FREE)
		{
			object->flags = OBJECT_LENDS_SPRITES;
			return object;
		}
		object = AFTER(object, -1);
		if (object == OBJECT_NUMBER(8))
			return NULL;
	}
}

/* Sets the priority the object's sprites get against the layers: its attributes' bits 4-5, or the step's
   default. */
void set_object_priority(struct object *object)
{
	uint8_t priority = object->attributes & OBJECT_PRIORITY;

	if (priority == 0)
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
	sprite->y = object->floor_z + object->y;
	sprite->x = object->x;
	const struct shadow_sprite *shadow_record = &shadow_sprites[object->shadow_player & SHADOW];
	sprite->flags = shadow_record->attributes;
	set_object_priority(object);
	sprite->priority_and_colour = (ram.object_sprite_priority | 0x80) << 8;
	sprite->code = shadow_record->code;
	sprite->zoom_y = NORMAL_SIZE;
	return AFTER(sprite, 1);
}
