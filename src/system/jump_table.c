/**
 *    Name:        system/jump_table.c
 *    Description: the fixed program's entry points for the banks (an LBRA each) and the routines the decompiler folded into them
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* On a new special attack, credits the player who hit an enemy, gives them its points and sends the
   object to its hit state, or its defeated state with no vitality left, safe from more hits. */
void object_take_special_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
		return;
	if (object->hit < HIT_FLINCH || object->hit > 0x15)
		return;
	if (object->state & 0x80)
		return;
	struct object *attacker = hitter_of(object);
	if ((object->kind & 0x80) && attacker->kind <= KIND_LISA)
	{
		attacker->player.blow_landed++;
		set_object_hit(attacker, object);
	}
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (attacker->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	object->flags = OBJECT_SHOWN;
	if (object->vitality != 0)
		object->state = OBJECT_HURT;
	else
		object->state = OBJECT_BEATEN;
	object->action = 0;
	object->action_step = 0;
}

/* Calls the enemies' hit check: a special attack starts the reaction it calls for (a flinch, a
   knock-down, a spin or a knock-back). */
void vector_enemy_take_special_hit(struct object *object)
{
	enemy_check_hit(object);
}

/* Jumps to the routine that marks a gone enemy's points to be scored and frees its place by the player
   it went after. */
void vector_enemy_score_and_release(struct object *object)
{
	enemy_mark_defeated(object);
}

/* Turns the object to face the way field target_direction points (left when it is 40 to BF). */
void face_target(struct object *object)
{
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Jumps to the routine that frees the enemy's place at its player's side when it holds one (parameter
   1). */
void vector_enemy_leave_side(struct object *object, struct object *target)
{
	enemy_leave_side_if_holding(object, target);
}

/* Unused: jumps to enemy_leave_side. */
void unused_vector_enemy_leave_side(struct object *object, struct object *target)
{
	enemy_leave_side(object, target);
}

/* Jumps to print_text. */
void vector_print_text(const uint8_t *text, uint8_t colour)
{
	print_text(text, colour);
}

/* Unused: jumps to print_hex_byte (only an unused debug display calls it). */
void unused_vector_print_hex_byte(uint16_t place, uint8_t printed_byte, uint8_t colour)
{
	print_hex_byte(place, printed_byte, colour);
}

/* Calls start_object_from_setup: kind and animation, hit box, vitality and points from the setup record,
   and priority from the floor under the object. */
void vector_object_setup(struct object *object, const struct object_setup *setup)
{
	start_object_from_setup(object, setup);
}

/* Unused: does nothing. */
void unused_vector_no_op_1(void)
{
}

/* Jumps to the routine that takes gravity off the object's z speed and lands it on the floor (true when
   it lands). */
bool vector_apply_gravity(struct object *object)
{
	return apply_gravity(object);
}

/* Calls set_hit_box, which copies a hit box record into the object's attack and box fields. */
void vector_set_hit_box(struct object *object, const struct hit_box *box)
{
	set_hit_box(object, box);
}

/* Calls enemy_remove_off_screen, which removes the object once its x is past 448, scoring or releasing
   an enemy. */
void vector_remove_past_right_edge(struct object *object)
{
	enemy_remove_off_screen(object);
}

/* Calls stop_beyond_screen_edge, which stops the object's x speed when its x is outside 16 to 431. */
void vector_stop_at_screen_edges(struct object *object)
{
	stop_beyond_screen_edge(object);
}

/* Unused: jumps to enemy_on_screen. */
void unused_vector_enemy_on_screen(void)
{
	enemy_on_screen(OBJECT(0));
}

/* Jumps to clear_list_1_objects. */
void vector_clear_list_1_objects(void)
{
	clear_list_1_objects();
}

/* Turns the object to face the way it moves across, when it moves. */
void face_movement(struct object *object)
{
	if (object->x_speed == 0)
		return;
	if (object->x_speed >= 0)
		object->attributes &= ~OBJECT_FACES_LEFT;
	else
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Jumps to the routine that turns the object to face the way field target_direction points. */
void vector_face_direction(struct object *object)
{
	enemy_face_target(object);
}

/* Jumps to the routine that picks the enemy's walk animation by the way to its player. */
void vector_choose_walk_animation(struct object *object)
{
	enemy_pick_walk_animation(object);
}

/* Unused: jumps to enemy_pick_walk_animation_noting_direction. */
void unused_vector_enemy_pick_walk_animation(struct object *object)
{
	enemy_pick_walk_animation_noting_direction(object);
}

/* Jumps to the plain goon's start: its setup, its vitality 1 when its parameter is set, then its state
   2. */
void vector_goon_start(struct object *object)
{
	enemy_goon_enter(object);
}

/* Jumps to the enemies' state 2: they go after a player, take a place by it and pick an action by their
   behaviour. */
void vector_enemy_think(struct object *object)
{
	enemy_think(object);
}

/* Jumps to the enemies' state 3: they run the action in field action. */
void vector_enemy_act(struct object *object)
{
	enemy_attack(object);
}

/* Jumps to the enemies' state 4: they run the shared hit reaction in field action. */
void vector_enemy_react(struct object *object)
{
	enemy_hit_reaction(object);
}

/* Jumps to the enemies' state 5: they climb or jump to the floor field blocked found. */
void vector_enemy_climb(struct object *object)
{
	enemy_climb(object);
}

/* Unused: jumps to enemy_become_goon. */
void unused_vector_enemy_become_goon(struct object *object)
{
	enemy_become_goon(object);
}

/* Prints a digit at a tile, a blank for a 0, and gives the tile after it. */
static uint16_t print_bcd_digit(uint16_t place, uint8_t digit)
{
	if (digit == 0)
		digit = BLANK_TILE;
	draw_tile(place, digit, 0);
	place++;
	return place;
}

/* Prints a two-digit decimal byte as two tiles at place in the given colour, with a blank for a leading
   zero. */
void print_bcd_byte(uint16_t place, uint8_t bcd_byte)
{
	place = print_bcd_digit(place, bcd_byte >> 4);
	draw_tile(place, bcd_byte & 0xF, 0);
}

/* Unused: jumps to fireman_goon_effect. */
void unused_vector_fireman_goon_effect(struct object *object, uint8_t state)
{
	fireman_goon_effect(object, state);
}

/* Puts in a fireman_goon_effect object at the object's place. */
void spawn_fireman_goon_effect(struct object *object)
{
	spawn_child_object(object, fireman_goon_effect_child);
}

/* Jumps to enemy_hurt_become_goon. */
void vector_enemy_hurt_become_goon(struct object *object)
{
	enemy_hurt_become_goon(object);
}

/* Calls the plain goon's setup: facing left, after the nearest player, with the goon's behaviour and its
   retarget time. */
void vector_goon_setup(struct object *object)
{
	enemy_goon_set_up(object);
}

/* Runs the enemy's shared hit reaction by action; then, while cemetery_scroll is under 1,280, drops it
   into the pit reaction where there is no floor, else stops it at the walls. */
void enemy_react_with_pits(struct object *object)
{
	if (enemy_run_reaction(object))
		return;
	if (ram.cemetery_scroll >= 1280)
	{
		check_floor(object);
		return;
	}
	if (object->action == ENEMY_PIT)
		return;
	if (floor_at_offset(object, 0) & 0x80)
	{
		object->action = ENEMY_PIT;
		object->action_step = 0;
	}
}

/* Clears the 6 objects of list 2, keeping their sprite slots, except those lending their sprites. */
void clear_child_objects(void)
{
	struct object *object_place = OBJECT_NUMBER(8);

	for (ram.cleared_objects_left = 6; ram.cleared_objects_left != 0; ram.cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = sprites_of(object_place);

			clear_object(object_place);
			ram.cleared_object_words_left = 0;
			set_sprites(object_place, saved_sprites);
		}
		object_place = AFTER(object_place, 1);
	}
}

/* Runs the enemy's shared hit reaction by action; then stops it at the walls, unless it is in a defeat
   or pit action. */
void enemy_react_with_walls(struct object *object)
{
	if (enemy_run_reaction(object))
		return;
	if (object->action < ENEMY_DEFEATED_FORWARD)
		check_floor(object);
}

/* Unused: does nothing. */
void unused_vector_no_op_2(void)
{
}

/* Calls set_speeds_from_direction, which sets the object's x and y speeds from a heading (direction and
   speed). */
void vector_set_speed_by_direction(struct object *object, uint8_t walk_direction, uint8_t walk_speed)
{
	set_speeds_from_direction(object, walk_direction, walk_speed);
}

/* Unused: jumps to scaled_sine. */
void unused_vector_scaled_sine(uint8_t walk_direction, uint8_t walk_speed)
{
	scaled_sine(walk_direction, walk_speed);
}

/* Calls direction_to, which gives the direction from one object to another in 256ths of a turn. */
uint8_t vector_direction_to(struct object *object, struct object *other)
{
	return direction_to(object, other);
}

/* Jumps to the routine that makes the nearest player the enemy's target. */
struct object *vector_choose_nearest_player(struct object *object)
{
	return enemy_target_nearest_player(object);
}

/* Calls enemy_random, which mixes the random number into the enemies' random byte and returns it. */
uint8_t vector_next_random_byte(void)
{
	return enemy_random();
}

/* Calls enemy_look_at_target, which measures the distance and the way to the target into target_dx,
   target_dy and target_direction. */
void vector_measure_target(struct object *object, struct object *target)
{
	enemy_look_at_target(object, target);
}

/* Unused: jumps to enemy_find_attack_range. */
void unused_vector_enemy_find_attack_range(struct object *object, const struct attack_range *range)
{
	enemy_find_attack_range(object, range);
}

/* Calls spawn_child_object, which puts in a child object by its record, at an offset from the object. */
struct object *vector_spawn_child(struct object *object, const struct child_object *record)
{
	return spawn_child_object(object, record);
}

/* Puts an object of list 2 in a free slot, with the type and offset from the object that the record
   gives; NULL when there is no room. */
struct object *spawn_list_2_child(struct object *object, const struct child_object *child_object)
{
	struct object *child;

	if (!take_free_object(&child, 2))
		return NULL;
	child->type = child_object->list;
	place_child_object(object, child_object, child);
	return child;
}

/* Returns the floor map's cell at the object's place moved by floor_probe_dx across and floor_probe_dy
   on the floor. */
int8_t floor_at_scratch_offset(struct object *object)
{
	ram.floor_offset_x = ram.floor_probe_dx;
	ram.floor_offset_y = ram.floor_probe_dy;
	return FLOOR_CELL(floor_cell_at(object))->value;
}

/* Jumps to floor_at_offset. */
uint8_t vector_floor_at_offset(struct object *object, uint8_t x_offset)
{
	return floor_at_offset(object, x_offset);
}

/* Jumps to floor_ahead. */
uint8_t vector_floor_ahead(struct object *object)
{
	return floor_ahead(object);
}

/* Unused: jumps to enemy_start_climbing. */
void unused_vector_enemy_start_climbing(struct object *object)
{
	enemy_start_climbing(object);
}

/* Jumps to floor_ahead_x. */
uint8_t vector_floor_ahead_x(struct object *object)
{
	return floor_ahead_x(object);
}

/* Jumps to floor_ahead_y. */
uint8_t vector_floor_ahead_y(struct object *object)
{
	return floor_ahead_y(object);
}

/* Toggles whether the object is shown, with one more of its flags: called each frame, it blinks. */
void blink(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
}

/* Unused: on a floor, takes the floor cell's height and sprite priority under the object. */
void unused_take_floor_height_and_priority(struct object *object)
{
	uint8_t floor_cell = floor_at_offset(object, 0);

	if (!(floor_cell & 0x80))
	{
		ram.floor_priority_bits = floor_cell;
		LOW_BYTE(object->floor_z) = (floor_cell & 0xF) << 3;
		ram.floor_priority_bits &= 0x30;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | ram.floor_priority_bits;
	}
}

/* Gives the place of the floor map's cell under the object. */
uint16_t floor_cell_under(struct object *object)
{
	ram.floor_offset_x = 0;
	ram.floor_offset_y = 0;
	return floor_cell_at(object);
}

/* Jumps to check_skip. */
bool vector_check_skip(uint8_t wait)
{
	return check_skip(wait);
}

/* Jumps to queue_job. */
void vector_queue_job(uint8_t argument)
{
	queue_job(0, argument);
}

/* Jumps to reset_sound. */
void vector_reset_sound(void)
{
	reset_sound();
}

/* The hit reaction of the enemies with their own hit animations, by its step: a flinch or a knock-down
   by field action and getting up, or when defeated lying down and then becoming a plain goon or blinking
   out; it keeps them inside the screen and stops them at the walls. */
void enemy_hurt(struct object *object)
{
	switch (object->action_step & 0x7F)
	{
	case ENEMY_HURT_START:
		enemy_hurt_start(object);
		break;
	case ENEMY_HURT_RECOVER:
		enemy_hurt_recover(object);
		break;
	case ENEMY_HURT_FALL_DEFEATED:
		enemy_hurt_fall_defeated(object);
		break;
	case ENEMY_HURT_LIE_DEFEATED:
		enemy_hurt_lie_defeated(object);
		break;
	case ENEMY_HURT_VANISH:
		enemy_hurt_vanish(object);
		break;
	case ENEMY_HURT_FALL:
		enemy_hurt_fall(object);
		break;
	case ENEMY_HURT_GET_UP:
		enemy_hurt_get_up(object);
		break;
	}
	if (object->flags == OBJECT_FREE)
		return;
	stop_beyond_screen_edge(object);
	check_floor(object);
}

/* Jumps to the routine that, while the object falls, lands it on the floor under it (true when it
   lands). */
bool vector_check_landing(struct object *object)
{
	return land_if_falling(object);
}

/* Unused: jumps to unused_take_floor_priority. */
void unused_vector_take_floor_priority(struct object *object)
{
	unused_take_floor_priority(object);
}

/* Calls set_walk_speeds_from_direction, which sets the object's x and y speeds for walking towards
   heading. */
void vector_set_walk_speed_by_direction(struct object *object, uint8_t heading)
{
	set_walk_speeds_from_direction(object, heading);
}

/* Unused: does nothing. */
void unused_vector_no_op_3(void)
{
}

/* Calls direction_to_beside, which gives the direction from the object to the place x_offset pixels
   across from the other one. */
uint8_t vector_direction_to_offset(struct object *object, struct object *other, uint8_t x_offset)
{
	return direction_to_beside(object, other, x_offset);
}

/* Checks the object's hit box against the 8 enemies' (list 0) that can be hit; each pair that touches
   takes the other's damage and attack. */
void check_hits_with_enemies(struct object *object)
{
	object->flags &= ~OBJECT_WAS_HIT;
	object->hit = HIT_NONE;
	struct object *other = OBJECT_NUMBER(14);
	for (ram.hit_check_enemies_left = 8; ram.hit_check_enemies_left != 0; ram.hit_check_enemies_left--)
	{
		if (other->flags & OBJECT_HITTABLE)
		{
			if (boxes_overlap(object, other))
				trade_hits(object, other);
		}
		other = AFTER(other, 1);
	}
}

/* Calls palette_request, which starts the palette job that palette_request_kind asks for. */
struct palette_job *vector_palette_request(uint16_t request)
{
	return palette_request(request);
}

/* Unused: jumps to unused_collide_with_list_1_objects. */
void unused_vector_collide_with_list_1_objects(struct object *object)
{
	unused_collide_with_list_1_objects(object);
}

/* Calls take_free_object, which takes a free object of the given list and tells whether there was one. */
bool vector_find_free_slot(uint8_t list_number, struct object **p_slot)
{
	return take_free_object(p_slot, list_number);
}

/* Jumps to queue_sound. */
void vector_queue_sound(uint16_t command)
{
	queue_sound(command);
}

/* Removes a live object whose x is outside 64 to 447 and returns whether it is still inside. */
bool remove_off_screen(struct object *object, bool on_screen)
{
	if (object->flags != OBJECT_FREE)
	{
		uint16_t window_x = object->x - PAST_LEFT(0);

		on_screen = window_x < SCREEN_SPAN(0, 64);
		if (!on_screen)
			object->flags = OBJECT_FREE;
	}
	return on_screen;
}

/* Finds the nearest player in play to the object (nearest_player_found, nearest_player_distance). True
   when there is one. */
bool find_nearest_player(struct object *object, uint8_t *p_distance_low)
{
	uint8_t distance_low = *p_distance_low;
	bool player_found;

	if (ram.stage_player_count != 0)
	{
		struct object *player = OBJECT_NUMBER(0);
		uint16_t distance = 0x7FFF;

		ram.nearest_player_distance = 0x7FFF;
		for (uint8_t players_to_check = 0; players_to_check < 4; players_to_check++)
		{
			if (player->flags != OBJECT_FREE && !(player->state & 0x80))
			{
				int16_t x_distance = object->x - player->x;

				if (x_distance < 0)
					x_distance = -x_distance;
				distance = object->y - player->y;
				if (distance & 0x8000)
					distance = -distance;
				distance += x_distance;
				if (distance < ram.nearest_player_distance)
				{
					ram.nearest_player_distance = distance;
					set_nearest_player_found(player);
				}
			}
			player = AFTER(player, 2);
		}
		distance_low = distance;
		player_found = ram.nearest_player_distance_high < 0x7F;
	}
	else
		player_found = false;
	*p_distance_low = distance_low;
	return player_found;
}

/* Jumps to queue_sound_unless_attract. */
void vector_queue_sound_unless_attract(uint16_t command)
{
	queue_sound_unless_attract(command);
}

/* Jumps to clear_objects. */
void vector_clear_objects(void)
{
	clear_objects();
}

/* Jumps to clear_sprites. */
void vector_clear_sprites(void)
{
	clear_sprites();
}

/* Jumps to clear_layer_a. */
void vector_clear_layer_a(void)
{
	clear_layer_a();
}

/* Jumps to clear_layer_b. */
void vector_clear_layer_b(void)
{
	clear_layer_b();
}

/* Jumps to clear_text_layer. */
void vector_clear_text_layer(void)
{
	clear_text_layer();
}

/* Jumps to queue_sound_always. */
void vector_queue_sound_always(uint16_t command)
{
	queue_sound_always(command);
}

/* Jumps to insert_high_score. */
void vector_insert_high_score(int8_t place)
{
	insert_high_score(place);
}

/* Jumps to high_score_rank. */
uint8_t vector_high_score_rank(uint16_t score)
{
	high_score_rank(score);
	return ram.high_score_place_found;
}

/* Prints a four-digit decimal word as tiles at place, with blanks for the leading zeros. */
void print_bcd_word(uint16_t place, uint16_t value)
{
	uint8_t high_byte = value >> 8;

	place = print_bcd_digit(place, high_byte >> 4);
	place = print_bcd_digit(place, high_byte & 0xF);
	uint8_t low_byte = value;
	uint8_t digit = low_byte >> 4;
	if (digit == 0 && high_byte == 0)
		digit = BLANK_TILE;
	draw_tile(place, digit, 0);
	place++;
	draw_tile(place, low_byte & 0xF, 0);
}

/* Jumps to the routine that finds a free object in the list bits 2-3 of B name (a spawn record's flags). */
struct object *vector_find_free_slot_by_flags(uint8_t spawn_flags)
{
	return take_free_object_for_spawn(spawn_flags);
}

/* Jumps to the routine that draws B strips of 8 pixels of the layer A names, from its scroll on. */
void vector_draw_layer_strips(uint8_t layer, uint8_t columns)
{
	draw_layer_columns(layer, columns);
}

/* Jumps to the routine that sets the layers' tile pages by the map's scene and area. */
void vector_set_layer_modes(void)
{
	set_area_tile_banks();
}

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

/* Jumps to erase_text. */
void vector_erase_text(const uint8_t *text)
{
	erase_text(text);
}

/* The enemies' hit check: a special attack starts the reaction it calls for, or the defeat when the
   enemy's vitality is gone. */
void enemy_take_special_hit_or_fall(struct object *object)
{
	if (enemy_take_hit(object))
		return;
	if (object->vitality == 0)
	{
		if (!object->hit_from_behind)
			object->action = ENEMY_DEFEATED_BACKWARD;
		else
			object->action = ENEMY_DEFEATED_FORWARD;
		object->action_step = 0;
		return;
	}
	if (enemy_react_to_heavy_hit(object))
		return;
	unreachable();
}

/* Jumps to the routine that queues the scene's music. */
void vector_play_scene_music(void)
{
	play_stage_music();
}

/* Turns the boss's colours to the new level if it is lower than the one they have. */
static void boss_shade_lower(struct object *object)
{
	uint8_t shade_level = ram.shade_new_level;

	if (shade_level < object->boss_shade.shade_level)
	{
		object->boss_shade.shade_level = shade_level;
		ram.palette_request_kind = PALETTE_REQUEST_SHADE;
		uint16_t normal = hurt_effect_rows[ram.shade_effect_row][ram.shade_new_level];
		request_palette_effect_in_slot(shade_job_of(object), normal);
	}
}

/* Turns the boss's colours by how much of its vitality is left, in 5 steps of A, with the palette
   effects of row B of hurt_effect_rows; the first call starts the row's normal effect and keeps its job. */
void boss_shade_by_vitality(struct object *object, uint8_t step, uint8_t row)
{
	ram.shade_arguments = (step << 8) | row;
	ram.shade_new_level = 0;
	if (object->vitality == 0)
	{
		if (shade_job_of(object) != NO_PALETTE_JOB)
			boss_shade_lower(object);
		return;
	}
	if (shade_job_of(object) == NO_PALETTE_JOB)
	{
		object->boss_shade.shade_level = 5;
		object->boss_shade.full_vitality = object->vitality;
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		set_shade_job(object, palette_request(hurt_effect_rows[ram.shade_effect_row][0]));
		return;
	}
	ram.shade_vitality_over = step * 5;
	ram.shade_vitality_over = object->boss_shade.full_vitality - ram.shade_vitality_over;
	ram.shade_vitality_over = object->vitality - ram.shade_vitality_over;
	uint8_t threshold = ram.shade_vitality_step;
	ram.shade_new_level++;
	while (threshold < ram.shade_vitality_over)
	{
		threshold += ram.shade_vitality_step;
		if (++ram.shade_new_level == 5)
			return;
	}
	boss_shade_lower(object);
}

/* Jumps to the routine that puts the camera and both layers at x D. */
void vector_set_scroll_x(uint16_t scroll_x)
{
	set_scroll_x(scroll_x);
}

/* Jumps to the routine that puts the camera and both layers at y D. */
void vector_set_scroll_y(uint16_t scroll_y)
{
	set_scroll_y(scroll_y);
}

/* Prints text in characters of 2 by 2 tiles, in colour plus 2: the text gives its screen place, '/'
   starts a new place and a hash ends it. */
void print_big_text(const uint8_t *text, uint8_t colour)
{
	colour += 2;
	for (;;)
	{
		uint16_t place = data_word(text);

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			character = (character - 0x30u) << 2;
			draw_tile(place, character, colour);
			character++;
			draw_tile(place + 1, character, colour);
			character++;
			draw_tile(place + LAYER_COLUMNS, character, colour);
			draw_tile(place + LAYER_COLUMNS + 1, character + 1, colour);
			place += 2;
		}
	}
}

/* Blanks a text that print_big_text printed, 2 x 2 tiles a character. */
void erase_big_text(const uint8_t *text)
{
	for (;;)
	{
		uint16_t place = data_word(text);

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			erase_tile(place);
			erase_tile(place + 1);
			erase_tile(place + LAYER_COLUMNS);
			erase_tile(place + LAYER_COLUMNS + 1);
			place += 2;
		}
	}
}
