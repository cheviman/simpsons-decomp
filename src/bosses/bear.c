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
	stage_boss_set_gauge(object, bear_gauge_healths, 3);
	switch (object->bear.phase & 0x7F)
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
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_MOES_AND_GORGE_SCENERY;
		object->animation = ANIMATION_RESTART | 17;
		return;
	}
	if (object->bear_part.phase != 0)
	{
		int16_t z_speed = object->z_speed;

		if (object->z < 0)
		{
			object->z = 0;
			z_speed = (int16_t)-z_speed >> 1;
		}
		object->z_speed = z_speed - PIXELS(3) / 8;
		if (object->y <= 118)
			object->flags = OBJECT_FREE;
		return;
	}
	uint8_t parts_phase = ram.object_group_count;
	if (parts_phase == 0)
		return;
	if (parts_phase != 1)
	{
		object->bear_part.phase = parts_phase;
		const struct part_flight *flight_record = &bear_part_flights[object->bear_part.number];
		object->x_speed = flight_record->speed_x;
		HIGH_BYTE(object->y_speed) = flight_record->speed_y;
		HIGH_BYTE(object->z_speed) = flight_record->speed_z;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		return;
	}
	object->z = object->bear_part.rest_height;
	if ((ram.frame_count + object->bear_part.number) & 4)
		object->z += 2;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Puts the boulder in the air: it hurts who it touches while the bear has any life left. */
static void bear_boulder_set_hit(struct object *object)
{
	struct object *bear = parent_of(object);

	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->damage = 4;
	object->attack = HIT_BLOW;
	if (bear->vitality == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->damage = 0;
		object->attack = HIT_NONE;
	}
}

/* A boulder the bear's stomp brings down: falls, bounces and hurts while the bear stands */
void bear_boulder(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->shadow_player = OF_NO_PLAYER;
		object->kind = KIND_BOULDER;
		object->animation = ANIMATION_RESTART | 3;
		object->box_width = 16;
		object->box_depth = 4;
		object->box_height = 16;
		object->box_dz = 16;
		object->x = ((ram.random_number & 0x1F) << 3) + 96;
		object->y = 240 + ram.camera_y;
		object->z = 128;
		return;
	}
	if (object->bear_boulder.landed)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->flags = OBJECT_FREE;
		return;
	}
	int16_t word = object->z_speed;
	if (object->z < 0)
	{
		if (word < -PIXELS(17) / 16)
		{
			vector_queue_sound(SOUND_CRASH);
			object->y_speed = -PIXELS(3) / 2;
		}
		object->z = 0;
		ram.boulder_bounce_speed = -word;
		int16_t rebound_thrice = ram.boulder_bounce_speed + ram.boulder_bounce_speed + ram.boulder_bounce_speed;
		word = rebound_thrice >> 2;
		if (object->y <= (int16_t)(152 + ram.camera_y))
		{
			object->z_speed = 0;
			object->y_speed = 0;
			object->kind = KIND_OBSTACLES;
			object->animation = ANIMATION_RESTART;
			object->bear_boulder.landed++;
			return;
		}
	}
	object->z_speed = word - PIXELS(3) / 8;
	if (!(ram.frame_count & 1))
		bear_boulder_set_hit(object);
	else
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		if (parent_of(object)->vitality <= 72)
		{
			bear_boulder_set_hit(object);
			return;
		}
		object->damage = 1;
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
		object->animation = ANIMATION_RESTART | 17;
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
	object->vitality = 224;
	object->bear.flinch_health = 224;
	object->bear.attack_health = 224;
	object->x += 64;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->attributes = OBJECT_FACES_LEFT;
	object->hit_from_behind = 0x40;
	ram.cage_part_offsets = data_place(bear_part_offsets);
	ram.cage_part_number = 0;
	ram.cage_parts_left = 8;
	bear_put_parts(object, bear_start_child_2);
	ram.cage_parts_left = 10;
	bear_put_parts(object, bear_start_child_3);
	ram.cage_parts_left = 6;
	bear_put_parts(object, bear_start_child_1);
	ram.object_group_count = 0;
	object->bear.phase++;
}

/* Puts in up to 11 cage parts from a child record, each at its offset */
void bear_put_parts(struct object *object, const struct child_object *child_record)
{
	do
	{
		if (ram.cage_part_number >= 11)
			break;
		struct object *part = vector_spawn_child(object, child_record);
		if (part != NULL)
		{
			const struct cage_part_offset *offset = DATA_OF(STAGE_BOSSES_DATA, struct cage_part_offset, ram.cage_part_offsets);

			part->x += offset->dx;
			part->bear_part.rest_x = part->x;
			part->y += offset->dy;
			part->bear_part.rest_y = part->y;
			part->z += offset->dz;
			part->bear_part.rest_height = part->z;
			ram.cage_part_offsets += 3;
			part->enemy_class = -1;
			part->entrance_pending = 0xFF;
			part->bear_part.number = ram.cage_part_number;
			ram.cage_part_number++;
		}
	} while (--ram.cage_parts_left != 0);
}

/* Waits for the stage to let it in, then stirs */
void bear_wait_entrance(struct object *object)
{
	if (ram.stage_scrolls_on)
		return;
	vector_queue_sound(SOUND_FADE_OUT);
	object->enemy_class = ENEMY_CLASS_NONE;
	object->entrance_pending = 0;
	stage_boss_set_state(object, (BEAR_STIR << 8) | 60, ANIMATION_RESTART | 10);
}

/* Shakes its cage, then starts breaking out */
void bear_stir(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		ram.object_group_count = 1;
		stage_boss_set_state(object, (BEAR_BREAK_OUT << 8) | 250, ANIMATION_RESTART | 10);
	}
}

/* Breaks out of its cage: the parts shake, then fly; its tiles are cleared */
void bear_break_out(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		stage_boss_set_state(object, (BEAR_STEP_OUT << 8) | 40, ANIMATION_RESTART);
		object->x_speed = -PIXELS(1);
		object->y_speed = -PIXELS(1);
		return;
	}
	uint8_t wait_left = object->bear.wait;
	if (wait_left == 220)
		ram.boss_arrived = 1;
	if ((int8_t)wait_left > 75)
	{
		ram.object_group_count = 0;
		if (!(wait_left & 0x10))
			ram.object_group_count++;
		return;
	}
	if ((int8_t)wait_left < 75)
		return;
	uint16_t cell_place = floor_cell_under(object);
	uint8_t saved_place_high = cell_place >> 8;
	uint16_t row_start = (saved_place_high << 8) | ((uint8_t)cell_place & tile_colour_at(TEXT_AT(0, 3)));
	fill_bytes(row_start, 0, 256);
	object->flags = OBJECT_SHOWN;
	object->y += 16;
	vector_queue_sound(SOUND_BEAR_BREAKS_OUT);
	ram.object_group_count = 2;
}

/* Steps out with a roar and takes its hit box */
void bear_step_out(struct object *object)
{
	ram.boss_arrived = 0;
	if (object->bear.wait == 38)
		vector_queue_sound(VOICE_BEAR_STEPS_OUT);
	if (--object->bear.wait != 0)
		return;
	stage_boss_set_hit_box(object, bear_box);
	vector_queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, (BEAR_ROAR << 8) | 60, ANIMATION_RESTART | 9);
}

/* Waits out its roar, then turns to a player */
void bear_roar(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	bear_turn_to_player(object);
}

/* Takes state 6 facing the nearest player */
void bear_turn_to_player(struct object *object)
{
	bear_face_player(object, (BEAR_CHOOSE_TARGET << 8) | 16);
}

/* The bear takes the given state facing the nearest player, hurtable; then thinks if it has charged,
   moves if no player is down, else cries. */
void bear_face_player(struct object *object, uint16_t state_wait)
{
	stage_boss_set_hit_box(object, bear_box);
	stage_boss_set_state(object, state_wait, ANIMATION_RESTART | 9);
	set_bear_chase_target(object, vector_choose_nearest_player(object));
	stage_boss_unshield(object);
	if (object->bear.charged)
	{
		bear_think(object);
		return;
	}
	if (!stage_boss_any_player_down())
	{
		bear_move(object);
		return;
	}
	object->bear.charged++;
	vector_queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, (BEAR_ROAR << 8) | 60, ANIMATION_RESTART | 10);
	bear_check_hit(object);
}

/* Picks its target, at random or the nearest player, and walks */
void bear_choose_target(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	uint8_t roll = ram.random_number;
	struct object *chosen_target;
	if (!(roll & 8))
	{
		chosen_target = OBJECT_NUMBER((roll & 3) * 2);
		if (chosen_target->flags == OBJECT_FREE)
			chosen_target = vector_choose_nearest_player(object);
	}
	else
		chosen_target = vector_choose_nearest_player(object);
	set_bear_chase_target(object, chosen_target);
	stage_boss_set_state(object, BEAR_WALK << 8, ANIMATION_RESTART);
	bear_move(object);
}

/* A step of the bear: shakes the screen and at random, more often the higher the rank, brings down
   boulders. */
static void bear_stomp(struct object *object)
{
	ram.screen_shake_on = 1;
	ram.screen_shake_kind = 2;
	vector_queue_sound(SOUND_BEAR_WALKS);
	uint16_t boulder_roll = (uint8_t)(ram.rank << 3) * ram.random_number;
	if (boulder_roll >= 0x3000)
	{
		const struct child_object *boulder_record = bear_boulder_child_1;

		if ((int8_t)object->vitality < 32 && !(ram.random_number & 3))
			boulder_record = bear_boulder_child_2;
		vector_spawn_child(object, boulder_record);
	}
}

/* Walks the bear to its target, turning to it every 8 frames. */
static void bear_walk_to_target(struct object *object)
{
	struct object *target = bear_chase_target_of(object);

	if (ram.frame_count & 7)
	{
		uint8_t direction = vector_direction_to_offset(object, target, ram.players_playing >> 4);

		stage_boss_walk_by_rank(object, bear_walk_speeds, direction);
		bear_move(object);
		return;
	}
	bool facing = (object->attributes & OBJECT_FACES_LEFT) != 0;
	if ((int16_t)target->x <= (int16_t)object->x)
	{
		if (!facing)
		{
			object->attributes |= OBJECT_FACES_LEFT;
			object->animation_flags |= ANIMATION_DRAW_NOW;
		}
		stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, -38));
		bear_move(object);
		return;
	}
	if (facing)
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	stage_boss_walk_by_rank(object, bear_walk_speeds, vector_direction_to_offset(object, target, 38));
	bear_move(object);
}

/* Walks at its target, shaking the screen and dropping boulders, and swipes at a player in reach */
void bear_walk(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
		bear_stomp(object);
	ram.reach_x = 48;
	ram.reach_y = 8;
	if (!stage_boss_find_near_player(object))
	{
		bear_walk_to_target(object);
		return;
	}
	vector_queue_sound(SOUND_SWING);
	object->box_width = 40;
	object->box_dx = -6;
	stage_boss_face_nearest_player(object);
	if (ram.player_count != 1)
	{
		if (stage_boss_any_player_off_floor())
		{
			stage_boss_set_state(object, BEAR_SWIPE << 8, ANIMATION_RESTART | 1);
			stage_boss_shield(object);
			bear_swipe(object);
			return;
		}
	}
	if ((uint8_t)(object->bear.attack_health - object->vitality) > 16)
	{
		object->bear.attack_health = object->vitality;
		stage_boss_set_state(object, (BEAR_ATTACK_WAIT << 8) | 1, ANIMATION_RESTART | 10);
	}
	else
	{
		uint16_t state_wait = (BEAR_ATTACK_WAIT << 8) | bear_attack_delays_by_players[ram.player_count - 1];

		stage_boss_set_state(object, state_wait, ANIMATION_RESTART | 10);
	}
	bear_move(object);
}

/* After its wind-up, charges across the screen */
void bear_start_charge(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		bear_charge_check_hit(object);
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	stage_boss_set_state(object, BEAR_CHARGE << 8, ANIMATION_RESTART | 12);
	uint16_t charge_speed = bear_charge_speeds_by_rank[ram.rank / 4];
	uint8_t speed_low = charge_speed;
	uint8_t speed_high = charge_speed >> 8;
	if (object->attributes & OBJECT_FACES_LEFT)
	{
		uint16_t reversed_speed = -charge_speed;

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
	if (stage_boss_check_hit(object, bear_beaten_vitality))
	{
		if (object->vitality == 0)
		{
			bear_beaten(object);
			return;
		}
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		vector_palette_request(39);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	}
	stage_boss_move_on_screen(object);
}

/* Hurts while it charges; stops into a pose, then gets up */
void bear_charge(struct object *object)
{
	object->damage = 8;
	object->attack = HIT_KNOCK_DOWN;
	if (object->x_speed == 0)
	{
		object->damage = 0;
		object->attack = HIT_NONE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		stage_boss_set_state(object, BEAR_GET_UP << 8, ANIMATION_RESTART | 8);
	}
	bear_charge_check_hit(object);
}

/* Gets up unhurtable, then turns to a player */
void bear_get_up(struct object *object)
{
	stage_boss_shield(object);
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		bear_move(object);
		return;
	}
	bear_face_player(object, (BEAR_CHOOSE_TARGET << 8) | 3);
}

/* Waits before its swipe, then swipes */
void bear_attack_wait(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	stage_boss_set_state(object, BEAR_SWIPE << 8, ANIMATION_RESTART | 1);
	stage_boss_shield(object);
	bear_swipe(object);
}

/* Its swipe's damage on the attack frames */
void bear_swipe(struct object *object)
{
	if (stage_boss_attack_frame(object, 8, HIT_KNOCK_UP))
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
	if (object->animation_flags & ANIMATION_ENDED)
		bear_face_player(object, (BEAR_CHOOSE_TARGET << 8) | 1);
}

/* Knocked down: lands shaking the screen, maybe bringing boulders down */
void bear_knocked_down(struct object *object)
{
	if (!stage_boss_move_on_screen(object))
		return;
	if (object->bear.wait == 0)
	{
		bear_land(object);
		return;
	}
	if (--object->bear.wait != 0)
	{
		ram.screen_shake_on = 1;
		ram.screen_shake_kind = 1;
		if ((int8_t)ram.rank > 12)
		{
			vector_spawn_child(object, bear_boulder_child_1);
			if ((int8_t)ram.rank > 20)
				vector_spawn_child(object, bear_boulder_child_1);
		}
		if (!(ram.random_number & 0x80))
		{
			bear_land(object);
			return;
		}
		stage_boss_knock_away(object, PIXELS(4), PIXELS(5) / 2);
		return;
	}
	ram.screen_shake_on = 1;
	ram.screen_shake_kind = 1;
	if ((int8_t)ram.rank <= 8)
		return;
	vector_spawn_child(object, bear_boulder_child_1);
	if ((int8_t)ram.rank > 15)
		vector_spawn_child(object, bear_boulder_child_1);
}

/* Unused: lands the bear, stopping its x speed when it is outside the area it keeps to. */
void unused_bear_land_in_area(struct object *object)
{
	int16_t place_x = object->x;

	if (place_x < 112 && place_x > 320)
		object->x_speed = 0;
	bear_land(object);
}

/* Its landing after a knock-down: recovers (a longer animation every fourth time), or, beaten, starts
   its change */
void bear_land(struct object *object)
{
	if (object->vitality == 0)
	{
		stage_boss_set_state(object, (BEAR_CHANGE << 8) | 200, ANIMATION_RESTART | 6);
		object->flags = OBJECT_SHOWN;
		object->zoom_x = NORMAL_SIZE;
		object->zoom_y = NORMAL_SIZE;
		object->damage = 0;
		object->attack = HIT_NONE;
		return;
	}
	if (++object->bear.bounces > 3)
	{
		object->bear.bounces = 0;
		stage_boss_set_state(object, BEAR_LONG_GET_UP << 8, ANIMATION_RESTART | 4);
		return;
	}
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_boss_set_state(object, BEAR_RECOVER_2 << 8, ANIMATION_RESTART | 8);
}

/* Every fourth knock-down's longer animation, then it recovers */
void bear_long_get_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			stage_boss_set_state(object, BEAR_RECOVER_2 << 8, ANIMATION_RESTART | 8);
	}
}

/* The beaten bear swells and, when its count runs out, changes into a fat goon. */
void bear_change(struct object *object)
{
	uint8_t wait_before = tile_colour_at(TEXT_AT(47, 0));

	put_tile_colour(TEXT_AT(47, 0), wait_before - 1);
	if (wait_before == 1)
	{
		object->bear.phase = BEAR_CHANGED;
		object->bear.wait = 120;
		object->kind = KIND_FAT_GOON;
		object->animation = ANIMATION_RESTART | 59;
		bear_changed(object);
		return;
	}
	uint8_t wait = tile_colour_at(TEXT_AT(47, 0));
	if (wait == 17)
	{
		struct object *new_child = vector_spawn_child(object, bear_change_child);

		wait = new_child != NULL ? ~(new_child->z >> 8) : 0;
	}
	if (wait <= 40)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
}

/* Waits as its new self, then blinks out */
void bear_changed(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		object->bear.phase = BEAR_DEFEATED;
		object->bear.wait = 90;
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void bear_defeated(struct object *object)
{
	if (!stage_boss_blink_out(object))
		return;
	vector_queue_sound_unless_attract(SONG_AREA_CLEAR);
	stage_boss_is_beaten();
}

/* Moves it on the screen, then decides whether to charge */
void bear_move(struct object *object)
{
	stage_boss_move_on_screen(object);
	object->bear.charged = 0;
	bear_think(object);
}

/* Charges now and then (more often with more players), unless a lone player is down */
void bear_think(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	if (object->bear.charge_timer < 150 - (ram.player_count << 4))
	{
		bear_check_hit(object);
		return;
	}
	object->bear.charge_timer = 0;
	if (ram.player_count == 1)
	{
		if (stage_boss_any_player_down())
		{
			bear_check_hit(object);
			return;
		}
	}
	vector_queue_sound(SOUND_BEAR_ROARS);
	int16_t bear_x = object->x;
	if (bear_x >= 88)
	{
		if (bear_x > 354)
			object->attributes = OBJECT_FACES_LEFT;
	}
	else
		object->attributes = 0;
	stage_boss_set_state(object, BEAR_START_CHARGE << 8, ANIMATION_RESTART | 11);
	bear_check_hit(object);
}

/* Its hits: flinches with a flash, is knocked down or beaten */
void bear_check_hit(struct object *object)
{
	stage_boss_move_on_screen(object);
	if (object->bear.charge_timer != 255)
		object->bear.charge_timer++;
	if (!stage_boss_check_hit(object, bear_beaten_vitality))
		return;
	uint8_t flinch_animation;
	if ((object->attributes ^ hitter_of(object)->attributes) == 0)
		flinch_animation = ANIMATION_RESTART | 3;
	else
		flinch_animation = ANIMATION_RESTART | 2;
	stage_boss_set_state(object, BEAR_RECOVER << 8, flinch_animation);
	ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
	vector_palette_request(39);
	if (object->vitality == 0)
	{
		bear_beaten(object);
		return;
	}
	if ((uint8_t)(object->bear.flinch_health - object->vitality) > 12)
		bear_knocked_away(object);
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
	stage_boss_set_state(object, (BEAR_KNOCKED_DOWN << 8) | 2, ANIMATION_RESTART | 5);
	ram.screen_shake_on = 1;
	ram.screen_shake_kind = 1;
	stage_boss_knock_away(object, PIXELS(5), PIXELS(7) / 2);
}
