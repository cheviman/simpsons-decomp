/**
 *    Name:        players/reactions.c
 *    Description: what touches a player each frame: pickups, weapons, blows by their strength, another player's team-up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Every state's end: counts the blinking down after joining, takes what touched the player by its
   strength (a pickup, a weapon, a blow, or another player's offer of a team move, which teams the two up
   by their characters), and moves it. */
void player_take_touches(uint16_t effect_look, struct object *player)
{
	const struct team_move *move_record = NULL;
	struct object *other = NULL, *partner = NULL, *team_member = NULL;
	struct player_values *player_vars = NULL;
	struct object *saved_team_member = NULL;
	int8_t hit = 0;
	int16_t second_x = 0, hit_offset = 0;

	if (player->player.blink_frames != 0u)
	{
		if (--player->player.blink_frames == 0u)
		{
			player->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
			player_vars = PLAYER_VALUES(ram.running_player_values);
			player_vars->entry_status = 2u;
			player_start_effect(effect_look, player, 0xDu);
			player_check_motion(player);
			return;
		}
		player_blink(player);
		player_check_motion(player);
		return;
	}
	if ((player->flags & OBJECT_WAS_HIT) == 0u)
	{
		player_check_motion(player);
		return;
	}
	hit = player->hit;
	if ((uint8_t)hit == HIT_NONE)
	{
		player_check_motion(player);
		return;
	}
	if (hit < -0x10)
	{
		if (hit > -0x7D)
		{
			player_check_motion(player);
			return;
		}
		other = OBJECT(player->hit_by);
		if (other->player.blink_frames != 0u || player->player.teamed < 0 || other->player.teamed < 0)
		{
			player_check_motion(player);
			return;
		}
		player->player.heavy_object_presses = 0;
		if ((uint8_t)(other->hit + 0x80u) != player->kind)
		{
			player_check_motion(player);
			return;
		}
		player->box_width = team_move_box_widths[(uint8_t)player->player.team_move_number];
		other->box_width = player->box_width;
		player_stop(player);
		other->x_speed = 0;
		other->y_speed = 0;
		other->z_speed = 0;
		player->damage = 0u;
		player->attack = HIT_NONE;
		other->damage = 0u;
		other->attack = HIT_NONE;
		player->player.partner = ADDRESS(other);
		other->player.partner = ADDRESS(player);
		move_record = &team_moves[(((player->kind << 2) + other->kind) & 0x1F) - 1];
		player->player.team_move_number = move_record->move;
		other->player.team_move_number = player->player.team_move_number;
		player->player.teamed = -1;
		other->player.teamed = -1;
		player->player.hold_presses = 0xFFu;
		other->player.hold_presses = 0xFFu;
		vector_queue_sound(move_record->sound);
		team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->first_object << 2));
		team_member->target_direction = move_record->direction;
		team_member->animation = player->player.team_move_number - 0x20u;
		team_member->parameter = 0x30u;
		saved_team_member = team_member;
		team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->second_object << 2));
		team_member->target_direction = move_record->direction - 1u;
		team_member->flags = OBJECT_HIDDEN;
		team_member->parameter = 0x39u;
		player_show_balloon(data_place(move_record) + 2u, player, 3u);
		second_x = team_member->x;
		saved_team_member->attributes = (saved_team_member->attributes & ~OBJECT_FACES_LEFT) | (second_x < (int16_t)saved_team_member->x ? move_record->facing_second_left : move_record->facing_second_right);
		partner = OBJECT(player->player.partner);
		player_team_follow(partner, player);
		player_check_motion(player);
		return;
	}
	if (hit >= 0x10)
	{
		player_check_motion(player);
		return;
	}
	hit_offset = (int8_t)((uint8_t)hit << 1);
	switch (hit_offset)
	{
	case HIT_NONE * 2:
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
	case HIT_BLOW * 2:
		player_take_blow(player);
		return;
	case HIT_HEAVY_BLOW * 2:
		player_take_heavy_blow(player);
		return;
	case HIT_GRAB * 2:
		player_get_grabbed(player);
		return;
	case HIT_STUN * 2:
		player_take_stun_blow(player);
		return;
	case HIT_STUN_2 * 2:
		player_take_stun_blow_2(effect_look, player);
		return;
	case HIT_KNOCK_AWAY * 2:
		player_take_knockaway_blow(player);
		return;
	case HIT_SQUASH * 2:
		player_squash(player);
		return;
	case HIT_FLING * 2:
		player_take_fling_blow(player);
		return;
	case HIT_KNOCK_DOWN * 2:
		player_take_knockdown_blow(player);
		return;
	case HIT_KNOCK_UP * 2:
		player_knock_up(player);
		return;
	case HIT_POSE * 2:
		player_take_pose_blow(player);
		return;
	case HIT_BOUNCE_AWAY * 2:
		player_bounce_away(player);
		return;
	case TOUCH_ITEM * 2:
	case TOUCH_ITEM_2 * 2:
		player_pick_up_item(player);
		return;
	case TOUCH_WEAPON * 2:
	case TOUCH_WEAPON_2 * 2:
	case TOUCH_WEAPON_3 * 2:
		player_pick_up_weapon(player);
		return;
	case TOUCH_FOOD * 2:
	case TOUCH_FOOD_2 * 2:
	case TOUCH_FOOD_3 * 2:
	case TOUCH_FOOD_4 * 2:
		player_eat_food(player);
		return;
	}
}

/* A blow on the floor that makes the player hold the pose its hitter left for it for 32 frames. */
void player_take_pose_blow(struct object *player)
{
	uint8_t pose_animation = 0;

	if (player->floor_z < player->z)
	{
		player_check_motion(player);
		return;
	}
	pose_animation = player->player.pose_animation;
	if (pose_animation == 0u)
	{
		player_check_motion(player);
		return;
	}
	player->animation = pose_animation;
	if (pose_animation == 0x97u)
		player_play_voice(player, VOICE_STUNNED);
	player->player.player_state = PLAYER_HOLD_POSE;
	player->player.state_timer = 0x20;
	player->x_speed = 0;
	player->y_speed = 0;
	player_hurt_end(player);
}

/* Attack pressed on an item to carry: the player picks it up. */
void player_pick_up_item(struct object *player)
{
	struct object *picked_up = NULL;
	struct object *held = NULL;

	if ((player->player.controls_pressed & BUTTON_ATTACK) == 0u || player->player.held != 0u || player->player.teamed < 0)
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
	player->player.status &= ~1u;
	if (player->player.teamed >= 0)
	{
		player->flags = OBJECT_SHOWN;
		player->player.player_state = PLAYER_PICKS_UP;
		player->animation = ANIMATION_RESTART | 0x3Eu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= ~OBJECT_HITTABLE;
	player_stop(player);
	held = OBJECT(player->player.held);
	if (ADDRESS(held) == 0u || (player->player.held >> 8) == 0u)
	{
		player_check_motion(player);
		return;
	}
	held->x_speed = 0;
	held->y_speed = 0;
	held->z_speed = 0;
	player_check_motion(player);
}

/* Attack pressed on a broom, hammer or slingshot: takes it as its weapon, with 20 uses. */
void player_pick_up_weapon(struct object *player)
{
	struct object *picked_up = NULL;
	struct object *held = NULL;

	if ((player->player.controls_pressed & BUTTON_ATTACK) == 0u || player->player.held != 0u || player->player.teamed < 0)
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
	player->player.status &= ~1u;
	if (player->player.teamed >= 0)
	{
		player->flags = OBJECT_SHOWN;
		player->player.player_state = PLAYER_PICKS_UP;
		player->animation = ANIMATION_RESTART | 0x3Eu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= ~OBJECT_HITTABLE;
	player_stop(player);
	held = OBJECT(player->player.held);
	if (ADDRESS(held) == 0u || (player->player.held >> 8) == 0u)
	{
		player_check_motion(player);
		return;
	}
	held->x_speed = 0;
	held->y_speed = 0;
	held->z_speed = 0;
	player_check_motion(player);
}

/* Food: life goes up by pickup_vitality, at most to 40, for the partner with less life when teamed, with
   voice and balloon, and it is picked up. */
void player_eat_food(struct object *player)
{
	uint8_t vitality = 0, food_kind = 0;
	struct object *partner = NULL, *picked_up = NULL;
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
	if (player->player.teamed < 0)
	{
		partner = OBJECT(player->player.partner);
		partner->x_speed = 0;
		partner->y_speed = 0;
		partner->z_speed = 0;
		vitality = player->vitality;
		if (partner->vitality <= vitality && (partner->vitality < vitality || (ram.random_number & 0x80u) != 0u))
			player = partner;
	}
	player_play_voice(player, VOICE_EATS);
	player_show_balloon(ADDRESS(picked_up), player, 1u);
	player->vitality += pickup_vitality[food_kind - 0xF9];
	if (player->vitality > 0x28u)
		player->vitality = 0x28u;
	player->player.status &= ~1u;
	if (player->player.teamed >= 0)
	{
		player->flags = OBJECT_SHOWN;
		player->player.player_state = PLAYER_PICKS_UP;
		player->animation = ANIMATION_RESTART | 0x3Eu;
	}
	picked_up->state = 2u;
	picked_up->carried = 1u;
	picked_up->flags &= ~OBJECT_HITTABLE;
	player_stop(player);
	held = OBJECT(saved_player->player.held);
	if (ADDRESS(held) == 0u || (saved_player->player.held >> 8) == 0u)
	{
		player_check_motion(saved_player);
		return;
	}
	held->x_speed = 0;
	held->y_speed = 0;
	held->z_speed = 0;
	player_check_motion(saved_player);
}

/* A blow that flings the player toward the back of the stage. */
void player_take_fling_blow(struct object *player)
{
	player_set_in_air(player);
	player_hurt(PLAYER_FLUNG_BACK, 0x40u, player, ANIMATION_RESTART | 0x5Bu);
}

/* A normal blow: reels from front or behind, falls at the third in a row, is squashed by a third stomp;
   knocked up in the air, knocked away with no life. */
void player_take_blow(struct object *player)
{
	int16_t player_z = 0, z_above = 0;
	struct object *object = NULL;

	player_z = player->z;
	if (player->floor_z < player_z)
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
	z_above = player_z + 0x10u;
	if (z_above < object->z && object->z_speed < 0)
	{
		player->z = player->floor_z;
		if (player->player.blows_taken < 3)
		{
			player_hurt_stop(0x16u, player, ANIMATION_RESTART | 0x55u);
			return;
		}
		player->player.blows_taken = 0;
		player_squash(player);
		return;
	}
	if (((object->attributes ^ player->attributes) & 0x40u) != 0u)
	{
		if (player->player.blows_taken < 3)
		{
			player_hurt_stop(0x1Eu, player, ANIMATION_RESTART | 0x51u);
			return;
		}
		player->player.blows_taken = 0;
		player_hurt_stop(0x15u, player, ANIMATION_RESTART | 0x54u);
		return;
	}
	if (player->player.blows_taken >= 3)
	{
		player_take_knockdown_blow(player);
		return;
	}
	if ((player->x & 2u) != 0u)
	{
		player_hurt_stop(0x1Eu, player, ANIMATION_RESTART | 0x52u);
		return;
	}
	player_hurt_stop(0x16u, player, ANIMATION_RESTART | 0x55u);
}

/* A squashing blow, or a third stomp from above: the player is squashed flat, with its voice. */
void player_squash(struct object *player)
{
	player_play_voice(player, VOICE_FLUNG);
	player->z_speed = -0x600;
	player_hurt_stop(0x11u, player, ANIMATION_RESTART | 0x50u);
}

/* Knocked up into the air the way its hitter faces, turned to it; with no life left it is bounced away
   instead. */
void player_knock_up(struct object *player)
{
	uint8_t attributes = 0;
	int16_t x_speed = 0;

	if (player->vitality == 0u)
	{
		player_bounce_away(player);
		return;
	}
	player->y_speed = 0;
	player_set_in_air(player);
	attributes = OBJECT(player->hit_by)->attributes;
	player->z_speed = 0x680;
	x_speed = 0x1C0;
	player->attributes = OBJECT_FACES_LEFT;
	if ((attributes & OBJECT_FACES_LEFT) != 0u)
	{
		x_speed = -0x1C0;
		player->attributes = 0u;
	}
	player->x_speed = x_speed;
	player_hurt(PLAYER_KNOCKED_UP, 0u, player, ANIMATION_RESTART | 0x57u);
}

/* A knockdown blow: knocked flying a short way (8 frames), or far with no life left. */
void player_take_knockdown_blow(struct object *player)
{
	if (player->vitality != 0u)
	{
		player->player.blows_taken = 0;
		player_knock_flying(8u, player);
		return;
	}
	player_take_knockaway_blow(player);
}

/* A knockaway blow: knocked flying for 32 frames. */
void player_take_knockaway_blow(struct object *player)
{
	player_knock_flying(0x20u, player);
}

/* Knocks the player flying at 4 pixels a frame the way its hitter faces, turned to it, in the state and
   for the time given. */
void player_knock_flying(int8_t time, struct object *player)
{
	uint8_t attributes = 0;
	int16_t x_speed = 0;

	player->player.status |= 0x80u;
	x_speed = 0x400;
	attributes = 0u;
	if ((OBJECT(player->hit_by)->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		x_speed = -0x400;
		attributes = OBJECT_FACES_LEFT;
	}
	player->x_speed = x_speed;
	player->attributes = attributes;
	player->z_fraction = 0u;
	player->z_speed = 0;
	player_hurt_stop_y(0x14u, time, player, ANIMATION_RESTART | 0x53u);
}

/* A heavy blow: in the air the player is knocked up; on the floor knocked flying or bounced away, by
   chance. */
void player_take_heavy_blow(struct object *player)
{
	if (player->floor_z < player->z)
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

/* Bounced away up and back the way its hitter faces, to turn round after. */
void player_bounce_away(struct object *player)
{
	int16_t speed = 0;

	player_set_in_air(player);
	if ((OBJECT(player->hit_by)->attributes & OBJECT_FACES_LEFT) != 0u)
	{
		player->attributes = OBJECT_FACES_LEFT;
		player->x_speed = (player->x_speed & 0xFFu) | 0xFC00u;
		speed = 0x400;
	}
	else
	{
		player->attributes = 0u;
		speed = 0x400;
		player->x_speed = 0x400;
	}
	player->z_speed = speed;
	player->y_speed = 0;
	player->player.status |= 0x80u;
	player_hurt(PLAYER_KNOCKED_UP_2, 0u, player, ANIMATION_RESTART | 0x52u);
}

/* Grabbed by an enemy: held (60 frames when its life is at 4), with a blinking balloon the first 5 times
   in its record. */
void player_get_grabbed(struct object *player)
{
	struct object *holder = NULL;
	struct player_values *player_vars = NULL;

	holder = OBJECT(player->player.holder);
	holder->grabber.squeeze_step = 1u;
	player_vars = PLAYER_VALUES(ram.running_player_values);
	if (player_vars->grab_hints < 5)
	{
		player_vars->grab_hints++;
		player_start_effect(ADDRESS(player_vars), player, 5u);
	}
	if (player->vitality != 4u)
	{
		player_set_hurt_stopped(PLAYER_HELD, 1u, player, ANIMATION_RESTART | 0x3Fu);
		return;
	}
	player_set_hurt_stopped(PLAYER_HELD, 0x3Cu, player, ANIMATION_RESTART | 0x3Fu);
}

/* A stunning blow: a sound, its voice, and stunned for 60 frames. */
void player_take_stun_blow(struct object *player)
{
	vector_queue_sound(SOUND_PLAYER_STUNNED);
	player_play_voice(player, VOICE_STUNNED);
	player_set_hurt_state(0x1Bu, player, ANIMATION_RESTART | 0x59u);
}

/* The other stunning blow: a sound, a speech balloon, its voice, and stunned for 60 frames. */
void player_take_stun_blow_2(uint16_t effect_look, struct object *player)
{
	vector_queue_sound(SOUND_PLAYER_STUNNED);
	player_show_balloon(effect_look, player, 0u);
	player_play_voice(player, VOICE_STUNNED_HARD);
	player_set_hurt_state(0x1Au, player, ANIMATION_RESTART | 0x58u);
}

/* Keeps only the player's visible and in-air flags, then sets the reaction with it stopped. */
void player_set_hurt_state(uint8_t state, struct object *player, uint8_t animation)
{
	player->flags &= OBJECT_SHOWN | OBJECT_IN_AIR;
	player_set_hurt_stopped(state, 0x3Cu, player, animation);
}

/* Sets the reaction's state, timer and animation, stops the player, then flashes its palette and drops
   what it holds. */
void player_set_hurt_stopped(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->player.player_state = state;
	player->player.state_timer = time;
	player->animation = animation;
	player_stop(player);
	player_hurt_flash(player);
}

/* Stops the player's x and y speeds and sets the reaction. */
void player_hurt_stop(uint8_t state, struct object *player, uint8_t animation)
{
	player->x_speed = 0;
	player_hurt_stop_y(state, 0u, player, animation);
}

/* Stops the player's y speed and sets the reaction. */
void player_hurt_stop_y(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->y_speed = 0;
	player_hurt(state, time, player, animation);
}

/* Sets the reaction's state, timer and animation, with its hurt voice and a spark, the palette flash,
   and drops what it holds. */
void player_hurt(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->flags &= OBJECT_SHOWN | OBJECT_IN_AIR;
	player->player.player_state = state;
	player->player.state_timer = time;
	player->animation = animation;
	player_hurt_voice(player);
	player_hurt_flash(player);
}

/* Flashes the player's palette, then finishes the hurt: drops what it holds. */
void player_hurt_flash(struct object *player)
{
	player_flash_palette(player);
	player_hurt_end(player);
}

/* Its hit off, drops what it holds and undoes a team-up it is in. */
void player_hurt_end(struct object *player)
{
	struct object *held = NULL;

	player->damage = 0u;
	player->attack = HIT_NONE;
	player->player.state_frames = 1u;
	player->player.heavy_object_presses = 0;
	held = OBJECT(player->player.held);
	if (ADDRESS(held) == 0u)
	{
		player_break_team(player);
		return;
	}
	player_drop_held(held, player);
}

/* Drops the object it carries, unless it is a heavy one, and puts its box back to its body's; with
   nothing in hand it breaks the team. */
void player_drop_held(struct object *held, struct object *player)
{
	if ((player->player.held >> 8) == 0u)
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
	uint8_t life_lost = 0, last_life = 0, life_now = 0, vitality_2 = 0;
	int8_t teamed = 0, timer_value = 0;
	struct object *partner = NULL;

	teamed = player->player.teamed;
	player->player.teamed = 0;
	if (teamed >= 0)
	{
		player_check_motion(player);
		return;
	}
	partner = OBJECT(player->player.partner);
	player_team_release(partner, player);
	timer_value = player->player.state_timer;
	if (player->player.player_state != PLAYER_HELD)
	{
		partner->player.player_state = player->player.player_state;
		partner->player.state_timer = player->player.state_timer;
		partner->animation = player->animation;
	}
	else
	{
		partner->animation = ANIMATION_RESTART;
		partner->player.player_state = 0u;
		partner->player.state_timer = timer_value;
	}
	partner->flags = player->flags;
	player_team_follow(partner, player);
	player_check_screen_edges(partner, &no_crash, &blocked_ahead);
	last_life = player->player.last_life;
	life_now = player->vitality;
	life_lost = life_now - last_life;
	if (life_now == last_life)
	{
		player_check_motion(player);
		return;
	}
	vitality_2 = partner->vitality;
	partner->vitality = life_lost + vitality_2;
	if (life_lost <= (uint8_t)(life_lost + vitality_2))
		partner->vitality = 0u;
	player_check_motion(player);
}
