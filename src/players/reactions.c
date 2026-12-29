/**
 *    Name:        players/reactions.c
 *    Description: what touches a player each frame: pickups, weapons, blows by their strength, another player's team-up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Every state's end: counts the blinking down after joining, takes what touched the player by its
   strength (a pickup, a weapon, a blow, or another player's offer of a team move, which teams the two up
   by their characters), and moves it. */
void player_take_touches(uint16_t kind, struct object *player)
{
	uint8_t balloon_kind = 0, box_width = 0, effect_state = 0, hit_kind = 0, move = 0;
	uint16_t facing = 0, team_move = 0, team_sound = 0;
	struct object *other = NULL, *partner = NULL, *team_member = NULL;
	struct player_values *player_vars = NULL;
	struct object *saved_team_member = NULL;
	uint8_t blink_frames = 0, hit = 0;
	uint16_t team_move_record = 0, sound = 0, first_object_address = 0, first_object_offset = 0, first_direction_address = 0, second_object_offset = 0, second_direction_address = 0, second_x = 0, hit_offset = 0;

	if (player->player.blink_frames != 0u)
	{
		blink_frames = player->player.blink_frames;
		player->player.blink_frames = blink_frames - 1u;
		if (blink_frames == 1u)
		{
			player->flags = 0xC0u;
			player_vars = PLAYER_VALUES(ram.running_player_values);
			player_vars->entry_status = 2u;
			effect_state = 0xDu;
			player_start_effect(kind, player, effect_state);
			player_check_motion(player);
			return;
		}
		player_blink(player);
		player_check_motion(player);
		return;
	}
	if ((player->flags & 0x20u) == 0u)
	{
		player_check_motion(player);
		return;
	}
	hit = player->hit;
	hit_kind = hit;
	if (hit == 0u)
	{
		player_check_motion(player);
		return;
	}
	if ((int8_t)hit_kind < -0x10)
	{
		if ((int8_t)hit_kind > -0x7D)
		{
			player_check_motion(player);
			return;
		}
		other = OBJECT(player->hit_by);
		if (other->player.blink_frames != 0u || (int8_t)player->player.teamed < 0 || (int8_t)other->player.teamed < 0)
		{
			player_check_motion(player);
			return;
		}
		player->player.heavy_object_presses = 0u;
		if ((uint8_t)(other->hit + 0x80u) != player->kind)
		{
			player_check_motion(player);
			return;
		}
		box_width = team_move_box_widths[(int8_t)(player->player.team_move_number)];
		player->box_width = box_width;
		other->box_width = box_width;
		player_stop(player);
		other->x_speed = 0;
		other->y_speed = 0;
		other->z_speed = 0;
		player->damage = 0u;
		player->attack = 0u;
		other->damage = 0u;
		other->attack = 0u;
		player->player.partner = ADDRESS(other);
		other->player.partner = ADDRESS(player);
		team_move_record = team_moves_by_characters_ADDRESS + (uint8_t)(((((((uint32_t)player->kind << 1) << 1) + other->kind) << 1) << 1) << 1);
		team_move = team_move_record + 1u;
		move = TEAM_MOVE(team_move_record)->move;
		player->player.team_move_number = move;
		other->player.team_move_number = move;
		player->player.teamed = 0xFFu;
		other->player.teamed = 0xFFu;
		player->player.hold_presses = 0xFFu;
		other->player.hold_presses = 0xFFu;
		sound = TEAM_MOVE(team_move - 0x1u)->sound;
		team_sound = sound;
		vector_queue_sound(team_sound);
		first_object_address = team_move;
		first_object_offset = (uint32_t)TEAM_MOVE(first_object_address - 0x1u)->first_object << 2;
		team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + first_object_offset);
		first_direction_address = first_object_address + 1u;
		team_move = first_direction_address + 1u;
		team_member->target_direction = TEAM_MOVE(first_direction_address - 0x2u)->direction;
		team_member->animation = player->player.team_move_number - 0x20u;
		team_member->parameter = 0x30u;
		saved_team_member = team_member;
		second_object_offset = (uint32_t)TEAM_MOVE(team_move - 0x3u)->second_object << 2;
		team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + second_object_offset);
		second_direction_address = team_move - 1u;
		facing = second_direction_address;
		team_member->target_direction = TEAM_MOVE(second_direction_address - 0x2u)->direction - 1u;
		team_member->flags = 4u;
		team_member->parameter = 0x39u;
		balloon_kind = 3u;
		player_show_balloon(facing, player, balloon_kind);
		second_x = team_member->x;
		team_member = saved_team_member;
		facing += 4u;
		if ((int16_t)second_x < (int16_t)team_member->x)
			facing++;
		team_member->attributes = (team_member->attributes & 0xBFu) | SECOND_OBJECT_FACING(facing);
		partner = OBJECT(player->player.partner);
		player_team_follow(partner, player);
		player_check_motion(player);
		return;
	}
	if ((int8_t)hit_kind >= 0x10)
	{
		player_check_motion(player);
		return;
	}
	hit_offset = (int8_t)((uint32_t)hit_kind << 1);
	switch ((int16_t)hit_offset)
	{
	case 0:
	case 22:
	case 24:
	case 30:
	case -32:
	case -30:
	case -28:
	case -26:
	case -6:
	case -4:
	case -2:
		player_check_motion(player);
		return;
	case 2:
		player_take_blow(player);
		return;
	case 4:
		player_take_heavy_blow(player);
		return;
	case 6:
		player_get_grabbed(player);
		return;
	case 8:
		player_take_stun_blow(player);
		return;
	case 10:
		player_take_stun_blow_2(kind, player);
		return;
	case 12:
		player_take_knockaway_blow(player);
		return;
	case 14:
		player_squash(player);
		return;
	case 16:
		player_take_fling_blow(player);
		return;
	case 18:
		player_take_knockdown_blow(player);
		return;
	case 20:
		player_knock_up(player);
		return;
	case 26:
		player_take_pose_blow(player);
		return;
	case 28:
		player_bounce_away(player);
		return;
	case -24:
	case -22:
		player_pick_up_item(player);
		return;
	case -20:
	case -18:
	case -16:
		player_pick_up_weapon(player);
		return;
	case -14:
	case -12:
	case -10:
	case -8:
		player_eat_food(player);
		return;
	}
}

/* A blow of strength 0C on the floor: holds the animation the hitter left in its field 44 for 32 frames
   (state 2A). */
void player_take_pose_blow(struct object *player)
{
	uint8_t animation = 0;
	uint16_t command = 0;
	uint8_t pose_animation = 0;
	uint16_t z = 0;

	z = player->z;
	if ((int16_t)player->floor_z < (int16_t)z)
	{
		player_check_motion(player);
		return;
	}
	pose_animation = player->player.pose_animation;
	animation = pose_animation;
	if (pose_animation == 0u)
	{
		player_check_motion(player);
		return;
	}
	player->animation = animation;
	if (animation == 0x97u)
	{
		command = 0x3F28u;
		player_play_voice(player, command);
	}
	player->player.player_state = 0x2Au;
	player->player.state_timer = 0x20u;
	player->x_speed = 0;
	player->y_speed = 0;
	player_hurt_end(player);
}

/* Attack pressed on an item of strength F4 or F5: picks it up. */
void player_pick_up_item(struct object *player)
{
	struct object *held_object = NULL, *picked_up = NULL;
	struct object *saved_player = NULL;
	struct object *held = NULL;

	if ((player->player.controls_pressed & BUTTON_ATTACK) == 0u || player->player.held != 0u || (int8_t)player->player.teamed < 0)
	{
		player_check_motion(player);
		return;
	}
	picked_up = OBJECT(player->hit_by);
	if (picked_up->state == 2u)
	{
		player_check_motion(player);
		return;
	}
	saved_player = player;
	player->player.status &= ~1u;
	if ((int8_t)player->player.teamed >= 0)
	{
		player->flags = 0x80u;
		player->player.player_state = 0x1Du;
		player->animation = 0xBEu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= 0xBFu;
	player_stop(player);
	player = saved_player;
	held = OBJECT(player->player.held);
	held_object = held;
	if (ADDRESS(held) == 0u || (uint8_t)(player->player.held >> 8u) == 0u)
	{
		player_check_motion(player);
		return;
	}
	held_object->x_speed = 0;
	held_object->y_speed = 0;
	held_object->z_speed = 0;
	player_check_motion(player);
}

/* Attack pressed on a weapon (strength F6-F8): takes it as weapon kind 6, 7 or 8 with 20 uses. */
void player_pick_up_weapon(struct object *player)
{
	struct object *held_object = NULL, *picked_up = NULL;
	struct object *saved_player = NULL;
	struct object *held = NULL;

	if ((player->player.controls_pressed & 0x10u) == 0u || player->player.held != 0u || (int8_t)player->player.teamed < 0)
	{
		player_check_motion(player);
		return;
	}
	picked_up = OBJECT(player->hit_by);
	if (picked_up->state == 2u)
	{
		player_check_motion(player);
		return;
	}
	AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFFu) | 0x1400u;
	player->player.held = (uint8_t)(player->hit + 0x10u);
	saved_player = player;
	player->player.status &= ~1u;
	if ((int8_t)player->player.teamed >= 0)
	{
		player->flags = 0x80u;
		player->player.player_state = 0x1Du;
		player->animation = 0xBEu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= 0xBFu;
	player_stop(player);
	player = saved_player;
	held = OBJECT(player->player.held);
	held_object = held;
	if (ADDRESS(held) == 0u || (uint8_t)(player->player.held >> 8u) == 0u)
	{
		player_check_motion(player);
		return;
	}
	held_object->x_speed = 0;
	held_object->y_speed = 0;
	held_object->z_speed = 0;
	player_check_motion(player);
}

/* Food (strength F9-FC): its life goes up by pickup_vitality (at most 28), to the partner with less life
   when teamed, with its voice and a balloon; it picks it up (state 1D). */
void player_eat_food(struct object *player)
{
	uint8_t balloon_kind = 0, vitality = 0, vitality_2 = 0;
	uint16_t command = 0;
	struct object *held_object = NULL, *partner = NULL, *picked_up = NULL;
	uint8_t food_kind = 0;
	struct object *saved_player = NULL;
	struct object *held = NULL;

	picked_up = OBJECT(player->hit_by);
	if (picked_up->state == 2u)
	{
		player_check_motion(player);
		return;
	}
	saved_player = player;
	food_kind = player->hit;
	if ((int8_t)player->player.teamed < 0)
	{
		partner = OBJECT(player->player.partner);
		partner->x_speed = 0;
		partner->y_speed = 0;
		partner->z_speed = 0;
		vitality = player->vitality;
		if (partner->vitality <= vitality && (partner->vitality < vitality || (int8_t)ram.random_number < 0))
			player = partner;
	}
	command = 0x3F0Cu;
	player_play_voice(player, command);
	balloon_kind = 1u;
	player_show_balloon(ADDRESS(picked_up), player, balloon_kind);
	vitality_2 = player->vitality + pickup_vitality[(int8_t)((uint8_t)(food_kind + 7u))];
	if (vitality_2 > 0x28u)
		vitality_2 = 0x28u;
	player->vitality = vitality_2;
	player->player.status &= ~1u;
	if ((int8_t)player->player.teamed >= 0)
	{
		player->flags = 0x80u;
		player->player.player_state = 0x1Du;
		player->animation = 0xBEu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= 0xBFu;
	player_stop(player);
	player = saved_player;
	held = OBJECT(player->player.held);
	held_object = held;
	if (ADDRESS(held) == 0u || (uint8_t)(player->player.held >> 8u) == 0u)
	{
		player_check_motion(player);
		return;
	}
	held_object->x_speed = 0;
	held_object->y_speed = 0;
	held_object->z_speed = 0;
	player_check_motion(player);
}

/* A blow of strength 07: flung toward the back of the stage (state 0F, animation DB). */
void player_take_fling_blow(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;

	player_set_in_air(player);
	state_and_time = 0xF40u;
	animation = 0xDBu;
	player_hurt(state_and_time, player, animation);
}

/* A normal blow (strength 00): reels from the front or behind, falls at the third in a row, is squashed
   by a third stomp from above; in the air it is knocked up, with no life left knocked down. */
void player_take_blow(struct object *player)
{
	uint8_t animation = 0;
	uint16_t player_z = 0, state_and_time = 0;
	struct object *object = NULL;
	uint16_t player_z_2 = 0;
	uint16_t z_above = 0;

	player_z = player->z;
	if ((int16_t)player->floor_z < (int16_t)player_z)
	{
		player_knock_up(player);
		return;
	}
	player->z_speed = 0;
	if (player->vitality == 0u)
	{
		player_take_knockaway_blow(player);
		return;
	}
	object = OBJECT(player->hit_by);
	player->player.blows_taken++;
	player_z_2 = player_z;
	z_above = player_z_2 + 0x10u;
	if ((int16_t)z_above < (int16_t)object->z && object->z_speed < 0)
	{
		player->z = player->floor_z;
		if ((int8_t)player->player.blows_taken < 3)
		{
			state_and_time = 0x1600u;
			animation = 0xD5u;
			player_hurt_stop(state_and_time, player, animation);
			return;
		}
		player->player.blows_taken = 0u;
		player_squash(player);
		return;
	}
	if (((object->attributes ^ player->attributes) & 0x40u) != 0u)
	{
		if ((int8_t)player->player.blows_taken < 3)
		{
			state_and_time = 0x1E00u;
			animation = 0xD1u;
			player_hurt_stop(state_and_time, player, animation);
			return;
		}
		player->player.blows_taken = 0u;
		state_and_time = 0x1500u;
		animation = 0xD4u;
		player_hurt_stop(state_and_time, player, animation);
		return;
	}
	if ((int8_t)player->player.blows_taken >= 3)
	{
		player_take_knockdown_blow(player);
		return;
	}
	if ((player->x & 2u) != 0u)
	{
		state_and_time = 0x1E00u;
		animation = 0xD2u;
		player_hurt_stop(state_and_time, player, animation);
		return;
	}
	state_and_time = 0x1600u;
	animation = 0xD5u;
	player_hurt_stop(state_and_time, player, animation);
}

/* A blow of strength 06, or a third stomp from above: squashed flat (state 11, animation D0), with its
   voice. */
void player_squash(struct object *player)
{
	uint8_t animation = 0;
	uint16_t command = 0, state_and_time = 0;

	command = 0x3F00u;
	player_play_voice(player, command);
	player->z_speed = -0x600;
	state_and_time = 0x1100u;
	animation = 0xD0u;
	player_hurt_stop(state_and_time, player, animation);
}

/* Knocked up into the air the way its hitter faces, turned to it (state 18, animation D7); with no life
   left bounced away instead. */
void player_knock_up(struct object *player)
{
	uint8_t animation = 0, attributes = 0, attributes_2 = 0;
	uint16_t state_and_time = 0, x_speed = 0;

	if (player->vitality == 0u)
	{
		player_bounce_away(player);
		return;
	}
	player->y_speed = 0;
	player_set_in_air(player);
	attributes = OBJECT(player->hit_by)->attributes;
	player->z_speed = 0x680;
	x_speed = 0x1C0u;
	attributes_2 = 0x40u;
	if ((attributes & 0x40u) != 0u)
	{
		x_speed = 0xFE40u;
		attributes_2 = 0u;
	}
	player->x_speed = x_speed;
	player->attributes = attributes_2;
	state_and_time = 0x1800u;
	animation = 0xD7u;
	player_hurt(state_and_time, player, animation);
}

/* A blow of strength 08: knocked flying a short way (8 frames), or far with no life left. */
void player_take_knockdown_blow(struct object *player)
{
	uint16_t state_and_time = 0;

	if (player->vitality != 0u)
	{
		state_and_time = 0x1408u;
		player->player.blows_taken = 0u;
		player_knock_flying(state_and_time, player);
		return;
	}
	player_take_knockaway_blow(player);
}

/* A blow of strength 05: knocked flying (state 14 for 32 frames). */
void player_take_knockaway_blow(struct object *player)
{
	uint16_t state_and_time = 0;

	state_and_time = 0x1420u;
	player_knock_flying(state_and_time, player);
}

/* Knocks the player flying the way its hitter faces (x speed 0400), turned to it, in the state Y gives
   (14, animation D3). */
void player_knock_flying(uint16_t state_and_time, struct object *player)
{
	uint8_t animation = 0, attributes = 0;
	uint16_t x_speed = 0;

	player->player.status |= 0x80u;
	x_speed = 0x400u;
	attributes = 0u;
	if ((OBJECT(player->hit_by)->attributes & 0x40u) != 0u)
	{
		x_speed = 0xFC00u;
		attributes = 0x40u;
	}
	player->x_speed = x_speed;
	player->attributes = attributes;
	player->z_fraction = 0u;
	player->z_speed = 0;
	animation = 0xD3u;
	player_hurt_stop_y(state_and_time, player, animation);
}

/* A blow of strength 01: in the air knocked up; on the floor knocked flying or bounced away, by chance. */
void player_take_heavy_blow(struct object *player)
{
	if ((int16_t)player->floor_z < (int16_t)player->z)
	{
		player_knock_up(player);
		return;
	}
	player->z_speed = 0;
	if ((player->x & 2u) != 0u)
	{
		player_take_knockaway_blow(player);
		return;
	}
	player_bounce_away(player);
}

/* Bounced away up and back the way its hitter faces (state 19, animation D2), to turn round after. */
void player_bounce_away(struct object *player)
{
	uint8_t animation = 0, speed_high = 0, speed_low = 0;
	uint16_t state_and_time = 0;

	player_set_in_air(player);
	if ((OBJECT(player->hit_by)->attributes & 0x40u) != 0u)
	{
		player->attributes = 0x40u;
		speed_low = 0u;
		player->x_speed = (player->x_speed & 0xFFu) | 0xFC00u;
		speed_high = 4u;
	}
	else
	{
		player->attributes = 0u;
		speed_high = 4u;
		speed_low = 0u;
		player->x_speed = 0x400;
	}
	player->z_speed = ((uint32_t)speed_high << 8) | speed_low;
	player->y_speed = 0;
	state_and_time = 0x1900u;
	player->player.status |= 0x80u;
	animation = 0xD2u;
	player_hurt(state_and_time, player, animation);
}

/* Grabbed by an enemy (strength 02): held (state 1C, animation BF), with a blinking balloon the first 5
   times in its record. */
void player_get_grabbed(struct object *player)
{
	uint8_t animation = 0, effect_state = 0, grab_animation = 0;
	uint16_t state_and_time = 0;
	struct object *holder = NULL;
	struct player_values *player_vars = NULL;

	holder = OBJECT(player->player.holder);
	holder->grabber.squeeze_step = 1u;
	player_vars = PLAYER_VALUES(ram.running_player_values);
	if ((int8_t)player_vars->grab_hints < 5)
	{
		player_vars->grab_hints++;
		effect_state = 5u;
		player_start_effect(ADDRESS(player_vars), player, effect_state);
	}
	grab_animation = 0xBFu;
	state_and_time = 0x1C01u;
	if (player->vitality != 4u)
	{
		animation = grab_animation;
		player_set_hurt_stopped(state_and_time, player, animation);
		return;
	}
	state_and_time = 0x1C3Cu;
	animation = grab_animation;
	player_set_hurt_stopped(state_and_time, player, animation);
}

/* A blow of strength 03: sound 5E, its voice, stunned for 60 frames (state 1B, animation D9). */
void player_take_stun_blow(struct object *player)
{
	uint8_t animation = 0;
	uint16_t command = 0, state_and_time = 0;

	command = 0x5E00u;
	vector_queue_sound(command);
	command = 0x3F28u;
	player_play_voice(player, command);
	state_and_time = 0x1B3Cu;
	animation = 0xD9u;
	player_set_hurt_state(state_and_time, player, animation);
}

/* A blow of strength 04: sound 5E, balloon 0, its voice, stunned for 60 frames (state 1A, animation D8). */
void player_take_stun_blow_2(uint16_t kind, struct object *player)
{
	uint8_t animation = 0, balloon_kind = 0;
	uint16_t command = 0, state_and_time = 0;

	command = 0x5E00u;
	vector_queue_sound(command);
	balloon_kind = 0u;
	player_show_balloon(kind, player, balloon_kind);
	command = 0x3F04u;
	player_play_voice(player, command);
	state_and_time = 0x1A3Cu;
	animation = 0xD8u;
	player_set_hurt_state(state_and_time, player, animation);
}

/* Takes the player's flags back to visible and in the air only, then 03960A. */
void player_set_hurt_state(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->flags &= 0x88u;
	player_set_hurt_stopped(state_and_time, player, animation);
}

/* Sets the reaction's state and timer (Y) and animation (B), stopped, then flashes its palette and drops
   what it holds. */
void player_set_hurt_stopped(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->player.player_state = (uint8_t)(state_and_time >> 8u);
	player->player.state_timer = (uint8_t)state_and_time;
	player->animation = animation;
	player_stop(player);
	player_hurt_flash(player);
}

/* Stops the player's x and y speeds and sets the reaction (039618). */
void player_hurt_stop(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->x_speed = 0;
	player_hurt_stop_y(state_and_time, player, animation);
}

/* Stops the player's y speed and sets the reaction (03961B). */
void player_hurt_stop_y(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->y_speed = 0;
	player_hurt(state_and_time, player, animation);
}

/* Sets the reaction's state and timer (Y) and animation (B), with its hurt voice and a spark, its
   palette's flash, and drops what it holds. */
void player_hurt(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->flags &= 0x88u;
	player->player.player_state = (uint8_t)(state_and_time >> 8u);
	player->player.state_timer = (uint8_t)state_and_time;
	player->animation = animation;
	player_hurt_voice(player);
	player_hurt_flash(player);
}

/* Flashes the player's palette, then 03962F. */
void player_hurt_flash(struct object *player)
{
	player_flash_palette(0u, player);
	player_hurt_end(player);
}

/* Its hit off, drops what it holds and undoes a team-up it is in. */
void player_hurt_end(struct object *player)
{
	struct object *held = NULL;
	struct object *held_2 = NULL;

	player->damage = 0u;
	player->attack = 0u;
	player->player.state_frames = 1u;
	player->player.heavy_object_presses = 0u;
	held_2 = OBJECT(player->player.held);
	held = held_2;
	if (ADDRESS(held_2) == 0u)
	{
		player_break_team(player);
		return;
	}
	player_drop_held(held, player);
}

/* Drops the object it carries (its step 06, stopped) unless it is a heavy object (strength FE), and its
   box back to its body. */
void player_drop_held(struct object *held, struct object *player)
{
	if ((uint8_t)(player->player.held >> 8u) == 0u)
	{
		player_break_team(player);
		return;
	}
	player->player.held = 0u;
	if (held->attack != 0xFEu)
	{
		held->x_speed = 0;
		held->y_speed = 0;
		held->state = 6u;
	}
	player_reset_box(player);
	player_check_motion(player);
}

/* A teamed player hit: the team-up is undone, the partner takes the same reaction (or stands, when this
   one was grabbed) and loses as much life. */
void player_break_team(struct object *player)
{
	uint32_t no_crash = 0, blocked_ahead = 0;
	uint8_t life_lost = 0, state_value = 0, teamed = 0, timer_value = 0, vitality = 0;
	struct object *object = NULL, *partner = NULL;
	struct object *saved_player = NULL, *saved_partner = NULL;
	uint8_t last_life = 0, life_now = 0, vitality_2 = 0, lost_life = 0;
	uint16_t state_and_timer = 0;
	uint32_t player_state_halfword = 0, player_state_halfword_2 = 0;

	teamed = player->player.teamed;
	player->player.teamed = 0u;
	if ((int8_t)teamed >= 0)
	{
		player_check_motion(player);
		return;
	}
	partner = OBJECT(player->player.partner);
	player_team_release(partner, player);
	state_and_timer = (((uint32_t)player->player.player_state << 8u) | player->player.state_timer);
	timer_value = (uint8_t)state_and_timer;
	state_value = (uint8_t)(state_and_timer >> 8);
	if (state_value != 0x1Cu)
	{
		player_state_halfword = ((uint32_t)state_value << 8) | (timer_value & 0xFFu);
		partner->player.player_state = (uint8_t)(player_state_halfword >> 8u);
		partner->player.state_timer = (uint8_t)player_state_halfword;
		partner->animation = player->animation;
	}
	else
	{
		partner->animation = 0x80u;
		player_state_halfword_2 = timer_value & 0xFFu;
		partner->player.player_state = (uint8_t)(player_state_halfword_2 >> 8u);
		partner->player.state_timer = (uint8_t)player_state_halfword_2;
	}
	partner->flags = player->flags;
	player_team_follow(partner, player);
	saved_player = player;
	saved_partner = partner;
	player = partner;
	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	object = saved_partner;
	player = saved_player;
	last_life = player->player.last_life;
	life_now = player->vitality;
	life_lost = life_now - last_life;
	if (life_now == last_life)
	{
		player_check_motion(player);
		return;
	}
	vitality_2 = object->vitality;
	lost_life = life_lost;
	vitality = lost_life + vitality_2;
	if (lost_life <= (uint8_t)(lost_life + vitality_2))
		vitality = 0u;
	object->vitality = vitality;
	player_check_motion(player);
}
