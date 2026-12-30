/**
 *    Name:        bosses/bear.c
 *    Description: stage 5's boss (type 20, kind A2) and its cage's parts
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the bear, stage 5's boss: shows its gauge and runs its state */
void bear(struct object *object)
{
	stage_boss_set_gauge(object, bear_gauge_healths, 3u);
	switch (object->bear.phase & 0x7Fu)
	{
	case BEAR_START:
		bear_start(object);
		return;
	case BEAR_WAIT_ENTRANCE:
		bear_wait_entrance(object);
		return;
	case BEAR_STIR:
		bear_stir(object);
		return;
	case BEAR_BREAK_OUT:
		bear_break_out(object);
		return;
	case BEAR_STEP_OUT:
		bear_step_out(object);
		return;
	case BEAR_ROAR:
		bear_roar(object);
		return;
	case BEAR_CHOOSE_TARGET:
		bear_choose_target(object);
		return;
	case BEAR_WALK:
		bear_walk(object);
		return;
	case BEAR_SWIPE:
		bear_swipe(object);
		return;
	case BEAR_START_CHARGE:
		bear_start_charge(object);
		return;
	case BEAR_CHARGE:
		bear_charge(object);
		return;
	case BEAR_RECOVER:
	case BEAR_RECOVER_2:
		bear_recover(object);
		return;
	case BEAR_KNOCKED_DOWN:
		bear_knocked_down(object);
		return;
	case BEAR_CHANGE:
		bear_change(object);
		return;
	case BEAR_CHANGED:
		bear_changed(object);
		return;
	case BEAR_LONG_GET_UP:
		bear_long_get_up(object);
		return;
	case BEAR_GET_UP:
		bear_get_up(object);
		return;
	case BEAR_ATTACK_WAIT:
		bear_attack_wait(object);
		return;
	case BEAR_DEFEATED:
		bear_defeated(object);
		return;
	}
	unreachable();
}

/* A part of the bear's cage: shakes while the bear stirs, flies off as it breaks out */
void bear_part(struct object *object)
{
	int16_t z_speed = 0;
	uint8_t parts_phase = 0;
	const struct part_flight *flight_record = NULL;

	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_MOES_AND_GORGE_SCENERY;
		object->animation = ANIMATION_RESTART | 0x11u;
		return;
	}
	if (object->bear_part.phase != 0u)
	{
		z_speed = object->z_speed;
		if (object->z < 0)
		{
			object->z = 0;
			z_speed = (int16_t)-z_speed >> 1;
		}
		object->z_speed = z_speed - 0x60u;
		if (object->y <= 0x76)
			object->flags = OBJECT_FREE;
		return;
	}
	parts_phase = ram.object_group_count;
	if (parts_phase == 0u)
		return;
	if (parts_phase != 1u)
	{
		object->bear_part.phase = parts_phase;
		flight_record = &bear_part_flights[object->bear_part.number];
		object->x_speed = flight_record->speed_x;
		object->y_speed = (object->y_speed & 0xFFu) | ((flight_record->speed_y & 0xFFu) << 8);
		object->z_speed = (object->z_speed & 0xFFu) | (flight_record->speed_z << 8);
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		return;
	}
	object->z = object->bear_part.rest_height;
	if (((ram.frame_count + object->bear_part.number) & 4u) != 0u)
		object->z += 2;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* A boulder the bear's stomp brings down: falls, bounces and hurts while the bear stands */
void bear_boulder(struct object *object)
{
	int16_t word = 0, rebound_thrice = 0;
	struct object *object_2 = NULL;

	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->shadow_player = OF_NO_PLAYER;
		if (object->parameter != 0u)
		{
			object->kind = KIND_BOULDER;
			object->animation = ANIMATION_RESTART | 3u;
		}
		else
		{
			object->kind = KIND_BOULDER;
			object->animation = ANIMATION_RESTART | 3u;
		}
		object->box_width = 0x10u;
		object->box_depth = 4u;
		object->box_height = 0x10u;
		object->box_dz = 0x10u;
		object->x = ((ram.random_number & 0x1Fu) << 3) + 0x60u;
		object->y = 0xF0u + ram.camera_y;
		object->z = 0x80;
		return;
	}
	if (object->bear_boulder.landed != 0u)
	{
		if ((object->animation_flags & ANIMATION_ENDED) != 0u)
			object->flags = OBJECT_FREE;
		return;
	}
	word = object->z_speed;
	if (object->z < 0)
	{
		if (word < -0x110)
		{
			vector_queue_sound(SOUND_CRASH);
			object->y_speed = -0x180;
		}
		object->z = 0;
		ram.boulder_bounce_speed = -word;
		rebound_thrice = ram.boulder_bounce_speed + ram.boulder_bounce_speed + ram.boulder_bounce_speed;
		word = rebound_thrice >> 2;
		if (object->y <= (int16_t)(0x98u + ram.camera_y))
		{
			object->z_speed = 0;
			object->y_speed = 0;
			object->kind = KIND_OBSTACLES;
			object->animation = ANIMATION_RESTART;
			object->bear_boulder.landed++;
			return;
		}
	}
	object->z_speed = word - 0x60u;
	if ((ram.frame_count & 1u) == 0u)
	{
		object_2 = OBJECT(object->parent);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->damage = 4u;
		object->attack = HIT_BLOW;
		if (object_2->vitality == 0u)
		{
			object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
			object->damage = 0u;
			object->attack = HIT_NONE;
		}
	}
	else
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		if (OBJECT(object->parent)->vitality <= 0x48u)
		{
			object_2 = OBJECT(object->parent);
			object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
			object->damage = 4u;
			object->attack = HIT_BLOW;
			if (object_2->vitality == 0u)
			{
				object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
				object->damage = 0u;
				object->attack = HIT_NONE;
			}
			return;
		}
		object->damage = 1u;
		object->attack = HIT_FLINCH;
		check_hits_with_enemies(object);
	}
}

/* The effect shown as the beaten bear changes */
void bear_change_effect(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_FIREMAN_GOON;
		object->animation = ANIMATION_RESTART | 0x11u;
		vector_queue_sound(SOUND_BURST);
		return;
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the bear up and puts in the parts of its cage */
void bear_start(struct object *object)
{
	object->kind = KIND_BEAR;
	object->vitality = 0xE0u;
	object->bear.flinch_health = 0xE0u;
	object->bear.attack_health = 0xE0u;
	object->x += 0x40u;
	object->enemy_class = -1;
	object->entrance_pending = 0xFFu;
	object->attributes = OBJECT_FACES_LEFT;
	object->hit_from_behind = 0x40u;
	ram.cage_part_offsets = data_place(bear_part_offsets);
	ram.cage_part_number = 0;
	ram.cage_parts_left = 8u;
	bear_put_parts(object, bear_start_child_2);
	ram.cage_parts_left = 0xAu;
	bear_put_parts(object, bear_start_child_3);
	ram.cage_parts_left = 6u;
	bear_put_parts(object, bear_start_child_1);
	ram.object_group_count = 0u;
	object->bear.phase++;
}

/* Puts in up to 11 cage parts from a child record, each at its offset */
void bear_put_parts(struct object *object, const struct child_object *child_record)
{
	const struct cage_part_offset *offset = NULL;
	uint32_t slot_found = 0;
	struct object *part = NULL;

	do
	{
		if (ram.cage_part_number >= 0xB)
			break;
		vector_spawn_child(object, &part, &slot_found, child_record);
		if (slot_found)
		{
			offset = DATA_OF(STAGE_BOSSES_DATA, struct cage_part_offset, ram.cage_part_offsets);
			part->x += offset->dx;
			part->bear_part.rest_x = part->x;
			part->y += offset->dy;
			part->bear_part.rest_y = part->y;
			part->z += offset->dz;
			part->bear_part.rest_height = part->z;
			ram.cage_part_offsets += 3u;
			part->enemy_class = -1;
			part->entrance_pending = 0xFFu;
			part->bear_part.number = ram.cage_part_number;
			ram.cage_part_number++;
		}
	} while (--ram.cage_parts_left != 0u);
}

/* Waits for the stage to let it in, then stirs */
void bear_wait_entrance(struct object *object)
{
	if (ram.stage_scrolls_on != 0u)
		return;
	vector_queue_sound(SOUND_FADE_OUT);
	object->enemy_class = ENEMY_CLASS_NONE;
	object->entrance_pending = 0u;
	stage_boss_set_state(object, 0x23Cu, ANIMATION_RESTART | 0xAu);
}

/* Shakes its cage, then starts breaking out */
void bear_stir(struct object *object)
{
	if (--object->bear.wait == 0u)
	{
		ram.object_group_count = 1u;
		stage_boss_set_state(object, 0x3FAu, ANIMATION_RESTART | 0xAu);
		return;
	}
}

/* Breaks out of its cage: the parts shake, then fly; its tiles are cleared */
void bear_break_out(struct object *object)
{
	uint8_t wait_left = 0, ignored8 = 0, saved_place_high = 0;
	uint16_t cell_place = 0, row_start = 0;

	if (--object->bear.wait == 0u)
	{
		stage_boss_set_state(object, 0x428u, ANIMATION_RESTART);
		object->x_speed = -0x100;
		object->y_speed = -0x100;
		return;
	}
	wait_left = object->bear.wait;
	if (wait_left == 0xDCu)
		ram.boss_arrived = 1u;
	if ((int8_t)wait_left > 0x4B)
	{
		ram.object_group_count = 0u;
		if ((wait_left & 0x10u) == 0u)
			ram.object_group_count++;
		return;
	}
	if ((int8_t)wait_left < 0x4B)
		return;
	floor_cell_under(object, &cell_place, &ignored8);
	saved_place_high = cell_place >> 8;
	row_start = (saved_place_high << 8) | ((uint8_t)cell_place & tile_colour_at(TEXT_AT(0, 3)));
	fill_bytes(row_start, 0u, 0x100u);
	object->flags = OBJECT_SHOWN;
	object->y += 0x10;
	vector_queue_sound(SOUND_BEAR_BREAKS_OUT);
	ram.object_group_count = 2u;
}

/* Steps out with a roar and takes its hit box */
void bear_step_out(struct object *object)
{
	ram.boss_arrived = 0u;
	if (object->bear.wait == 0x26u)
		vector_queue_sound(VOICE_BEAR_STEPS_OUT);
	if (--object->bear.wait != 0u)
		return;
	stage_boss_set_hit_box(object, bear_box);
	vector_queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, 0x53Cu, ANIMATION_RESTART | 9u);
}

/* Waits out its roar, then turns to a player */
void bear_roar(struct object *object)
{
	if (--object->bear.wait != 0u)
	{
		bear_move(object);
		return;
	}
	bear_turn_to_player(object);
}

/* Takes state 6 facing the nearest player */
void bear_turn_to_player(struct object *object)
{
	bear_face_player(object, 0x610u);
}

/* The bear takes the given state facing the nearest player, hurtable; then thinks if it has charged,
   moves if no player is down, else cries. */
void bear_face_player(struct object *object, uint16_t state_wait)
{
	struct object *chase_target = NULL;

	stage_boss_set_hit_box(object, bear_box);
	stage_boss_set_state(object, state_wait, ANIMATION_RESTART | 9u);
	chase_target = vector_choose_nearest_player(object);
	object->bear.chase_target = ADDRESS(chase_target);
	stage_boss_unshield(object);
	if (object->bear.charged != 0u)
	{
		bear_think(object);
		return;
	}
	if (stage_boss_any_player_down() == 0u)
	{
		bear_move(object);
		return;
	}
	object->bear.charged++;
	vector_queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, 0x53Cu, ANIMATION_RESTART | 0xAu);
	bear_check_hit(object);
}

/* Picks its target, at random or the nearest player, and walks */
void bear_choose_target(struct object *object)
{
	uint8_t roll = 0;
	struct object *chosen_target = NULL;

	if (--object->bear.wait != 0u)
	{
		bear_move(object);
		return;
	}
	roll = ram.random_number;
	if ((roll & 8u) == 0u)
	{
		chosen_target = OBJECT_NUMBER((roll & 3u) * 2u);
		if (chosen_target->flags == OBJECT_FREE)
			chosen_target = vector_choose_nearest_player(object);
		object->bear.chase_target = ADDRESS(chosen_target);
		stage_boss_set_state(object, 0x700u, ANIMATION_RESTART);
		bear_move(object);
		return;
	}
	chosen_target = vector_choose_nearest_player(object);
	object->bear.chase_target = ADDRESS(chosen_target);
	stage_boss_set_state(object, 0x700u, ANIMATION_RESTART);
	bear_move(object);
}

/* Walks at its target, shaking the screen and dropping boulders, and swipes at a player in reach */
void bear_walk(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t player_near = 0, player_off_floor = 0, slot_found = 0;
	uint8_t direction = 0, facing = 0, playing_bits = 0;
	uint16_t state_wait = 0, boulder_roll = 0;
	const struct child_object *boulder_record = NULL;
	struct object *target = NULL;

	if ((object->animation_flags & ANIMATION_MARK) != 0u)
	{
		ram.screen_shake_on = 1u;
		ram.screen_shake_kind = 2u;
		vector_queue_sound(SOUND_BEAR_WALKS);
		boulder_roll = (uint8_t)(ram.rank << 3) * ram.random_number;
		if (boulder_roll >= 0x3000u)
		{
			boulder_record = bear_boulder_child_1;
			if ((int8_t)object->vitality < 0x20 && (ram.random_number & 3u) == 0u)
				boulder_record = bear_boulder_child_2;
			vector_spawn_child(object, &ignored_object_2, &slot_found, boulder_record);
		}
	}
	ram.reach_x = 0x30;
	ram.reach_y = 8;
	stage_boss_find_near_player(object, &playing_bits, &player_near);
	if (player_near == 0u)
	{
		target = OBJECT(object->bear.chase_target);
		if ((ram.frame_count & 7u) != 0u)
		{
			direction = vector_direction_to_offset(object, target, playing_bits);
			stage_boss_walk_by_rank(object, bear_walk_speeds, direction);
			bear_move(object);
			return;
		}
		facing = object->attributes & OBJECT_FACES_LEFT;
		if ((int16_t)target->x <= (int16_t)object->x)
		{
			if (facing != 0u)
			{
				stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, 0xDAu));
				bear_move(object);
				return;
			}
			object->attributes |= OBJECT_FACES_LEFT;
			object->animation_flags |= ANIMATION_DRAW_NOW;
			stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, 0xDAu));
			bear_move(object);
			return;
		}
		if (facing == 0u)
		{
			stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, 0x26u));
			bear_move(object);
			return;
		}
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->animation_flags |= ANIMATION_DRAW_NOW;
		stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, 0x26u));
		bear_move(object);
		return;
	}
	vector_queue_sound(SOUND_SWING);
	object->box_width = 0x28u;
	object->box_dx = -6;
	stage_boss_face_nearest_player(object);
	if (ram.player_count != 1u)
	{
		stage_boss_any_player_off_floor(&player_off_floor);
		if (player_off_floor)
		{
			stage_boss_set_state(object, 0x800u, ANIMATION_RESTART | 1u);
			stage_boss_shield(object);
			bear_swipe(object);
			return;
		}
	}
	if ((uint8_t)(object->bear.attack_health - object->vitality) > 0x10u)
	{
		object->bear.attack_health = object->vitality;
		stage_boss_set_state(object, 0x1101u, ANIMATION_RESTART | 0xAu);
		bear_move(object);
		return;
	}
	state_wait = 0x1100u | bear_attack_delays_by_players[ram.player_count - 1];
	stage_boss_set_state(object, state_wait, ANIMATION_RESTART | 0xAu);
	bear_move(object);
}

/* After its wind-up, charges across the screen */
void bear_start_charge(struct object *object)
{
	uint8_t speed_high = 0, speed_low = 0;
	uint16_t charge_speed = 0, reversed_speed = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		bear_charge_check_hit(object);
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	stage_boss_set_state(object, 0xA00u, ANIMATION_RESTART | 0xCu);
	charge_speed = bear_charge_speeds_by_rank[ram.rank / 4];
	speed_low = charge_speed;
	speed_high = charge_speed >> 8;
	if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		reversed_speed = 0u - charge_speed;
		speed_low = reversed_speed;
		speed_high = reversed_speed >> 8;
	}
	object->x_speed = (speed_high << 8) | speed_low;
	stage_boss_set_hit_box(object, bear_charge_box);
	bear_charge_check_hit(object);
}

/* Its hits while charging: flashes, or beaten */
void bear_charge_check_hit(struct object *object)
{
	struct object *hitter = NULL;
	uint32_t not_hit = 0, beaten = 0;

	stage_boss_check_hit(object, bear_beaten_vitality, &hitter, &not_hit, &beaten);
	if (not_hit)
	{
		stage_boss_move_on_screen(object);
		return;
	}
	if (beaten)
	{
		bear_beaten(object);
		return;
	}
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x27u);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	stage_boss_move_on_screen(object);
}

/* Hurts while it charges; stops into a pose, then gets up */
void bear_charge(struct object *object)
{
	object->damage = 8u;
	object->attack = HIT_KNOCK_DOWN;
	if (object->x_speed != 0u)
	{
		bear_charge_check_hit(object);
		return;
	}
	object->damage = 0u;
	object->attack = HIT_NONE;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	stage_boss_set_state(object, 0x1000u, ANIMATION_RESTART | 8u);
	bear_charge_check_hit(object);
}

/* Gets up unhurtable, then turns to a player */
void bear_get_up(struct object *object)
{
	stage_boss_shield(object);
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		bear_move(object);
		return;
	}
	bear_face_player(object, 0x603u);
}

/* Waits before its swipe, then swipes */
void bear_attack_wait(struct object *object)
{
	if (--object->bear.wait != 0u)
	{
		bear_move(object);
		return;
	}
	stage_boss_set_state(object, 0x800u, ANIMATION_RESTART | 1u);
	stage_boss_shield(object);
	bear_swipe(object);
}

/* Its swipe's damage on the attack frames */
void bear_swipe(struct object *object)
{
	if (stage_boss_attack_frame(object, 8u, HIT_KNOCK_UP))
	{
		bear_turn_to_player(object);
		return;
	}
	bear_check_hit(object);
}

/* Moves until its animation ends, then turns to a player */
void bear_recover(struct object *object)
{
	stage_boss_move_on_screen(object);
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		bear_face_player(object, 0x601u);
		return;
	}
}

/* Knocked down: lands shaking the screen, maybe bringing boulders down */
void bear_knocked_down(struct object *object)
{
	struct object *ignored_object_2 = NULL;
	uint32_t landed = 0;

	landed = stage_boss_move_on_screen(object);
	if (landed == 0u)
		return;
	if (object->bear.wait == 0u)
	{
		bear_land(object);
		return;
	}
	if (--object->bear.wait != 0u)
	{
		ram.screen_shake_on = 1u;
		ram.screen_shake_kind = 1u;
		if ((int8_t)ram.rank <= 0xC)
		{
			if ((ram.random_number & 0x80u) == 0u)
			{
				bear_land(object);
				return;
			}
			stage_boss_knock_away(object, 0x400u, 0x280u);
			return;
		}
		vector_spawn_child(object, &ignored_object_2, &landed, bear_boulder_child_1);
		if ((int8_t)ram.rank <= 0x14)
		{
			if ((ram.random_number & 0x80u) == 0u)
			{
				bear_land(object);
				return;
			}
			stage_boss_knock_away(object, 0x400u, 0x280u);
			return;
		}
		vector_spawn_child(object, &ignored_object_2, &landed, bear_boulder_child_1);
		if ((ram.random_number & 0x80u) == 0u)
		{
			bear_land(object);
			return;
		}
		stage_boss_knock_away(object, 0x400u, 0x280u);
		return;
	}
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 1u;
	if ((int8_t)ram.rank <= 8)
		return;
	vector_spawn_child(object, &ignored_object_2, &landed, bear_boulder_child_1);
	if ((int8_t)ram.rank > 0xF)
		vector_spawn_child(object, &ignored_object_2, &landed, bear_boulder_child_1);
}

/* Unused: lands the bear, stopping its x speed when it is outside the area it keeps to. */
void unused_bear_land_in_area(struct object *object)
{
	int16_t place_x = 0;

	place_x = object->x;
	if (place_x >= 0x70 || place_x <= 0x140)
	{
		bear_land(object);
		return;
	}
	object->x_speed = 0;
	bear_land(object);
}

/* Its landing after a knock-down: recovers (a longer animation every fourth time), or, beaten, starts
   its change */
void bear_land(struct object *object)
{
	if (object->vitality == 0u)
	{
		stage_boss_set_state(object, 0xDC8u, ANIMATION_RESTART | 6u);
		object->flags = OBJECT_SHOWN;
		object->zoom_x = 0x40u;
		object->zoom_y = 0x40u;
		object->damage = 0u;
		object->attack = HIT_NONE;
		return;
	}
	if (++object->bear.bounces > 3u)
	{
		object->bear.bounces = 0u;
		stage_boss_set_state(object, 0xF00u, ANIMATION_RESTART | 4u);
		return;
	}
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_boss_set_state(object, 0x1200u, ANIMATION_RESTART | 8u);
}

/* Every fourth knock-down's longer animation, then it recovers */
void bear_long_get_up(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) != 0u)
	{
		if ((object->animation_flags & ANIMATION_ENDED) != 0u)
		{
			stage_boss_set_state(object, 0x1200u, ANIMATION_RESTART | 8u);
			return;
		}
	}
}

/* The beaten bear swells and, when its count runs out, changes into a fat goon. */
void bear_change(struct object *object)
{
	struct object *new_child = NULL;
	uint32_t slot_found = 0;
	uint8_t wait = 0, wait_before = 0;

	wait_before = tile_colour_at(TEXT_AT(47, 0));
	put_tile_colour(TEXT_AT(47, 0), wait_before - 1u);
	if (wait_before == 1u)
	{
		object->bear.phase = BEAR_CHANGED;
		object->bear.wait = 0x78u;
		object->kind = KIND_FAT_GOON;
		object->animation = ANIMATION_RESTART | 0x3Bu;
		bear_changed(object);
		return;
	}
	wait = tile_colour_at(TEXT_AT(47, 0));
	if (wait == 0x11u)
	{
		vector_spawn_child(object, &new_child, &slot_found, bear_change_child);
		wait = slot_found ? ~(new_child->z >> 8) : 0u;
	}
	if (wait <= 0x28u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
}

/* Waits as its new self, then blinks out */
void bear_changed(struct object *object)
{
	if (--object->bear.wait == 0u)
	{
		object->bear.phase = BEAR_DEFEATED;
		object->bear.wait = 0x5Au;
		return;
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void bear_defeated(struct object *object)
{
	if (stage_boss_blink_out(object) == 0u)
		return;
	vector_queue_sound_unless_attract(SONG_AREA_CLEAR);
	ram.boss_beaten = 1u;
	ram.step_phase++;
	ram.step_subphase = 1u;
	ram.step_countdown = 0u;
}

/* Moves it on the screen, then decides whether to charge */
void bear_move(struct object *object)
{
	stage_boss_move_on_screen(object);
	object->bear.charged = 0u;
	bear_think(object);
}

/* Charges now and then (more often with more players), unless a lone player is down */
void bear_think(struct object *object)
{
	int16_t bear_x = 0;

	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	if (object->bear.charge_timer < 0x96u - (ram.player_count << 4))
	{
		bear_check_hit(object);
		return;
	}
	object->bear.charge_timer = 0u;
	if (ram.player_count == 1u)
	{
		if (stage_boss_any_player_down())
		{
			bear_check_hit(object);
			return;
		}
	}
	vector_queue_sound(SOUND_BEAR_ROARS);
	bear_x = object->x;
	if (bear_x >= 0x58)
	{
		if (bear_x > 0x162)
			object->attributes = OBJECT_FACES_LEFT;
	}
	else
		object->attributes = 0u;
	stage_boss_set_state(object, 0x900u, ANIMATION_RESTART | 0xBu);
	bear_check_hit(object);
}

/* Its hits: flinches with a flash, is knocked down or beaten */
void bear_check_hit(struct object *object)
{
	struct object *object_2 = NULL;
	uint32_t not_hit = 0, beaten = 0;
	uint8_t flinch_animation = 0;
	uint16_t state_wait = 0;

	stage_boss_move_on_screen(object);
	if (object->bear.charge_timer != 0xFFu)
		object->bear.charge_timer++;
	stage_boss_check_hit(object, bear_beaten_vitality, &object_2, &not_hit, &beaten);
	if (not_hit)
		return;
	if ((object->attributes ^ object_2->attributes) == 0u)
	{
		state_wait = 0xB00u;
		flinch_animation = ANIMATION_RESTART | 3u;
	}
	else
	{
		state_wait = 0xB00u;
		flinch_animation = ANIMATION_RESTART | 2u;
	}
	stage_boss_set_state(object, state_wait, flinch_animation);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(0x27u);
	if (object->vitality == 0u)
	{
		bear_beaten(object);
		return;
	}
	if ((uint8_t)(object->bear.flinch_health - object->vitality) > 0xCu)
	{
		bear_knocked_away(object);
		return;
	}
}

/* Stops the sounds, plays boss_defeated and knocks it away */
void bear_beaten(struct object *object)
{
	vector_queue_sound(SOUND_STOP);
	vector_queue_sound_unless_attract(SONG_BOSS_DEFEATED);
	bear_knocked_away(object);
}

/* Knocked away, shaking the screen */
void bear_knocked_away(struct object *object)
{
	object->bear.flinch_health = object->vitality;
	stage_boss_set_state(object, 0xC02u, ANIMATION_RESTART | 5u);
	ram.screen_shake_on = 1u;
	ram.screen_shake_kind = 1u;
	stage_boss_knock_away(object, 0x500u, 0x380u);
}
