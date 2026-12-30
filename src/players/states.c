/**
 *    Name:        players/states.c
 *    Description: the players' states: standing, walking, jumping, attacks, weapons, carrying, team moves, hit reactions, losing a life
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Two players teamed up, moving together: either one's jump starts the team jump, attack the team attack
   (moves 2 and 3) or a faster run that hits (moves 0 and 1); otherwise they walk by their joysticks,
   hitting what they touch every 16 frames. */
void player_team_move(struct object *player)
{
	struct object *teammate = player_partner_of(player);

	if (player->floor_z < player->z)
	{
		player_set_in_air(player);
		player->z_speed = PIXELS(6);
		player_team_start_fall(player);
		return;
	}
	uint8_t pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
	if (pressed_either & BUTTON_JUMP)
	{
		player_team_start_jump(player);
		return;
	}
	player->damage = 0;
	player->attack = HIT_NONE;
	if (!(pressed_either & BUTTON_ATTACK))
	{
		if (player->player.team_move_number < 2)
		{
			player_team_walk(teammate, player_walk_velocities, player);
			return;
		}
		uint8_t partner_joystick = teammate->player.controls & JOYSTICK;
		if (partner_joystick != 0)
		{
			player_walk(player_walk_velocities, player, partner_joystick);
			return;
		}
		uint8_t own_joystick = player->player.controls & JOYSTICK;
		if (own_joystick == 0)
		{
			player_team_stand(data_place(player_walk_velocities), player);
			return;
		}
		player_walk(player_walk_velocities, player, own_joystick);
		return;
	}
	int8_t move_number = player->player.team_move_number;
	if (move_number >= 2)
	{
		player_team_start_attack(player);
		return;
	}
	if (move_number == 1)
	{
		if (--player->player.voice_timer != 0)
		{
			player_team_run(teammate, player);
			return;
		}
		player->player.voice_timer = 3;
		if (player->player.controls_pressed & BUTTON_ATTACK)
			vector_queue_sound(VOICE_TEAM_MOVE);
		else if (teammate->player.controls_pressed & BUTTON_ATTACK)
			vector_queue_sound(VOICE_TEAM_MOVE_2);
	}
	player_team_run(teammate, player);
}

/* The team runs, hitting what it touches. */
void player_team_run(struct object *teammate, struct object *player)
{
	player->damage = 4;
	player->attack = HIT_SEND_FLYING;
	player_team_walk(teammate, team_walk_velocities, player);
}

/* The team walks, at the velocities given, by the joystick of the one that leads or of both, with a
   light hit every 16 frames. */
void player_team_walk(struct object *teammate, const struct velocity *walk_velocities, struct object *player)
{
	if (!(ram.frame_count & 0xF))
	{
		player->damage = 4;
		player->attack = HIT_FLINCH;
	}
	if (player->player.blow_landed)
		player_show_hit_spark(hit_spark_height, player);
	uint8_t active_controls;
	if (player->player.team_direction < 0)
		active_controls = (player->player.controls | teammate->player.controls) & JOYSTICK_AND_ATTACK;
	else
	{
		ram.team_attack_pressed = (player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK;
		uint8_t controls = player->player.controls;
		if (player->player.team_direction == 0)
			controls = teammate->player.controls;
		uint8_t walk_controls = (controls & ALL_BUT_ATTACK) | ram.team_attack_pressed;
		active_controls = walk_controls & JOYSTICK_AND_ATTACK;
	}
	uint8_t walk_controls = active_controls;
	if (active_controls == 0)
	{
		player_team_stand(data_place(walk_velocities), player);
		return;
	}
	walk_controls &= 0xF;
	player_walk(walk_velocities, player, walk_controls);
}

/* The jump button of a player who stands: a jump, or with the attack button too an attack in the air, or
   what the weapon it carries does. */
static void player_stand_jump(struct object *player)
{
	if (player->player.controls_pressed == BUTTONS_ATTACK_JUMP)
	{
		if (held_object_of(player) == NO_OBJECT)
		{
			player->z_speed = PIXELS(6);
			player_play_voice(player, VOICE_ATTACK);
			player_set_in_air(player);
			uint8_t jump_joystick_x = player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT);
			if (jump_joystick_x)
			{
				int16_t x_speed = PIXELS(3) / 4;

				if (jump_joystick_x & JOYSTICK_LEFT)
					x_speed = -PIXELS(3) / 4;
				player->x_speed = x_speed;
			}
			player_set_move_stopped(LOOK_LEFT_BY_STATE, player, PLAYER_JUMP_KICK, ANIMATION_RESTART | 57);
			return;
		}
		if (!holds_object(player))
		{
			uint16_t weapon_effect = (player->player.held << 8) | 0x80;

			if (!player_start_effect(weapon_effect, player, 10))
			{
				set_held_object(player, NO_OBJECT);
				player_set_move_on_floor(weapon_effect, player, PLAYER_THROW_WEAPON_AWAY, ANIMATION_RESTART | 49);
				return;
			}
		}
	}
	player_set_in_air(player);
	player->player.state_frames = 1;
	player->player.teamed = 0;
	player_reset_box(player);
	player->player.player_state = PLAYER_JUMP;
	player->player.state_timer = 0;
	player->timer = 2;
	player->z_speed = PIXELS(15) / 2;
	player_jump(player);
}

/* The attack button of a player who stands: uses what it carries, takes hold of a heavy object it touches,
   picks up a thing it touches that nobody carries, or attacks. */
static void player_stand_attack(struct object *player)
{
	player->x_speed = 0;
	player->player.attack_facing = player->attributes & OBJECT_FACES_LEFT;
	struct object *held = held_object_of(player);
	if (held != NO_OBJECT)
	{
		player_use_held(held, player);
		return;
	}
	uint8_t touched_by = player->hit;
	if (touched_by == 0xFE)
	{
		player->damage = 0;
		player->attack = HIT_NONE;
		set_held_object(player, hitter_of(player));
		player_face_heavy_object(player, ANIMATION_RESTART | 73);
		player->player.player_state = PLAYER_WORK_HEAVY_OBJECT;
		player_keep_life(player);
		return;
	}
	uint8_t facing_joystick_x = player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT);
	if (facing_joystick_x != 0)
	{
		player->attributes = 0;
		if (facing_joystick_x & JOYSTICK_LEFT)
			player->attributes = OBJECT_FACES_LEFT;
	}
	if (touched_by != 0xFF)
	{
		player_start_attack(LOOK_LEFT_BY_STATE, player);
		return;
	}
	player->damage = 0;
	player->attack = HIT_NONE;
	struct object *picked_up = hitter_of(player);
	if (picked_up->attack != 0xFF || picked_up->throwable.carrier_kind != 0)
	{
		player_start_attack(LOOK_LEFT_BY_STATE, player);
		return;
	}
	uint8_t kind = picked_up->kind;
	if ((int8_t)kind <= 5 || (int8_t)kind >= 9)
	{
		set_held_object(player, picked_up);
		picked_up->shadow_player = (picked_up->shadow_player & ~OF_PLAYER) | (player->shadow_player & OF_PLAYER);
	}
	else
		player->player.held = kind;
	vector_queue_sound(SOUND_PLAYER_JUMPS);
	HIGH_BYTE(AFTER(player, 1)->player.held) = 0x14;
	player->y_speed = 0;
	picked_up->carried = true;
	set_parent(picked_up, player);
	picked_up->throwable.carrier_kind = player->kind + 1;
	picked_up->state = 3;
	player_set_move(player_place_carried(picked_up, carry_offsets_picking_up, player), player, PLAYER_END_ON_ANIMATION, ANIMATION_RESTART | 61);
}

/* A player who stands with nothing pressed: gets bored after 160 frames, and after 32 offers a team move to
   a player that touches it. */
static void player_stand_idle(struct object *player)
{
	ram.players_idle_count++;
	uint8_t state_frames = player->player.state_frames;
	if (state_frames != 0)
	{
		state_frames++;
		if (state_frames == 160)
		{
			player_play_voice(player, VOICE_BORED);
			player_show_balloon(LOOK_LEFT_BY_STATE, player, 2);
			player->animation = ANIMATION_RESTART | 47;
			player->player.state_frames = 1;
			player_take_touches(LOOK_LEFT_BY_STATE, player);
			return;
		}
		uint16_t held = player->player.held;
		if (held != 0)
		{
			player_take_touches(held, player);
			return;
		}
		if (player->player.teamed != 0x20)
			player->player.teamed++;
		else
		{
			player->attack = player->kind - 0x80;
			player->damage = 0;
			player->box_width = 16;
			player->box_depth = 8;
		}
		player->player.state_frames = state_frames;
		player_take_touches(held, player);
		return;
	}
	player->player.state_frames++;
	player->x_speed = 0;
	player->y_speed = 0;
	player_set_animation(carry_offsets_still, player, ANIMATION_RESTART);
}

/* The player standing: jumps, attacks, picks up or uses what it touches, walks by its joystick, gets
   bored after 160 idle frames and, after 32 still frames, offers a team move to a player that touches
   it. */
void player_stand(struct object *player)
{
	if (player->floor_z < player->z)
	{
		player->player.player_state = PLAYER_FALL;
		player_set_in_air(player);
		player->z_speed = PIXELS(6);
		player->player.state_frames = 1;
		player_fall(player);
		return;
	}
	uint8_t pressed = player->player.controls_pressed;
	if (pressed & BUTTON_JUMP)
	{
		player_stand_jump(player);
		return;
	}
	if (pressed & BUTTON_ATTACK)
	{
		player_stand_attack(player);
		return;
	}
	if (pressed & JOYSTICK)
	{
		if (player->player.frames_since_press <= 12 && player->player.quick_presses < 4)
			player->player.quick_presses++;
		player->player.frames_since_press = 0;
	}
	uint8_t walk_joystick = player->player.controls & JOYSTICK;
	if (walk_joystick != 0)
	{
		player_walk(player_walk_velocities, player, walk_joystick);
		return;
	}
	player_stand_idle(player);
}

/* The first step of a walk: a player alone starts its walking animation, and one of a team settles the
   team's direction and goes with its partner. */
static void player_start_walking(struct object *player)
{
	if (player->player.teamed >= 0)
	{
		player->player.state_frames = 0;
		player->player.teamed = 0;
		player->player.status = 0;
		player_reset_box(player);
		if (!(player->player.controls & JOYSTICK_UP))
		{
			player_set_animation(carry_offsets_walking, player, ANIMATION_RESTART | 1);
			return;
		}
		player_set_animation(carry_offsets_walking, player, 0x82);
		return;
	}
	struct object *teammate = player_partner_of(player);
	if (player->player.team_direction < 0)
	{
		if (!(player->player.controls & JOYSTICK_AND_ATTACK))
		{
			player->player.team_direction = 0;
			teammate->player.team_direction = 1;
		}
		else
		{
			player->player.team_direction = 1;
			teammate->player.team_direction = 0;
		}
	}
	player->player.state_frames = 0;
	player_team_together(player);
}

/* Walks the player by its joystick: its x and y speeds from the velocities Y points at, its facing (and
   its partner's), the scroll request, and the walking animation, or the team's when teamed up. */
void player_walk(const struct velocity *velocities, struct object *player, uint8_t joystick)
{
	const struct velocity *velocity = &velocities[joystick];
	int16_t x_speed = velocity->x_speed;

	player->x_speed = x_speed;
	if (x_speed != 0)
	{
		ram.walk_facing = (x_speed >> 8) & 0x40;
		player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | ram.walk_facing;
		if (player->player.teamed < 0)
		{
			struct object *teammate = player_partner_of(player);

			teammate->attributes = (teammate->attributes & ~OBJECT_FACES_LEFT) | ram.walk_facing;
		}
	}
	player_request_scroll(velocity, player);
	if (player->player.state_frames != 0)
	{
		player_start_walking(player);
		return;
	}
	if (player->player.teamed < 0)
	{
		player_team_go_on(data_place(velocity) + 2, player);
		return;
	}
	player->player.teamed = 0;
	player_reset_box(player);
	if (!(player->player.controls & JOYSTICK_UP))
	{
		player_set_animation(carry_offsets_walking, player, 1);
		return;
	}
	player_set_animation(carry_offsets_walking, player, 2);
}

/* The team stands: no direction held. */
void player_team_stand(uint16_t effect_look, struct object *player)
{
	player->player.state_frames = 1;
	player->x_speed = 0;
	player->y_speed = 0;
	if (player->player.team_move_number == 0)
	{
		player->animation_flags |= ANIMATION_HELD;
		player_team_go_on(effect_look, player);
		return;
	}
	player_team_set_animation(player, ANIMATION_RESTART | 104);
}

/* The team jumps, both together. */
void player_team_start_jump(struct object *player)
{
	player->z_speed = PIXELS(15) / 2;
	player_set_in_air(player);
	player->player.state_frames = 1;
	player->player.player_state = PLAYER_TEAM_JUMP;
	player->player.state_timer = 0;
	player->timer = 51;
	player_team_set_animation(player, ANIMATION_RESTART | 112);
}

/* A team going up in its jump, steered by both joysticks; the jump goes higher while either holds jump;
   moves 2 and 3 can attack in the air. */
void player_team_jump(struct object *player)
{
	struct object *teammate = player_partner_of(player);
	uint16_t effect_look = player_steer(player, player->player.controls | teammate->player.controls);

	if (!player->player.attack_started && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK))
	{
		player_team_start_attack(player);
		return;
	}
	player->player.state_timer++;
	player->z_speed -= PIXELS(1) / 4;
	if (player->z_speed < 0 || (!((player->player.controls | teammate->player.controls) & BUTTON_JUMP) && player->player.state_timer > 3))
	{
		player_team_start_fall(player);
		return;
	}
	player_team_go_on(effect_look, player);
}

/* Starts the team's fall with its falling animation. */
void player_team_start_fall(struct object *player)
{
	player->player.player_state = PLAYER_TEAM_FALL;
	player_team_set_animation(player, ANIMATION_RESTART | 116);
}

/* A team falling: lands both on the floor, back to moving together; a team Marge leads bounces first. */
void player_team_fall(struct object *player)
{
	struct object *teammate = player_partner_of(player);
	uint16_t effect_look = player_steer(player, player->player.controls | teammate->player.controls);

	if (!player->player.attack_started && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK))
	{
		player_team_start_attack(player);
		return;
	}
	if (player_next_height_against_floor(player) > 0)
	{
		int16_t z_speed = player->z_speed - PIXELS(1) / 4;

		if (z_speed > -PIXELS(3))
			z_speed -= PIXELS(1) / 2;
		player->z_speed = z_speed;
		player_team_go_on(effect_look, player);
		return;
	}
	player->x_speed = 0;
	player->y_speed = 0;
	int16_t floor_z = player->floor_z;
	player->z = floor_z;
	teammate->z = floor_z;
	player->z_fraction = 0;
	teammate->z_fraction = 0;
	if (player->kind == KIND_MARGE)
	{
		int16_t z_speed = player->z_speed >> 1;

		if ((z_speed >> 8) >= -4)
		{
			player->z_speed = 0;
			player_team_resume(player);
			return;
		}
		int16_t bounce_up_speed = -z_speed;
		player->z_speed = bounce_up_speed;
		player->z = floor_z + (int8_t)-(bounce_up_speed >> 8);
		player_team_start_fall(player);
		return;
	}
	player_set_on_floor(player);
	player->z_speed = 0;
	player_team_resume(player);
}

/* Throwing its weapon away (both buttons with a weapon in hand): a sound at the throw, back to standing
   when the animation ends. */
void player_throw_weapon_away(struct object *player)
{
	uint8_t frame_flags = player->animation_flags;

	if (!(frame_flags & ANIMATION_MARK))
	{
		if (!(frame_flags & ANIMATION_ENDED))
		{
			player_take_touches(LOOK_LEFT_BY_STATE, player);
			return;
		}
		player_end_state(LOOK_LEFT_BY_STATE, player);
		return;
	}
	vector_queue_sound(SOUND_THROW);
	player_take_touches(LOOK_LEFT_BY_STATE, player);
}

/* The player going up in its jump, steered by its joystick: higher while jump is held, an attack once 24
   above the floor, the fall once it stops rising. */
void player_jump(struct object *player)
{
	uint16_t effect_look = player_steer(player, player->player.controls);

	if (!player->player.attack_started)
	{
		int16_t height_above_floor = player->z - player->floor_z;

		if (height_above_floor > 24 && (player->player.controls_pressed & BUTTON_ATTACK))
		{
			player_attack_in_air(effect_look, player);
			return;
		}
	}
	player->player.state_timer++;
	int16_t new_z_speed = player->z_speed - PIXELS(1) / 4;
	player->z_speed = new_z_speed;
	if (new_z_speed < 0 || (!(player->player.controls & BUTTON_JUMP) && player->player.state_timer > 3))
	{
		player_start_fall(effect_look, player);
		return;
	}
	if (player->z_speed > PIXELS(9) / 2)
	{
		player_set_animation(carry_offsets_still, player, ANIMATION_RESTART | 3);
		return;
	}
	player_set_animation(carry_offsets_still, player, 0x84);
}

/* Puts the player in its falling state. */
void player_start_fall(uint16_t effect_look, struct object *player)
{
	player->player.player_state = PLAYER_FALL;
	player_take_touches(effect_look, player);
}

/* The player falling, steered by its joystick and able to attack, until it lands. */
void player_fall(struct object *player)
{
	uint16_t effect_look = player_steer(player, player->player.controls);

	if (!player->player.attack_started && (player->player.controls_pressed & BUTTON_ATTACK))
	{
		player_attack_in_air(effect_look, player);
		return;
	}
	if (player_next_height_against_floor(player) <= 0)
	{
		player_land(player);
		return;
	}
	int16_t z_speed = player->z_speed - PIXELS(1) / 4;
	if (z_speed >= 0)
		z_speed -= PIXELS(1) / 2;
	player->z_speed = z_speed;
	player_set_animation(carry_offsets_still, player, ANIMATION_RESTART | 5);
}

/* Puts the player on the floor at a stop and standing. */
void player_land(struct object *player)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0;
	player->z_speed = 0;
	player->x_speed = 0;
	player_set_standing(player);
}

/* Stops the player's y speed and sets it standing, with the animation that goes with what it holds. */
void player_set_standing(struct object *player)
{
	player->y_speed = 0;
	player->timer = 0;
	player->player.attack_started = 0;
	player->player.state_frames = 1;
	player->player.teamed = 0;
	player->player.player_state = PLAYER_STAND;
	player_set_animation(carry_offsets_walking, player, ANIMATION_RESTART);
}

/* The team's attack, by its move: on the floor, or falling on them from a jump. */
void player_team_start_attack(struct object *player)
{
	uint8_t attack_state = team_move_attack_states[(uint8_t)player->player.team_move_number];

	player->player.attack_started = attack_state;
	player->damage = 12;
	player->attack = HIT_SEND_FLYING;
	int16_t player_z = player->z;
	uint8_t animation_base;
	if (player->floor_z < player_z)
	{
		player_start_jump_attack(player_z, player);
		animation_base = ANIMATION_RESTART | 124;
	}
	else
	{
		player->x_speed = 0;
		player->y_speed = 0;
		animation_base = ANIMATION_RESTART | 120;
	}
	player->player.player_state = attack_state;
	player_team_set_animation(player, animation_base);
}

/* Attack pressed in a jump or fall: uses what the player holds, or starts an attack. */
void player_attack_in_air(uint16_t effect_look, struct object *player)
{
	player->player.attack_facing = player->attributes & OBJECT_FACES_LEFT;
	struct object *held = held_object_of(player);
	if (held == NO_OBJECT)
	{
		player_start_attack(effect_look, player);
		return;
	}
	player_use_held(held, player);
}

/* Uses what the player holds by its kind (4-8): throws a carried object, swings or throws a weapon. */
void player_use_held(struct object *held, struct object *player)
{
	player->player.attack_gravity = PIXELS(1) / 4;
	uint8_t held_kind = player->player.held;
	if (holds_object(player))
		held_kind = held->kind;
	held_kind -= 4;
	switch (held_kind & 0x7F)
	{
	case PLAYER_START_THROW_THROWABLE:
		player_start_throw_throwable(held, player, held_kind);
		return;
	case PLAYER_START_THROW:
		player_start_throw(player, held_kind);
		return;
	case PLAYER_START_BROOM_SWING:
		player_start_broom_swing(player, held_kind);
		return;
	case PLAYER_START_SWING:
		player_start_swing(player, held_kind);
		return;
	case PLAYER_START_SLINGSHOT_SHOT:
		player_start_slingshot_shot(player);
		return;
	}
}

/* Starts throwing a carried throwable object; Homer has a move of his own for one of them. */
void player_start_throw_throwable(struct object *held, struct object *player, uint8_t use_index_2)
{
	if (player->kind == KIND_HOMER)
	{
		uint16_t held_look = (held->kind << 8) | held->animation;
		uint16_t masked_look = held_look & ~(ANIMATION_RESTART | 1);

		if (masked_look == ((KIND_HIT_SPARKS << 8) | 26))
		{
			player->player.state_timer = 0;
			player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, PLAYER_THROW_THROWABLE, ANIMATION_RESTART | 96);
			return;
		}
	}
	player_start_throw(player, use_index_2);
}

/* Starts throwing what the player carries, with the state and animation that its kind gives. */
void player_start_throw(struct object *player, uint8_t use_index)
{
	player->player.state_timer = 0;
	player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, use_index + 4, use_index - 0x50);
}

/* Starts swinging the broom, with its sound. */
void player_start_broom_swing(struct object *player, uint8_t use_index_2)
{
	vector_queue_sound(SOUND_SWING);
	player_start_swing(player, use_index_2);
}

/* Starts swinging the broom or hammer, with the state and animation of the weapon and its hit. */
void player_start_swing(struct object *player, uint8_t use_index)
{
	player->player.state_timer = 60;
	player_set_move_with_hit((8 << 8) | HIT_SEND_FLYING, player, use_index + 4, use_index - 0x50);
}

/* Starts a slingshot shot, when the player's second sprite is free. */
void player_start_slingshot_shot(struct object *player)
{
	if (AFTER(player, 1)->flags != OBJECT_FREE)
	{
		player_take_touches(LOOK_LEFT_BY_HELD, player);
		return;
	}
	player->player.state_timer = 60;
	player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, PLAYER_SLINGSHOT_SHOT, ANIMATION_RESTART | 52);
}

/* Starts an attack: a jump attack in the air, a dash attack after 4 quick joystick presses (every eighth
   the finisher), or the move is picked next. */
void player_start_attack(uint16_t effect_look, struct object *player)
{
	player->player.jump_attack = true;
	player->player.attack_started = 1;
	if (player->floor_z < player->z)
	{
		player_plain_attack(player);
		return;
	}
	if (player->player.frames_since_press >= 8 || player->player.quick_presses < 4)
	{
		player->box_width = 32;
		player->box_depth = 16;
		player->player.player_state = PLAYER_CHOOSE_ATTACK;
		player->flags |= OBJECT_ATTACKING;
		player_take_touches(effect_look, player);
		return;
	}
	player->player.quick_presses = 0;
	if (++player->player.swings >= 8)
	{
		player->player.swings = 0;
		player_start_move((4 << 8) | HIT_KNOCK_BACK, player, PLAYER_ATTACK_FINISH, ANIMATION_RESTART | 56);
		return;
	}
	player_start_move((4 << 8) | HIT_KNOCK_BACK, player, PLAYER_ATTACK_3, ANIMATION_RESTART | 55);
}

/* With its shout, plays the combo's next move (player_combo_next_moves, player_combo_moves) when the
   swing touches an enemy, turned to it; else a plain swing. */
void player_choose_attack(struct object *player)
{
	player_play_voice(player, VOICE_ATTACK);
	if (!(player->flags & OBJECT_WAS_HIT))
	{
		player_plain_attack(player);
		return;
	}
	if (!is_enemy(hitter_of(player)))
	{
		player_plain_attack(player);
		return;
	}
	player->attributes &= ~OBJECT_FACES_LEFT;
	if ((int16_t)hitter_of(player)->x < (int16_t)player->x)
		player->attributes |= OBJECT_FACES_LEFT;
	uint8_t combo_index = player->player.combo_step;
	uint8_t move_number = player_combo_next_moves[combo_index];
	if (move_number & 0x80)
	{
		move_number = 0;
		combo_index = 0;
	}
	player->player.combo_step = combo_index + 1;
	const struct player_move *move_record = &player_combo_moves[move_number];
	player_start_move(move_record->hit, player, move_record->state, move_record->animation);
}

/* A swing that touched no enemy: the first attack, or the second one every third swing or with left or
   right held. */
void player_plain_attack(struct object *player)
{
	if (!(player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT)))
	{
		if (++player->player.swings < 3)
		{
			player_start_move((4 << 8) | HIT_FLINCH, player, PLAYER_ATTACK_1, ANIMATION_RESTART | 53);
			return;
		}
	}
	player->player.swings = 0;
	player_start_move((4 << 8) | HIT_FLINCH_HARD, player, PLAYER_ATTACK_2, ANIMATION_RESTART | 54);
}

/* Starts the given attack move with its hit; in the air, its jump version. */
void player_start_move(uint16_t move_hit, struct object *player, uint8_t move, uint8_t animation)
{
	int16_t player_z = player->z;

	if (player_z <= player->floor_z)
	{
		player_set_move_with_hit(move_hit, player, move, animation);
		return;
	}
	player_set_air_move(player_start_jump_attack(player_z, player), player, move, animation);
}

/* Sets up a jump attack by its height above the floor: its hit, gravity, up and x speeds and box, with
   the player's shout. */
uint16_t player_start_jump_attack(int16_t z, struct object *player)
{
	player_play_voice(player, VOICE_ATTACK);
	const uint16_t *cursor = player_jump_attack_settings;
	if ((int16_t)(z - player->floor_z) < 64)
		cursor += 5;
	uint16_t move_hit = *cursor;
	player->player.attack_gravity = cursor[1];
	player->flags |= OBJECT_ATTACKING;
	uint16_t rise_speed = cursor[2];
	cursor += 3;
	player->z_speed = rise_speed;
	if (player->attributes & OBJECT_FACES_LEFT)
		cursor++;
	player->x_speed = *cursor;
	player->box_width = 8;
	player->box_depth = 4;
	player->box_dx = 8;
	return move_hit;
}

/* Keeps the move's hit and sets the move. */
void player_set_move_with_hit(uint16_t move_hit, struct object *player, uint8_t move, uint8_t animation)
{
	player->player.move_hit = move_hit;
	player_set_move_on_floor(move_hit, player, move, animation);
}

/* Sets the move: on the floor stopped, in the air its jump version. */
void player_set_move_on_floor(uint16_t move_hit, struct object *player, uint8_t move, uint8_t animation)
{
	if (player->floor_z < player->z)
	{
		player_set_air_move(move_hit, player, move, animation);
		return;
	}
	player->x_speed = 0;
	player_set_move_stopped(move_hit, player, move, animation);
}

/* Keeps the move's hit and takes the air version of its animation (16 on). */
void player_set_air_move(uint16_t move_hit, struct object *player, uint8_t move, uint8_t animation)
{
	player->player.move_hit = move_hit;
	player_set_move_stopped(move_hit, player, move, (move << 8) | (animation + 16));
}

/* Stops the player's y speed and sets the move. */
void player_set_move_stopped(uint16_t effect_look, struct object *player, uint8_t state, uint8_t animation)
{
	player->y_speed = 0;
	player_set_move(effect_look, player, state, animation);
}

/* Sets the player's state and animation (A, B), its timer and team flag cleared, and runs the move's
   first frame. */
void player_set_move(uint16_t effect_look, struct object *player, uint8_t player_state, uint8_t animation)
{
	player->animation = animation;
	player->player.player_state = player_state;
	player->player.state_timer = 0;
	player->player.teamed = 0;
	player->player.state_frames = 1;
	player->animation_flags = 0;
	player_attack_fall(effect_look, player);
}

/* The kid of a Marge team attack, thrown: flies on while it has speed, then turns three times and
   stands. */
void player_team_thrown(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_STATE;

	player_set_in_air(player);
	if (player->player.blow_landed)
		effect_look = player_show_hit_spark(hit_spark_height_in_air, player);
	if (player->x_speed != 0)
	{
		player_take_touches(effect_look, player);
		return;
	}
	if (--player->player.state_timer == 0)
	{
		player->player.player_state = PLAYER_STAND;
		player->animation = ANIMATION_RESTART;
		player->damage = 0;
		player->attack = HIT_NONE;
		player_take_touches(effect_look, player);
		return;
	}
	uint8_t x_speed = 8;
	player->attributes ^= OBJECT_FACES_LEFT;
	if (player->attributes & OBJECT_FACES_LEFT)
		x_speed = -x_speed;
	HIGH_BYTE(player->x_speed) = x_speed;
	player_take_touches(effect_look, player);
}

/* Puts a player that comes down on its floor, stopped. */
static void player_stop_on_floor(struct object *player)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0;
	player_stop(player);
	player->timer = 0;
}

/* The jump kick (both buttons): faces by the joystick, kicks at one moment of the jump, lands and
   stands. */
void player_jump_kick(struct object *player)
{
	uint8_t joystick_bits = player->player.controls;

	if (joystick_bits & JOYSTICK_LEFT)
		player->attributes = OBJECT_FACES_LEFT;
	if (joystick_bits & JOYSTICK_RIGHT)
		player->attributes = 0;
	int16_t z_speed = player->z_speed - PIXELS(3) / 8;
	player->z_speed = z_speed;
	uint8_t flags = player->flags;
	uint16_t effect_look;
	if (z_speed != 0x240)
	{
		effect_look = player_reset_box(player);
		flags &= ~OBJECT_ATTACKING;
	}
	else
	{
		effect_look = (KIND_BART_PORTRAIT << 8) | 19;
		player->damage = 12;
		player->attack = HIT_SEND_FLYING;
		player->box_width = 16;
		player->box_dx = 8;
		flags |= OBJECT_ATTACKING;
	}
	player->flags = flags;
	if (player->player.blow_landed)
		effect_look = player_show_hit_spark(hit_spark_height, player);
	if (player_next_height_against_floor(player) > 0)
	{
		player_take_touches(effect_look, player);
		return;
	}
	player_stop_on_floor(player);
	player_end_state(effect_look, player);
}

/* Holds the heavy object up with another player until the state timer (15 frames) runs out, then lets it
   fly and stands. */
void player_heave_heavy_object(struct object *player)
{
	if (--player->player.state_timer != 0)
	{
		player_keep_life(player);
		return;
	}
	struct object *held_object = held_object_of(player);
	set_held_object(player, NO_OBJECT);
	held_object->state = 4;
	player_end_state(LOOK_LEFT_BY_STATE, player);
}

/* Throwing a carried throwable object: holds it where the character does and lets it fly at the
   animation's throw frame. */
void player_throw_throwable(struct object *player)
{
	struct object *held_object = held_object_of(player);

	if (tile_colour_at(TEXT_AT(49, 0)) != 0)
	{
		player_attack_fall(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if (player->animation_flags & ANIMATION_MARK)
	{
		player->player.state_timer++;
		player_release_throw(held_object, player);
		return;
	}
	player_attack_fall(player_place_carried(held_object, carry_offsets_throwing, player), player);
}

/* Throwing a carried obstacle: the same as for a throwable object. */
void player_throw_obstacle(struct object *player)
{
	player_throw_throwable(player);
}

/* Lets the carried object fly with a sound, in front, at 4 pixels a frame the way the player faces; the
   player then holds nothing. */
void player_release_throw(struct object *held, struct object *player)
{
	vector_queue_sound(SOUND_THROW);
	player_place_carried(held, throw_release_offsets, player);
	held->y = player->y;
	held->y_fraction = 0;
	held->state = 4;
	set_held_object(player, NO_OBJECT);
	uint16_t throw_speed = PIXELS(4);
	if (player->attributes & OBJECT_FACES_LEFT)
		throw_speed = -PIXELS(4);
	held->x_speed = throw_speed;
	held->y_speed = 0;
	held->z_speed = 0;
	player_attack_fall(throw_speed, player);
}

/* Slingshot shot: at the throw frame a sound and the shot flies as the second sprite; at the end one use
   less, and with none left it is gone. */
void player_slingshot_shot(struct object *player)
{
	uint8_t frame_flags = player->animation_flags;

	if (frame_flags & ANIMATION_MARK)
	{
		vector_queue_sound(SOUND_THROW);
		player_start_effect((KIND_SLINGSHOT << 8) | ANIMATION_RESTART | 2, player, 8);
		player_attack_fall((KIND_SLINGSHOT << 8) | ANIMATION_RESTART | 2, player);
		return;
	}
	if (frame_flags & ANIMATION_ENDED)
	{
		uint8_t weapon_uses = AFTER(player, 1)->player.held >> 8;

		AFTER(player, 1)->player.held -= 0x100;
		if (weapon_uses == 1)
			set_held_object(player, NO_OBJECT);
	}
	player_attack_fall(LOOK_LEFT_BY_STATE, player);
}

/* Swinging weapon 6. */
void player_broom_swing(struct object *player)
{
	player_attack_move(player);
}

/* Swinging the hammer, with a sound at its hit frame. */
void player_hammer_swing(struct object *player)
{
	if (player->animation_flags & ANIMATION_MARK)
		vector_queue_sound(SOUND_PLAYER_SWINGS);
	player_attack_move(player);
}

/* The team attack of Homer and a kid, undone at a stage's end. */
void player_team_attack_homer(struct object *teammate, struct object *player)
{
	if (!ram.players_stop_request)
	{
		player_attack_move(player);
		return;
	}
	player_team_split(teammate, player);
	teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	player_stand(player);
}

/* The first attack move. */
void player_attack_1(struct object *player)
{
	player_attack_walking(player);
}

/* The second attack move. */
void player_attack_2(struct object *player)
{
	player_attack_walking(player);
}

/* First and second attack moves: on the floor the player creeps at an eighth of its walk speed by its
   joystick. */
void player_attack_walking(struct object *player)
{
	if ((int8_t)(player->animation & ~ANIMATION_RESTART) >= 0x40)
	{
		player_jump_attack(player);
		return;
	}
	player->x_speed = player_walk_velocities[player->player.controls & JOYSTICK].x_speed >> 3;
	player_ground_attack(player);
}

/* The third attack move, also the dash attack. */
void player_attack_3(struct object *player)
{
	player_attack_move(player);
}

/* The combo's last move. */
void player_attack_finish(struct object *player)
{
	player_attack_move(player);
}

/* Runs an attack move, on the floor or as a jump attack by its animation. */
void player_attack_move(struct object *player)
{
	int8_t animation_number = player->animation & ~ANIMATION_RESTART;

	if (animation_number < 64 || animation_number == 123)
	{
		player_ground_attack(player);
		return;
	}
	player_jump_attack(player);
}

/* A jump attack: falls with its gravity, hitting every 8 frames while 30 above the floor, until it
   lands. */
void player_jump_attack(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_HIT;

	if (player->player.jump_attack)
	{
		if (!player->player.blow_landed)
		{
			if (player->z <= (int16_t)(player->floor_z + 30) || (ram.frame_count & 7))
			{
				player->damage = 0;
				player->attack = HIT_NONE;
			}
			else
			{
				uint32_t damage_halfword = player->player.move_hit;

				player->damage = damage_halfword >> 8;
				player->attack = damage_halfword;
			}
		}
		else
		{
			effect_look = player_show_hit_spark(hit_spark_height_in_air, player);
			player->damage = 0;
			player->attack = HIT_NONE;
		}
	}
	player->z_speed -= player->player.attack_gravity;
	if (player_next_height_against_floor(player) > 0)
	{
		player_take_touches(effect_look, player);
		return;
	}
	player->animation_flags = ANIMATION_ENDED;
	player->player.jump_attack = false;
	player_attack_land(effect_look, player);
}

/* An attack on the floor: at the animation's hit frame gives its hit and its box from
   player_attack_boxes (the team attack has its own), else no box. */
void player_ground_attack(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_HIT;

	if (player->player.blow_landed)
		effect_look = player_show_hit_spark(hit_spark_height, player);
	if (!(player->animation_flags & ANIMATION_MARK))
	{
		effect_look = player_reset_box(player);
		player->damage = 0;
		player->attack = HIT_NONE;
		player->flags &= ~OBJECT_ATTACKING;
		player_attack_fall(effect_look, player);
		return;
	}
	uint32_t damage_halfword = player->player.move_hit;
	player->damage = damage_halfword >> 8;
	player->attack = damage_halfword;
	uint8_t state_value = player->player.player_state;
	if (state_value == PLAYER_TEAM_ATTACK_HOMER)
	{
		player->box_width = 18;
		player->box_dx = 16;
	}
	else
	{
		player->box_width = player_attack_boxes[state_value * 4 + player->kind - 24].width;
		player->box_dx = player_attack_boxes[state_value * 4 + player->kind - 24].x_offset;
		player->flags |= OBJECT_ATTACKING;
	}
	player_attack_fall(effect_look, player);
}

/* Lets an attacking player fall to the floor, then ends the move when its animation does. */
void player_attack_fall(uint16_t effect_look, struct object *player)
{
	int32_t difference = player_next_height_against_floor(player);

	if (difference)
	{
		if (difference <= 0)
		{
			player_attack_land(effect_look, player);
			return;
		}
		player->z_speed -= PIXELS(3) / 8;
	}
	player_attack_end(effect_look, player);
}

/* Puts an attacking player on the floor at a stop. */
void player_attack_land(uint16_t effect_look, struct object *player)
{
	player_stop_on_floor(player);
	player_attack_end(effect_look, player);
}

/* Ends an attack move when its animation does, a team's its own way. */
void player_attack_end(uint16_t effect_look, struct object *player)
{
	if (player->player.teamed >= 0)
	{
		player_end_on_animation(effect_look, player);
		return;
	}
	if (!(player->animation_flags & ANIMATION_ENDED))
	{
		player_team_go_on(effect_look, player);
		return;
	}
	player->damage = 0;
	player->attack = HIT_NONE;
	if (player->player.player_state != PLAYER_ATTACK_FALL)
	{
		if (player->z <= player->floor_z)
		{
			player_team_together(player);
			return;
		}
		player_team_start_fall(player);
		return;
	}
	int16_t floor = player->floor_z;
	if (player->z <= floor)
	{
		player->z = floor;
		player->z_fraction = 0;
		player->z_speed = 0;
		player->x_speed = 0;
	}
	player->y_speed = 0;
	struct object *teammate = player_partner_of(player);
	player->player.player_state = PLAYER_TEAM_THROWN;
	player->player.state_timer = 3;
	teammate->player.player_state = PLAYER_ATTACK_FALL_2;
	player->animation = ANIMATION_RESTART | 121;
	teammate->animation = ANIMATION_RESTART | 121;
	player->damage = 8;
	player->attack = HIT_FLINCH;
	player->z = teammate->z + 56;
	uint16_t x_speed = PIXELS(8);
	uint8_t facing_left_bit = player->attributes & OBJECT_FACES_LEFT;
	if (facing_left_bit != 0)
		x_speed = -PIXELS(8);
	player->x_speed = x_speed;
	player->y_speed = 0;
	player->z_speed = 0;
	teammate->attributes = (teammate->attributes & (OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | facing_left_bit;
	player_team_release(teammate, player);
	teammate->flags = player->flags;
	player_take_touches(x_speed, player);
}

/* When the animation ends (an attack, lifting something), faces the way it attacked and goes back to
   standing or falling. */
void player_end_on_animation(uint16_t effect_look, struct object *player)
{
	if (!(player->animation_flags & ANIMATION_ENDED))
	{
		player_take_touches(effect_look, player);
		return;
	}
	player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | player->player.attack_facing;
	player_back_to_stand(effect_look, player);
}

/* Ends the state: the player dies with no life left, else stands or falls. */
void player_end_state(uint16_t effect_look, struct object *player)
{
	if (player->vitality == 0)
	{
		player_die(player);
		return;
	}
	player_back_to_stand(effect_look, player);
}

/* Back to standing or falling, its attack box off, turned round when its reaction flipped it. */
void player_back_to_stand(uint16_t effect_look, struct object *player)
{
	if (player->player.status & 0x80)
	{
		player->attributes ^= OBJECT_FACES_LEFT;
		player->player.status = 0;
	}
	player->flags = (player->flags & ~OBJECT_ATTACKING) | OBJECT_HITTABLE;
	player->box_dx = 0;
	player->damage = 0;
	player->attack = HIT_NONE;
	if (player->z <= player->floor_z)
	{
		player_land(player);
		return;
	}
	player_start_fall(effect_look, player);
}

/* Flung toward the back of the stage: flies up and back until it hits the back line, with a thud and its
   voice. */
void player_flung_back(struct object *player)
{
	player->x_speed = PIXELS(1);
	player->z_speed = PIXELS(5);
	player_check_screen_edges(player);
	player->y_speed = -PIXELS(6);
	if (player->y >= 152)
	{
		player_keep_life(player);
		return;
	}
	player_play_voice(player, VOICE_FLUNG);
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player_stop(player);
	player->y = 152;
	player->player.player_state = PLAYER_STUCK_ON_BACK;
	player->player.state_timer = 16;
	player_stuck_on_back(player);
}

/* Hangs against the back for 16 frames, then starts sliding down. */
void player_stuck_on_back(struct object *player)
{
	if (--player->player.state_timer != 0)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = -PIXELS(1) / 2;
	player->player.player_state = PLAYER_SLIDE_DOWN_BACK;
	player->player.state_timer = 16;
	player_slide_down_back(player);
}

/* Slides down the back for 16 frames, then stops. */
void player_slide_down_back(struct object *player)
{
	if (--player->player.state_timer != 0)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->player.player_state = PLAYER_PEEL_OFF_BACK;
	player->player.state_timer = 16;
	player_peel_off_back(player);
}

/* After 16 frames more, the player drops off the back. */
void player_peel_off_back(struct object *player)
{
	if (--player->player.state_timer != 0)
	{
		player_keep_life(player);
		return;
	}
	player_set_state(PLAYER_DROP_AFTER_CRASH, 16, player, ANIMATION_RESTART | 94);
}

/* Squashed flat: waits on the floor until its animation ends, then lies down. */
void player_squashed(struct object *player)
{
	int16_t floor_z = player->floor_z;

	if (player->z <= floor_z)
	{
		player->z = floor_z;
		player->z_fraction = 0;
		player->z_speed = 0;
		if (player->animation_flags & ANIMATION_ENDED)
		{
			player_lie_down(player);
			return;
		}
	}
	player_keep_life(player);
}

/* A knocked player falls through the air, and crashes into the screen's edge on reaching it. */
static void player_fly_to_edge(struct object *player)
{
	player->z_speed -= PIXELS(3) / 8;
	if (!player_check_screen_edges(player) || player->vitality != 0)
	{
		player_keep_life(player);
		return;
	}
	player_crash_into_edge(player);
}

/* Knocked flying: falls (crashing into the screen's edge), then slides along the floor until its timer
   or speed runs out and lies down. */
void player_knocked_flying(struct object *player)
{
	if (player_next_height_against_floor(player) <= 0)
	{
		player_set_on_floor(player);
		if (--player->player.state_timer != 0 && player->x_speed != 0)
		{
			player->z_speed = 0;
			player->z = player->floor_z;
			player->z_fraction = 0;
			if (!player_check_screen_edges(player))
			{
				player_keep_life(player);
				return;
			}
		}
		player_lie_down(player);
		return;
	}
	player_set_in_air(player);
	player_fly_to_edge(player);
}

/* Waits for the reaction's animation to end, then ends the state (picking up, a blow from the front,
   getting up). */
void player_wait_for_animation(struct object *player)
{
	if (!(player->animation_flags & ANIMATION_ENDED))
	{
		player_keep_life(player);
		return;
	}
	player_end_state(LOOK_LEFT_BY_STATE, player);
}

/* Waits for the animation of a player on the floor to end; one with no life left dies then. True unless the
   player is to get up. */
static bool player_wait_on_the_floor(struct object *player)
{
	if (!(player->animation_flags & ANIMATION_ENDED))
	{
		player_keep_life(player);
		return true;
	}
	if (player->vitality == 0)
	{
		player_die(player);
		return true;
	}
	return false;
}

/* Knocked down: when the animation ends, the player dies if it has no life left, else gets up. */
void player_knocked_down(struct object *player)
{
	if (player_wait_on_the_floor(player))
		return;
	player_set_floor_state(PLAYER_WAIT_FOR_ANIMATION_5, 0, player, ANIMATION_RESTART | 92);
}

/* Lying down: when the animation ends, the player dies if it has no life left, else gets up. */
void player_lying_down(struct object *player)
{
	if (player_wait_on_the_floor(player))
		return;
	player_set_floor_state(PLAYER_WAIT_FOR_ANIMATION_6, 0, player, ANIMATION_RESTART | 93);
}

/* After a crash (into the back, the screen's edge, or a wall when joining): drops to the floor, waits,
   and stands (blinking, when it was joining). */
void player_drop_after_crash(struct object *player)
{
	if (player->player.state_timer != 16)
	{
		if (--player->player.state_timer == 0)
		{
			player_end_state(LOOK_LEFT_BY_STATE, player);
			return;
		}
		player_keep_life(player);
		return;
	}
	if (player_next_height_against_floor(player) > 0)
	{
		player->z_speed = -PIXELS(3);
		player_keep_life(player);
		return;
	}
	if (player->player.player_state == PLAYER_DROP_AFTER_CRASH_2)
	{
		player_entry_land(player);
		return;
	}
	player->player.state_timer--;
	player->z = player->floor_z;
	player->z_fraction = 0;
	player->z_speed = 0;
	player_keep_life(player);
}

/* After a strong blow (a sound and the player's voice): falls to the floor and stands when its 60 frames
   run out. */
void player_stunned(struct object *player)
{
	if (player_next_height_against_floor(player) > 0)
	{
		player->z_speed -= PIXELS(3) / 8;
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->z = player->floor_z;
	player->z_fraction = 0;
	if (--player->player.state_timer == 0)
	{
		player_end_state(LOOK_LEFT_BY_STATE, player);
		return;
	}
	player_keep_life(player);
}

/* Held by an enemy: a blow from the held player frees it; every 60 frames it loses 4 of its life. */
void player_grabbed(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_STATE;
	struct object *grabber = holder_of(player);

	if (player->flags & OBJECT_WAS_HIT)
	{
		uint8_t hit = player->hit;

		if (hit != HIT_NONE && hit < 0x10)
		{
			grabber->grabber.squeeze_step = 2;
			player_play_voice(player, VOICE_HURT);
			if (AFTER(player, 1)->flags == OBJECT_FREE)
			{
				grabber = player_show_hurt_spark(player, grabber);
				effect_look = (KIND_SCREEN_PIECES << 8) | ANIMATION_RESTART | 63;
			}
			player_flash_palette(player);
			player->flags = OBJECT_SHOWN;
			player->player.player_state = PLAYER_GRABBED_AND_HIT;
		}
	}
	if (--player->player.state_timer == 0)
	{
		player_flash_palette(player);
		player->player.state_timer = 60;
		uint8_t life_before = player->vitality;
		player->vitality = life_before - 4;
		if (life_before < 4)
			player->vitality = 0;
	}
	player_struggle(grabber, effect_look, player);
}

/* The player gets free of who holds it and escapes. */
static void player_get_free(struct object *holder, struct object *player, uint16_t effect_look)
{
	player_start_effect(effect_look, player, 13);
	holder->grabber.squeeze_step = 0;
	player->player.hold_presses = 0;
	player->flags = OBJECT_SHOWN;
	player->player.player_state = PLAYER_ESCAPE;
}

/* While held: the player escapes at the stage's end, when its holder is thrown, or after enough presses;
   with no life left it falls down. */
void player_struggle(struct object *holder, uint16_t effect_look, struct object *player)
{
	if (player->vitality == 0)
	{
		player_start_effect(effect_look, player, 13);
		holder_of(player)->grabber.squeeze_step = 0;
		player_fall_down(player);
		return;
	}
	if (ram.players_stop_request || holder->state == ENEMY_REACT)
		player_get_free(holder, player, effect_look);
	else if (player->player.controls_pressed != 0)
	{
		if (--player->player.hold_presses == 0)
			player_get_free(holder, player, effect_look);
	}
	player_keep_life(player);
}

/* Held and hit: waits for its holder's animation to end, then is held again. */
void player_grabbed_and_hit(struct object *player)
{
	struct object *grabber = holder_of(player);

	if (grabber->animation_flags & ANIMATION_ENDED)
	{
		player->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player->player.player_state = PLAYER_HELD;
	}
	player_struggle(grabber, LOOK_LEFT_BY_STATE, player);
}

/* Freed from a hold: standing again. */
void player_escape(struct object *player)
{
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	player->animation = ANIMATION_RESTART;
	player->player.player_state = PLAYER_STAND;
	player_keep_life(player);
}

/* Knocked up into the air: crashes into the screen's edge, or lands on its feet, bounces away, or falls
   down. */
void player_knocked_up(struct object *player)
{
	if (player_next_height_against_floor(player) > 0)
	{
		player_fly_to_edge(player);
		return;
	}
	player->z = player->floor_z;
	player->z_fraction = 0;
	player_set_on_floor(player);
	player->z_speed = 0;
	int8_t x_speed_high = player->x_speed >> 8;
	player->x_speed = 0;
	uint8_t state_value = player->player.player_state;
	if (state_value == PLAYER_KNOCKED_UP)
	{
		int16_t place_x = player->x;

		if (place_x < 320 && place_x > 112)
		{
			state_value = player->x;
			if ((state_value & 1) == PLAYER_STAND)
			{
				player_end_state(LOOK_LEFT_BY_STATE, player);
				return;
			}
		}
	}
	if ((state_value & 2) == PLAYER_STAND)
	{
		player_fall_down(player);
		return;
	}
	int16_t x_speed = PIXELS(4);
	if (x_speed_high == 0)
	{
		player_fall_down(player);
		return;
	}
	if (x_speed_high < 0)
		x_speed = -PIXELS(4);
	player->x_speed = x_speed;
	int8_t time = 32;
	if (player->player.player_state != PLAYER_KNOCKED_UP_2)
		time = 8;
	player_set_floor_state(PLAYER_KNOCKED_FLYING, time, player, ANIMATION_RESTART | 83);
}

/* The player crashes into the screen's edge, with its sound and crash animation. */
void player_crash_into_edge(struct object *player)
{
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player->animation = ANIMATION_RESTART | 86;
	player->player.player_state = PLAYER_CRASHED;
	player->player.state_timer = 32;
	player->z_speed = 0;
	player_keep_life(player);
}

/* The player falls down where it is. */
void player_fall_down(struct object *player)
{
	player->x_speed = 0;
	player_set_floor_state(PLAYER_KNOCKED_DOWN, 0, player, ANIMATION_RESTART | 84);
}

/* Puts the player on the floor and sets its state, timer and animation. */
void player_set_floor_state(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0;
	player_set_state(state, time, player, animation);
}

/* Sets the player's state, timer and animation, clears its height speed, gives its box back to its body,
   and moves it. */
void player_set_state(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->animation = animation;
	player->player.player_state = state;
	player->player.state_timer = time;
	player->z_speed = 0;
	player->player.state_frames = 1;
	player->player.teamed = 0;
	player_reset_box(player);
	player_check_motion(player);
}

/* The player lies down where it is, its count of blows taken cleared. */
void player_lie_down(struct object *player)
{
	player->x_speed = 0;
	player->player.blows_taken = 0;
	player_set_floor_state(PLAYER_LYING_DOWN, 0, player, ANIMATION_RESTART | 85);
}

/* The player's life is gone: drops what it carries and resets the rank's time step; loses a life, or on
   the last one starts the game-over sprite rising above it. */
void player_die(struct object *player)
{
	if (holds_object(player))
		player_let_go(held_object_of(player), player);
	player_stop(player);
	vector_queue_sound(SOUND_PLAYER_DIES);
	ram.rank_time_step = 0;
	if (running_player_values()->lives != 1)
	{
		player->animation = ANIMATION_RESTART | 95;
		player->player.player_state = PLAYER_LOSE_LIFE;
		player->player.state_timer = 120;
		player_keep_life(player);
		return;
	}
	running_player_values()->grab_hints = 0;
	player->animation = ANIMATION_RESTART | 78;
	player_start_effect((KIND_BART << 8) | ANIMATION_RESTART | 96, player, 11);
	AFTER(player, 1)->x = player->x;
	player->y -= 80;
	AFTER(player, 1)->y = player->y + 16;
	player->z += 80;
	AFTER(player, 1)->z = player->z;
	player->player.player_state = PLAYER_GAME_OVER_START;
	player->player.state_timer = 82;
	player_keep_life(player);
}

/* Takes a life off the player's record and has it join again, the rank's counts cleared. */
static void player_take_life_off(struct object *player)
{
	ram.camera_wait_frames = 0;
	ram.rank_frames = 0;
	running_player_values()->entry_status = 0;
	player->player.status = 0;
	running_player_values()->lives--;
	player_keep_life(player);
}

/* Losing a life: blinks, vanishes, then takes a life off its record, clears the rank's counts and has it
   join again. */
void player_lose_life(struct object *player)
{
	if (--player->player.state_timer == 0)
	{
		player_take_life_off(player);
		return;
	}
	int8_t timer_value = player->player.state_timer;
	if (timer_value == 30)
		player->flags = OBJECT_FREE;
	else if ((int8_t)(timer_value - 30) >= 0 && timer_value < 80)
		player_blink(player);
	player_keep_life(player);
}

/* On the player's last life: when the second sprite's animation ends, gives it its next animation. */
void player_game_over_start(struct object *player)
{
	if (AFTER(player, 1)->animation_flags & ANIMATION_ENDED)
	{
		AFTER(player, 1)->kind = KIND_BART;
		AFTER(player, 1)->animation = ANIMATION_RESTART | 100;
		player->player.player_state++;
	}
	player_blink(player);
	player_keep_life(player);
}

/* During the game over: when the player's timer runs out, gives the second sprite its next animation. */
void player_game_over_rise(struct object *player)
{
	if (--player->player.state_timer == 0)
	{
		AFTER(player, 1)->kind = KIND_BART;
		AFTER(player, 1)->animation = ANIMATION_RESTART | 104;
		player->player.player_state++;
	}
	player_blink(player);
	player_keep_life(player);
}

/* When the second sprite's animation ends, the player and the sprite are gone and its last life is taken
   off. */
void player_game_over_end(struct object *player)
{
	if (!(AFTER(player, 1)->animation_flags & ANIMATION_ENDED))
	{
		player_keep_life(player);
		return;
	}
	running_player_values()->entry_status = 0;
	AFTER(player, 1)->flags = OBJECT_FREE;
	player->flags = OBJECT_FREE;
	player_take_life_off(player);
}

/* Joining with a leap in from the left: rises while its x speed falls off, then falls; a wall on the way
   crashes it. */
void player_jump_in(struct object *player)
{
	player_set_in_air(player);
	player->z_speed += PIXELS(1) / 32;
	player->x_speed -= PIXELS(7) / 16;
	if (player->x_speed < 0)
	{
		player->player.player_state++;
		player->animation = ANIMATION_RESTART | 59;
		player->attributes |= OBJECT_FACES_LEFT;
		player_entry_crash(player);
		return;
	}
	if ((int16_t)player->x >= 114)
	{
		player_entry_crash(player);
		return;
	}
	player_keep_life(player);
}

/* A joining player falls to the floor, after the leap or from above in some scenes, and lands. */
void player_drop_in(struct object *player)
{
	player_set_in_air(player);
	if (player_next_height_against_floor(player) <= 0)
	{
		player_entry_land(player);
		return;
	}
	player->z_speed -= PIXELS(3) / 8;
	int16_t old_x_speed = player->x_speed;
	if (old_x_speed > -PIXELS(3))
		player->x_speed = old_x_speed - PIXELS(3) / 8;
	player_entry_crash(player);
}

/* A joining player that meets a wall crashes into it, with a sound and its crash animation. */
void player_entry_crash(struct object *player)
{
	if (!player_check_screen_edges(player))
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->damage = 0;
	player->attack = HIT_NONE;
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player_set_state(PLAYER_DROP_AFTER_CRASH_2, 32, player, ANIMATION_RESTART | 86);
}

/* A joining player lands: standing, blinking and safe for 120 frames. */
void player_entry_land(struct object *player)
{
	player->x_speed = 0;
	player->z_speed = 0;
	player->z = player->floor_z;
	player->z_fraction = 0;
	player_start_blinking(player);
	player->player.player_state = PLAYER_STAND;
	player->damage = 0;
	player->attack = HIT_NONE;
	player->animation = ANIMATION_RESTART;
	player_keep_life(player);
}

/* State 25: nothing but keeping its life in the record. */
void player_idle(struct object *player)
{
	player_keep_life(player);
}

/* Holds the pose a certain strong blow gave the player until its timer runs out. */
void player_hold_pose(struct object *player)
{
	if (--player->player.state_timer != 0)
	{
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	player_end_state(LOOK_LEFT_BY_STATE, player);
}

/* At a heavy object that takes two: each attack works at it; after 3 the player counts as a worker, so
   it is lifted once two do. A direction or jump lets go. */
void player_work_heavy_object(struct object *player)
{
	if (player->player.controls & JOYSTICK_AND_JUMP)
	{
		set_held_object(player, NO_OBJECT);
		player->player.heavy_object_presses = 0;
		player_set_standing(player);
		return;
	}
	if (player->player.heavy_object_presses >= 3)
	{
		ram.heavy_object_workers++;
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if (!(player->player.controls_pressed & BUTTON_ATTACK))
	{
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	held_object_of(player)->action = 2;
	int16_t effect_look = player_face_heavy_object(player, ANIMATION_RESTART | 73);
	player->player.heavy_object_presses++;
	player_take_touches(effect_look, player);
}

/* A pair just teamed up waits for either's direction or attack to start, with their balloon in the first
   scene; a jump or a stage's end splits them. */
void player_team_ready(struct object *player)
{
	struct object *teammate = player_partner_of(player);

	if (ram.players_stop_request || player->floor_z < player->z)
	{
		player_team_split(teammate, player);
		teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player_stand(player);
		return;
	}
	uint8_t pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
	if (pressed_either & BUTTON_JUMP)
	{
		player_team_split(teammate, player);
		teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player_stand(player);
		return;
	}
	if (!(pressed_either & JOYSTICK_AND_ATTACK))
	{
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if (player->player.team_move_number < 2 && ram.scene == SCENE_STAGE_1)
	{
		AFTER(player, 1)->player.blink_frames = 0;
		player_start_effect((KIND_SPEECH_BALLOONS_2 << 8) | ANIMATION_RESTART, player, 3);
	}
	player->player.voice_timer = 3;
	player->player.player_state = PLAYER_TEAM_START;
	player_team_set_animation(player, ANIMATION_RESTART | 100);
}

/* Starts the team move: 480 frames for both, then moving together. */
void player_team_start(struct object *player)
{
	struct object *teammate = player_partner_of(player);

	player->action = 1;
	player->action_step = 224;
	teammate->action = 1;
	teammate->action_step = 224;
	player_team_resume(player);
}

/* Back to moving together with its partner. */
void player_team_resume(struct object *player)
{
	player_team_together(player);
}

/* The pair moves together on the floor, the partner following; after 480 frames it splits (a
   Marge-and-kid pair attacks first). */
void player_team_together(struct object *player)
{
	player->z = player->floor_z;
	player->z_fraction = 0;
	player_stop(player);
	player->timer = 0;
	player->player.attack_started = 0;
	player->player.player_state = PLAYER_TEAM_MOVE;
	if (player->player.team_move_number == 0)
	{
		player_team_go_on(player->z, player);
		return;
	}
	player_team_set_animation(player, ANIMATION_RESTART | 108);
}

/* The team's animation, from the first of its state's, the move and the character; then
   player_team_go_on. */
void player_team_set_animation(struct object *player, uint8_t animation_base)
{
	ram.team_animation_base = animation_base;
	int8_t animation_entry = team_move_animation_offsets[(uint8_t)player->player.team_move_number * 4 + player->kind];
	if (animation_entry >= 0)
		player->animation = animation_entry + ram.team_animation_base;
	player_team_go_on(LOOK_LEFT_BY_TEAM, player);
}

/* The end of a team's frame: the partner follows, the shadow is one of the two's by chance; when the 480
   frames run out the pair splits, but for move 2, which attacks first. */
void player_team_go_on(uint16_t effect_look, struct object *player)
{
	struct object *teammate = player_partner_of(player);

	player_team_follow(teammate, player);
	uint8_t owner_kind = teammate->kind;
	if (ram.random_number & 0x80)
		owner_kind = player->kind;
	player->shadow_player = owner_kind << 4;
	uint16_t action = (player->action << 8) | player->action_step;
	uint32_t action_halfword = action - 1;
	player->action = action_halfword >> 8;
	player->action_step = action_halfword;
	if (action != 1)
	{
		player_take_touches(effect_look, player);
		return;
	}
	if (player->player.team_move_number == 2)
	{
		player_team_start_attack(player);
		return;
	}
	player_team_split(teammate, player);
	teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(effect_look, player);
}

/* What it holds drops when the players are to stop; otherwise sees to what the player touches. */
static void player_carry_on(const struct xz_offset *carry_offsets, struct object *player, struct object *held)
{
	if (ram.players_stop_request)
	{
		player_drop_held(held, player);
		return;
	}
	player_take_touches(data_place(carry_offsets), player);
}

/* Sets the player's walking or standing animation by what it holds (a weapon's or a carried object's set
   of animations) and carries the object above it, bobbing; at a stage's end what it carries is removed. */
void player_set_animation(const struct xz_offset *carry_offsets, struct object *player, uint8_t base_animation)
{
	struct object *held = held_object_of(player);

	if (held == NO_OBJECT)
	{
		player->animation = base_animation;
		player_take_touches(data_place(carry_offsets), player);
		return;
	}
	if (!holds_object(player))
	{
		uint8_t offset_or_facing = (player->player.held - 3u) << 3;

		player->animation = base_animation + offset_or_facing;
		player_carry_on(carry_offsets, player, held);
		return;
	}
	if (player->kind == KIND_HOMER)
	{
		uint16_t kind = (held->kind << 8) | held->animation;
		uint16_t held_look = kind & ~(ANIMATION_RESTART | 1);

		if (held_look == ((KIND_HIT_SPARKS << 8) | 26))
		{
			player->animation = base_animation + 97;
			player_team_follow(held, player);
			player_carry_on(carry_offsets, player, held);
			return;
		}
	}
	uint8_t animation_offset = (held->kind - 3u) << 3;
	player->animation = base_animation + animation_offset;
	if (!ram.players_stop_request)
	{
		const struct xz_offset *offset = &carry_offsets[(int8_t)(animation_offset + player->kind + player->kind) / 2];
		int8_t dx = offset->dx;
		uint8_t facing_left_bit = player->attributes & OBJECT_FACES_LEFT;

		if (facing_left_bit != 0)
			dx = -dx;
		held->attributes = (held->attributes & ~OBJECT_FACES_LEFT) | facing_left_bit;
		held->x = dx + player->x;
		player->player.status ^= (player->animation_flags & ANIMATION_MARK) >> 1;
		player_place_carried_above(held, player, player->player.status + offset->dz);
		player_take_touches(data_place(offset) + 1, player);
		return;
	}
	if (holds_object(player))
	{
		held_object_of(player)->flags = OBJECT_FREE;
		set_held_object(player, NO_OBJECT);
	}
	player_break_team(player);
}
