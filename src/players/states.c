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
	uint8_t pressed_either = 0, partner_joystick = 0, own_joystick = 0;
	int8_t move_number = 0;
	struct object *teammate = NULL;

	teammate = OBJECT(player->player.partner);
	if (player->floor_z < player->z)
	{
		player_set_in_air(player);
		player->z_speed = 0x600;
		player_team_start_fall(player);
		return;
	}
	pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
	if ((pressed_either & BUTTON_JUMP) != 0u)
	{
		player_team_start_jump(player);
		return;
	}
	player->damage = 0u;
	player->attack = HIT_NONE;
	if ((pressed_either & BUTTON_ATTACK) == 0u)
	{
		if (player->player.team_move_number < 2)
		{
			player_team_walk(teammate, player_walk_velocities, player);
			return;
		}
		partner_joystick = teammate->player.controls & JOYSTICK;
		if (partner_joystick != 0u)
		{
			player_walk(player_walk_velocities, player, partner_joystick);
			return;
		}
		own_joystick = player->player.controls & JOYSTICK;
		if (own_joystick == 0u)
		{
			player_team_stand(data_place(player_walk_velocities), player);
			return;
		}
		player_walk(player_walk_velocities, player, own_joystick);
		return;
	}
	move_number = player->player.team_move_number;
	if (move_number >= 2)
	{
		player_team_start_attack(player);
		return;
	}
	if (move_number == 1u)
	{
		if (--player->player.voice_timer != 0u)
		{
			player_team_run(teammate, player);
			return;
		}
		player->player.voice_timer = 3u;
		if ((player->player.controls_pressed & BUTTON_ATTACK) != 0u)
			vector_queue_sound(VOICE_TEAM_MOVE);
		else if ((teammate->player.controls_pressed & BUTTON_ATTACK) != 0u)
		{
			vector_queue_sound(VOICE_TEAM_MOVE_2);
			player_team_run(teammate, player);
			return;
		}
	}
	player_team_run(teammate, player);
}

/* The team runs, hitting what it touches. */
void player_team_run(struct object *teammate, struct object *player)
{
	player->damage = 4u;
	player->attack = HIT_SEND_FLYING;
	player_team_walk(teammate, team_walk_velocities, player);
}

/* The team walks, at the velocities given, by the joystick of the one that leads or of both, with a
   light hit every 16 frames. */
void player_team_walk(struct object *teammate, const struct velocity *walk_velocities, struct object *player)
{
	uint8_t walk_controls = 0, active_controls = 0;

	if ((ram.frame_count & 0xFu) == 0u)
	{
		player->damage = 4u;
		player->attack = HIT_FLINCH;
	}
	if (player->player.blow_landed != 0u)
		player_show_hit_spark(hit_spark_height, player);
	if (player->player.team_direction < 0)
	{
		active_controls = (player->player.controls | teammate->player.controls) & JOYSTICK_AND_ATTACK;
		walk_controls = active_controls;
		if (active_controls == 0u)
		{
			player_team_stand(data_place(walk_velocities), player);
			return;
		}
		walk_controls &= 0xFu;
		player_walk(walk_velocities, player, walk_controls);
		return;
	}
	ram.team_attack_pressed = (player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK;
	walk_controls = player->player.controls;
	if (player->player.team_direction == 0u)
		walk_controls = teammate->player.controls;
	walk_controls = (walk_controls & ALL_BUT_ATTACK) | ram.team_attack_pressed;
	active_controls = walk_controls & JOYSTICK_AND_ATTACK;
	walk_controls = active_controls;
	if (active_controls == 0u)
	{
		player_team_stand(data_place(walk_velocities), player);
		return;
	}
	walk_controls &= 0xFu;
	player_walk(walk_velocities, player, walk_controls);
}

/* The player standing: jumps, attacks, picks up or uses what it touches, walks by its joystick, gets
   bored after 160 idle frames and, after 32 still frames, offers a team move to a player that touches
   it. */
void player_stand(struct object *player)
{
	uint8_t kind = 0, pressed = 0, state_frames = 0, touched_by = 0, jump_joystick_x = 0, facing_joystick_x = 0, walk_joystick = 0;
	uint16_t weapon_effect = 0, held_3 = 0;
	int16_t x_speed = 0;
	struct object *held = NULL, *picked_up = NULL;

	if (player->floor_z < player->z)
	{
		player->player.player_state = PLAYER_FALL;
		player_set_in_air(player);
		player->z_speed = 0x600;
		player->player.state_frames = 1u;
		player_fall(player);
		return;
	}
	pressed = player->player.controls_pressed;
	if ((pressed & BUTTON_JUMP) != 0u)
	{
		if (player->player.controls_pressed != BUTTONS_ATTACK_JUMP)
		{
			player_set_in_air(player);
			player->player.state_frames = 1u;
			player->player.teamed = 0;
			player_reset_box(player);
			player->player.player_state = PLAYER_JUMP;
			player->player.state_timer = 0;
			player->timer = 2u;
			player->z_speed = 0x780;
			player_jump(player);
			return;
		}
		if (player->player.held == 0u)
		{
			player->z_speed = 0x600;
			player_play_voice(player, VOICE_ATTACK);
			player_set_in_air(player);
			jump_joystick_x = player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT);
			if (jump_joystick_x == 0u)
			{
				player_set_move_stopped(LOOK_LEFT_BY_STATE, player, 0xDu, 0xB9u);
				return;
			}
			x_speed = 0xC0;
			if ((jump_joystick_x & JOYSTICK_LEFT) != 0u)
				x_speed = -0xC0;
			player->x_speed = x_speed;
			player_set_move_stopped(LOOK_LEFT_BY_STATE, player, 0xDu, 0xB9u);
			return;
		}
		if ((player->player.held >> 8) != 0u)
		{
			player_set_in_air(player);
			player->player.state_frames = 1u;
			player->player.teamed = 0;
			player_reset_box(player);
			player->player.player_state = PLAYER_JUMP;
			player->player.state_timer = 0;
			player->timer = 2u;
			player->z_speed = 0x780;
			player_jump(player);
			return;
		}
		weapon_effect = (player->player.held << 8) | 0x80u;
		if (player_start_effect(weapon_effect, player, 0xAu) == 0u)
		{
			player->player.held = 0u;
			player_set_move_on_floor(weapon_effect, player, 0x2Bu, 0xB1u);
			return;
		}
		player_set_in_air(player);
		player->player.state_frames = 1u;
		player->player.teamed = 0;
		player_reset_box(player);
		player->player.player_state = PLAYER_JUMP;
		player->player.state_timer = 0;
		player->timer = 2u;
		player->z_speed = 0x780;
		player_jump(player);
		return;
	}
	if ((pressed & BUTTON_ATTACK) != 0u)
	{
		player->x_speed = 0;
		player->player.attack_facing = player->attributes & OBJECT_FACES_LEFT;
		held = OBJECT(player->player.held);
		if (ADDRESS(held) != 0u)
		{
			player_use_held(held, player);
			return;
		}
		touched_by = player->hit;
		if (touched_by == 0xFEu)
		{
			player->damage = 0u;
			player->attack = HIT_NONE;
			player->player.held = player->hit_by;
			player_face_heavy_object(player, ANIMATION_RESTART | 0x49u);
			player->player.player_state = PLAYER_WORK_HEAVY_OBJECT;
			player_keep_life(player);
			return;
		}
		facing_joystick_x = player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT);
		if (facing_joystick_x != 0u)
		{
			player->attributes = 0u;
			if ((facing_joystick_x & JOYSTICK_LEFT) != 0u)
				player->attributes = OBJECT_FACES_LEFT;
		}
		if (touched_by != 0xFFu)
		{
			player_start_attack(LOOK_LEFT_BY_STATE, player);
			return;
		}
		player->damage = 0u;
		player->attack = HIT_NONE;
		picked_up = OBJECT(player->hit_by);
		if (picked_up->attack != 0xFFu || picked_up->throwable.carrier_kind != 0u)
		{
			player_start_attack(LOOK_LEFT_BY_STATE, player);
			return;
		}
		kind = picked_up->kind;
		if ((int8_t)kind <= 5 || (int8_t)kind >= 9)
		{
			player->player.held = ADDRESS(picked_up);
			picked_up->shadow_player = (picked_up->shadow_player & ~OF_PLAYER) | (player->shadow_player & OF_PLAYER);
		}
		else
			player->player.held = kind;
		vector_queue_sound(SOUND_PLAYER_JUMPS);
		AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFFu) | 0x1400u;
		player->y_speed = 0;
		picked_up->carried = 1u;
		picked_up->parent = ADDRESS(player);
		picked_up->throwable.carrier_kind = player->kind + 1u;
		picked_up->state = 3u;
		player_set_move(player_place_carried(picked_up, carry_offsets_picking_up, player), player, 0x2Fu, 0xBDu);
		return;
	}
	if ((pressed & JOYSTICK) != 0u)
	{
		if (player->player.frames_since_press <= 0xC && player->player.quick_presses < 4u)
			player->player.quick_presses++;
		player->player.frames_since_press = 0;
	}
	walk_joystick = player->player.controls & JOYSTICK;
	if (walk_joystick != 0u)
	{
		player_walk(player_walk_velocities, player, walk_joystick);
		return;
	}
	ram.players_idle_count++;
	state_frames = player->player.state_frames;
	if (state_frames != 0u)
	{
		state_frames++;
		if (state_frames == 0xA0u)
		{
			player_play_voice(player, VOICE_BORED);
			player_show_balloon(LOOK_LEFT_BY_STATE, player, 2u);
			player->animation = ANIMATION_RESTART | 0x2Fu;
			player->player.state_frames = 1u;
			player_take_touches(LOOK_LEFT_BY_STATE, player);
			return;
		}
		held_3 = player->player.held;
		if (held_3 != 0u)
		{
			player_take_touches(held_3, player);
			return;
		}
		if (player->player.teamed != 0x20u)
			player->player.teamed++;
		else
		{
			player->attack = player->kind - 0x80u;
			player->damage = 0u;
			player->box_width = 0x10u;
			player->box_depth = 8u;
		}
		player->player.state_frames = state_frames;
		player_take_touches(held_3, player);
		return;
	}
	player->player.state_frames++;
	player->x_speed = 0;
	player->y_speed = 0;
	player_set_animation(carry_offsets_still, player, ANIMATION_RESTART);
}

/* Walks the player by its joystick: its x and y speeds from the velocities Y points at, its facing (and
   its partner's), the scroll request, and the walking animation, or the team's when teamed up. */
void player_walk(const struct velocity *velocities, struct object *player, uint8_t joystick)
{
	const struct velocity *velocity = NULL;
	uint8_t base_animation = 0, x_speed_high = 0;
	struct object *teammate = NULL;
	int16_t x_speed = 0;

	velocity = &velocities[joystick];
	x_speed = velocity->x_speed;
	x_speed_high = x_speed >> 8;
	player->x_speed = x_speed;
	if (x_speed != 0u)
	{
		ram.walk_facing = x_speed_high & 0x40u;
		player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | ram.walk_facing;
		if (player->player.teamed < 0)
		{
			teammate = OBJECT(player->player.partner);
			teammate->attributes = (teammate->attributes & ~OBJECT_FACES_LEFT) | ram.walk_facing;
		}
	}
	player_request_scroll(velocity, player);
	if (player->player.state_frames != 0u)
	{
		if (player->player.teamed >= 0)
		{
			player->player.state_frames = 0u;
			player->player.teamed = 0;
			player->player.status = 0u;
			player_reset_box(player);
			if ((player->player.controls & JOYSTICK_UP) == 0u)
			{
				player_set_animation(carry_offsets_walking, player, ANIMATION_RESTART | 1u);
				return;
			}
			base_animation = 0x81u + 1u;
			player_set_animation(carry_offsets_walking, player, base_animation);
			return;
		}
		teammate = OBJECT(player->player.partner);
		if (player->player.team_direction >= 0)
		{
			player->player.state_frames = 0u;
			player_team_together(player);
			return;
		}
		if ((player->player.controls & JOYSTICK_AND_ATTACK) == 0u)
		{
			player->player.team_direction = 0;
			teammate->player.team_direction = 1;
		}
		else
		{
			player->player.team_direction = 1;
			teammate->player.team_direction = 0;
		}
		player->player.state_frames = 0u;
		player_team_together(player);
		return;
	}
	if (player->player.teamed < 0)
	{
		player_team_go_on(data_place(velocity) + 2u, player);
		return;
	}
	player->player.teamed = 0;
	player_reset_box(player);
	if ((player->player.controls & JOYSTICK_UP) == 0u)
	{
		player_set_animation(carry_offsets_walking, player, 1u);
		return;
	}
	base_animation = 1u + 1u;
	player_set_animation(carry_offsets_walking, player, base_animation);
}

/* The team stands: no direction held. */
void player_team_stand(uint16_t effect_look, struct object *player)
{
	player->player.state_frames = 1u;
	player->x_speed = 0;
	player->y_speed = 0;
	if (player->player.team_move_number == 0u)
	{
		player->animation_flags |= ANIMATION_HELD;
		player_team_go_on(effect_look, player);
		return;
	}
	player_team_set_animation(player, 0xE8u);
}

/* The team jumps, both together. */
void player_team_start_jump(struct object *player)
{
	player->z_speed = 0x780;
	player_set_in_air(player);
	player->player.state_frames = 1u;
	player->player.player_state = PLAYER_TEAM_JUMP;
	player->player.state_timer = 0;
	player->timer = 0x33u;
	player_team_set_animation(player, 0xF0u);
}

/* A team going up in its jump, steered by both joysticks; the jump goes higher while either holds jump;
   moves 2 and 3 can attack in the air. */
void player_team_jump(struct object *player)
{
	uint16_t effect_look = 0;
	struct object *teammate = NULL;

	teammate = OBJECT(player->player.partner);
	effect_look = player_steer(player, player->player.controls | teammate->player.controls);
	if (player->player.attack_started == 0u && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK) != 0u)
	{
		player_team_start_attack(player);
		return;
	}
	player->player.state_timer++;
	player->z_speed -= 0x40u;
	if (player->z_speed < 0)
	{
		player_team_start_fall(player);
		return;
	}
	if (((player->player.controls | teammate->player.controls) & BUTTON_JUMP) != 0u)
	{
		player_team_go_on(effect_look, player);
		return;
	}
	if (player->player.state_timer > 3)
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
	player_team_set_animation(player, 0xF4u);
}

/* A team falling: lands both on the floor, back to moving together; a team Marge leads bounces first. */
void player_team_fall(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t z_speed_high = 0;
	uint16_t effect_look = 0;
	int16_t floor_z = 0, z_speed = 0, bounce_up_speed = 0;
	struct object *teammate = NULL;

	teammate = OBJECT(player->player.partner);
	effect_look = player_steer(player, player->player.controls | teammate->player.controls);
	if (player->player.attack_started == 0u && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK) != 0u)
	{
		player_team_start_attack(player);
		return;
	}
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		z_speed = player->z_speed - 0x40u;
		if (z_speed > -0x300)
			z_speed -= 0x80;
		player->z_speed = z_speed;
		player_team_go_on(effect_look, player);
		return;
	}
	player->x_speed = 0;
	player->y_speed = 0;
	floor_z = player->floor_z;
	player->z = floor_z;
	teammate->z = floor_z;
	player->z_fraction = 0u;
	teammate->z_fraction = 0u;
	if (player->kind == KIND_MARGE)
	{
		z_speed = player->z_speed >> 1;
		if ((z_speed >> 8) >= -4)
		{
			player->z_speed = 0;
			player_team_resume(player);
			return;
		}
		bounce_up_speed = -z_speed;
		z_speed_high = bounce_up_speed >> 8;
		player->z_speed = bounce_up_speed;
		player->z = floor_z + (int8_t)-z_speed_high;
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
	uint8_t frame_flags = 0;

	frame_flags = player->animation_flags;
	if ((frame_flags & ANIMATION_MARK) == 0u)
	{
		if ((frame_flags & ANIMATION_ENDED) == 0u)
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
	uint8_t base_animation = 0;
	uint16_t effect_look = 0;
	int16_t height_above_floor = 0, new_z_speed = 0;

	effect_look = player_steer(player, player->player.controls);
	if (player->player.attack_started == 0u)
	{
		height_above_floor = player->z - player->floor_z;
		if (height_above_floor > 0x18 && (player->player.controls_pressed & BUTTON_ATTACK) != 0u)
		{
			player_attack_in_air(effect_look, player);
			return;
		}
	}
	player->player.state_timer++;
	new_z_speed = player->z_speed - 0x40u;
	player->z_speed = new_z_speed;
	if (new_z_speed < 0 || ((player->player.controls & BUTTON_JUMP) == 0u && player->player.state_timer > 3))
	{
		player_start_fall(effect_look, player);
		return;
	}
	if (player->z_speed > 0x480)
	{
		player_set_animation(carry_offsets_still, player, ANIMATION_RESTART | 3u);
		return;
	}
	base_animation = 0x83u + 1u;
	player_set_animation(carry_offsets_still, player, base_animation);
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
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint16_t effect_look = 0;
	int16_t z_speed = 0;

	effect_look = player_steer(player, player->player.controls);
	if (player->player.attack_started == 0u && (player->player.controls_pressed & BUTTON_ATTACK) != 0u)
	{
		player_attack_in_air(effect_look, player);
		return;
	}
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_land(player);
		return;
	}
	z_speed = player->z_speed - 0x40u;
	if (z_speed >= 0)
		z_speed -= 0x80;
	player->z_speed = z_speed;
	player_set_animation(carry_offsets_still, player, ANIMATION_RESTART | 5u);
}

/* Puts the player on the floor at a stop and standing. */
void player_land(struct object *player)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player->z_speed = 0;
	player->x_speed = 0;
	player_set_standing(player);
}

/* Stops the player's y speed and sets it standing, with the animation that goes with what it holds. */
void player_set_standing(struct object *player)
{
	player->y_speed = 0;
	player->timer = 0u;
	player->player.attack_started = 0u;
	player->player.state_frames = 1u;
	player->player.teamed = 0;
	player->player.player_state = PLAYER_STAND;
	player_set_animation(carry_offsets_walking, player, ANIMATION_RESTART);
}

/* The team's attack, by its move: on the floor, or falling on them from a jump. */
void player_team_start_attack(struct object *player)
{
	uint8_t animation_base = 0, attack_state = 0;
	int16_t player_z = 0;

	attack_state = team_move_attack_states[(uint8_t)player->player.team_move_number];
	player->player.attack_started = attack_state;
	player->damage = 0xCu;
	player->attack = HIT_SEND_FLYING;
	player_z = player->z;
	if (player->floor_z < player_z)
	{
		player_start_jump_attack(player_z, player);
		animation_base = 0xFCu;
	}
	else
	{
		player->x_speed = 0;
		player->y_speed = 0;
		animation_base = 0xF8u;
	}
	player->player.player_state = attack_state;
	player_team_set_animation(player, animation_base);
}

/* Attack pressed in a jump or fall: uses what the player holds, or starts an attack. */
void player_attack_in_air(uint16_t effect_look, struct object *player)
{
	struct object *held = NULL;

	player->player.attack_facing = player->attributes & OBJECT_FACES_LEFT;
	held = OBJECT(player->player.held);
	if (ADDRESS(held) == 0u)
	{
		player_start_attack(effect_look, player);
		return;
	}
	player_use_held(held, player);
}

/* Uses what the player holds by its kind (4-8): throws a carried object, swings or throws a weapon. */
void player_use_held(struct object *held, struct object *player)
{
	uint8_t held_kind = 0;

	player->player.attack_gravity = 0x40u;
	held_kind = player->player.held;
	if ((player->player.held >> 8) != 0u)
		held_kind = held->kind;
	held_kind -= 4u;
	switch (held_kind & 0x7Fu)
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
	uint16_t held_look = 0, masked_look = 0;

	if (player->kind == KIND_HOMER)
	{
		held_look = ((held->kind << 8) | held->animation);
		masked_look = held_look & ~(ANIMATION_RESTART | 1u);
		if (masked_look == 0x41Au)
		{
			player->player.state_timer = 0;
			player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, 4u, 0xE0u);
			return;
		}
	}
	player_start_throw(player, use_index_2);
}

/* Starts throwing what the player carries, with the state and animation that its kind gives. */
void player_start_throw(struct object *player, uint8_t use_index)
{
	player->player.state_timer = 0;
	player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, use_index + 4u, use_index - 0x50u);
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
	player->player.state_timer = 0x3C;
	player_set_move_with_hit(0x813u, player, use_index + 4u, use_index - 0x50u);
}

/* Starts a slingshot shot, when the player's second sprite is free. */
void player_start_slingshot_shot(struct object *player)
{
	if (AFTER(player, 1)->flags != OBJECT_FREE)
	{
		player_take_touches(LOOK_LEFT_BY_HELD, player);
		return;
	}
	player->player.state_timer = 0x3C;
	player_set_move_on_floor(LOOK_LEFT_BY_HELD, player, 8u, 0xB4u);
}

/* Starts an attack: a jump attack in the air, a dash attack after 4 quick joystick presses (every eighth
   the finisher), or the move is picked next. */
void player_start_attack(uint16_t effect_look, struct object *player)
{
	player->player.jump_attack = 1u;
	player->player.attack_started = 1u;
	if (player->floor_z < player->z)
	{
		player_plain_attack(player);
		return;
	}
	if (player->player.frames_since_press >= 8 || player->player.quick_presses < 4u)
	{
		player->box_width = 0x20u;
		player->box_depth = 0x10u;
		player->player.player_state = PLAYER_CHOOSE_ATTACK;
		player->flags |= OBJECT_ATTACKING;
		player_take_touches(effect_look, player);
		return;
	}
	player->player.quick_presses = 0u;
	if (++player->player.swings >= 8u)
	{
		player->player.swings = 0u;
		player_start_move(0x414u, player, 0xCu, 0xB8u);
		return;
	}
	player_start_move(0x414u, player, 0xBu, 0xB7u);
}

/* With its shout, plays the combo's next move (player_combo_next_moves, player_combo_moves) when the
   swing touches an enemy, turned to it; else a plain swing. */
void player_choose_attack(struct object *player)
{
	uint8_t combo_index = 0, move_number = 0;
	uint16_t hit_object = 0;
	const struct player_move *move_record = NULL;

	player_play_voice(player, VOICE_ATTACK);
	if ((player->flags & OBJECT_WAS_HIT) == 0u)
	{
		player_plain_attack(player);
		return;
	}
	hit_object = player->hit_by;
	if (hit_object < ADDRESS(OBJECT_NUMBER(14)) || hit_object >= ADDRESS(OBJECT_NUMBER(22)))
	{
		player_plain_attack(player);
		return;
	}
	player->attributes &= ~OBJECT_FACES_LEFT;
	if ((int16_t)OBJECT(player->hit_by)->x < (int16_t)player->x)
		player->attributes |= OBJECT_FACES_LEFT;
	combo_index = player->player.combo_step;
	move_number = player_combo_next_moves[combo_index];
	if ((move_number & 0x80u) != 0u)
	{
		move_number = 0u;
		combo_index = 0u;
	}
	player->player.combo_step = combo_index + 1u;
	move_record = &player_combo_moves[move_number];
	player_start_move(move_record->hit, player, move_record->state, move_record->animation);
}

/* A swing that touched no enemy: the first attack, or the second one every third swing or with left or
   right held. */
void player_plain_attack(struct object *player)
{
	if ((player->player.controls & (JOYSTICK_RIGHT | JOYSTICK_LEFT)) == 0u)
	{
		if (++player->player.swings < 3u)
		{
			player_start_move(0x411u, player, 9u, 0xB5u);
			return;
		}
	}
	player->player.swings = 0u;
	player_start_move(0x412u, player, 0xAu, 0xB6u);
}

/* Starts the given attack move with its hit; in the air, its jump version. */
void player_start_move(uint16_t move_hit, struct object *player, uint8_t move, uint8_t animation)
{
	int16_t player_z = 0;

	player_z = player->z;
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
	uint16_t move_hit = 0, rise_speed = 0;
	const uint16_t *cursor = NULL;

	player_play_voice(player, VOICE_ATTACK);
	cursor = player_jump_attack_settings;
	if ((int16_t)(z - player->floor_z) < 0x40)
		cursor += 5;
	move_hit = *cursor;
	player->player.attack_gravity = cursor[1];
	player->flags |= OBJECT_ATTACKING;
	rise_speed = cursor[2];
	cursor += 3;
	player->z_speed = rise_speed;
	if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
		cursor++;
	player->x_speed = *cursor;
	player->box_width = 8u;
	player->box_depth = 4u;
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
	player_set_move_stopped(move_hit, player, move, (move << 8) | (animation + 0x10u));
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
	player->player.state_frames = 1u;
	player->animation_flags = 0u;
	player_attack_fall(effect_look, player);
}

/* The kid of a Marge team attack, thrown: flies on while it has speed, then turns three times and
   stands. */
void player_team_thrown(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_STATE;
	uint8_t x_speed = 0;

	player_set_in_air(player);
	if (player->player.blow_landed != 0u)
		effect_look = player_show_hit_spark(hit_spark_height_in_air, player);
	if (player->x_speed != 0u)
	{
		player_take_touches(effect_look, player);
		return;
	}
	if (--player->player.state_timer == 0u)
	{
		player->player.player_state = PLAYER_STAND;
		player->animation = ANIMATION_RESTART;
		player->damage = 0u;
		player->attack = HIT_NONE;
		player_take_touches(effect_look, player);
		return;
	}
	x_speed = 8u;
	player->attributes ^= OBJECT_FACES_LEFT;
	if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
		x_speed = -x_speed;
	player->x_speed = (player->x_speed & 0xFFu) | (x_speed << 8);
	player_take_touches(effect_look, player);
}

/* The jump kick (both buttons): faces by the joystick, kicks at one moment of the jump, lands and
   stands. */
void player_jump_kick(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t flags = 0, joystick_bits = 0;
	uint16_t effect_look = 0;
	int16_t z_speed = 0;

	joystick_bits = player->player.controls;
	if ((joystick_bits & JOYSTICK_LEFT) != 0u)
		player->attributes = OBJECT_FACES_LEFT;
	if ((joystick_bits & JOYSTICK_RIGHT) != 0u)
		player->attributes = 0u;
	z_speed = player->z_speed - 0x60u;
	player->z_speed = z_speed;
	flags = player->flags;
	if (z_speed != 0x240u)
	{
		effect_look = player_reset_box(player);
		flags &= ~OBJECT_ATTACKING;
	}
	else
	{
		effect_look = 0xC13u;
		player->damage = 0xCu;
		player->attack = HIT_SEND_FLYING;
		player->box_width = 0x10u;
		player->box_dx = 8;
		flags |= OBJECT_ATTACKING;
	}
	player->flags = flags;
	if (player->player.blow_landed != 0u)
		effect_look = player_show_hit_spark(hit_spark_height, player);
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player_take_touches(effect_look, player);
		return;
	}
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player_end_state(effect_look, player);
}

/* Holds the heavy object up with another player until the state timer (15 frames) runs out, then lets it
   fly and stands. */
void player_heave_heavy_object(struct object *player)
{
	struct object *held_object = NULL;

	if (--player->player.state_timer != 0u)
	{
		player_keep_life(player);
		return;
	}
	held_object = OBJECT(player->player.held);
	player->player.held = 0u;
	held_object->state = 4u;
	player_end_state(LOOK_LEFT_BY_STATE, player);
}

/* Throwing a carried throwable object: holds it where the character does and lets it fly at the
   animation's throw frame. */
void player_throw_throwable(struct object *player)
{
	struct object *held_object = NULL;

	held_object = OBJECT(player->player.held);
	if (tile_colour_at(TEXT_AT(49, 0)) != 0u)
	{
		player_attack_fall(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if ((player->animation_flags & ANIMATION_MARK) != 0u)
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
	struct object *held_object = NULL;

	held_object = OBJECT(player->player.held);
	if (tile_colour_at(TEXT_AT(49, 0)) != 0u)
	{
		player_attack_fall(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if ((player->animation_flags & ANIMATION_MARK) != 0u)
	{
		player->player.state_timer++;
		player_release_throw(held_object, player);
		return;
	}
	player_attack_fall(player_place_carried(held_object, carry_offsets_throwing, player), player);
}

/* Lets the carried object fly with a sound, in front, at 4 pixels a frame the way the player faces; the
   player then holds nothing. */
void player_release_throw(struct object *held, struct object *player)
{
	uint16_t throw_speed = 0;

	vector_queue_sound(SOUND_THROW);
	player_place_carried(held, throw_release_offsets, player);
	held->y = player->y;
	held->y_fraction = 0u;
	held->state = 4u;
	player->player.held = 0u;
	throw_speed = 0x400u;
	if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
		throw_speed = 0xFC00u;
	held->x_speed = throw_speed;
	held->y_speed = 0;
	held->z_speed = 0;
	player_attack_fall(throw_speed, player);
}

/* Slingshot shot: at the throw frame a sound and the shot flies as the second sprite; at the end one use
   less, and with none left it is gone. */
void player_slingshot_shot(struct object *player)
{
	uint8_t frame_flags = 0, weapon_uses = 0;

	frame_flags = player->animation_flags;
	if ((frame_flags & ANIMATION_MARK) != 0u)
	{
		vector_queue_sound(SOUND_THROW);
		player_start_effect(0x882u, player, 8u);
		player_attack_fall(0x882u, player);
		return;
	}
	if (frame_flags & ANIMATION_ENDED)
	{
		weapon_uses = AFTER(player, 1)->player.held >> 8;
		AFTER(player, 1)->player.held -= 0x100u;
		if (weapon_uses == 1u)
		{
			player->player.held = 0u;
			player_attack_fall(LOOK_LEFT_BY_STATE, player);
			return;
		}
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
	if ((player->animation_flags & ANIMATION_MARK) != 0u)
		vector_queue_sound(SOUND_PLAYER_SWINGS);
	player_attack_move(player);
}

/* The team attack of Homer and a kid, undone at a stage's end. */
void player_team_attack_homer(struct object *teammate, struct object *player)
{
	if (ram.players_stop_request == 0u)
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
	int8_t animation_number = 0;

	animation_number = player->animation & ~ANIMATION_RESTART;
	if (animation_number < 0x40 || animation_number == 0x7Bu)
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
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0, damage_halfword = 0;

	if (player->player.jump_attack == 0u)
	{
		player->z_speed -= player->player.attack_gravity;
		player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
		if (((below_floor ^ compare_overflow) | at_floor) == 0u)
		{
			player_take_touches(effect_look, player);
			return;
		}
		player->animation_flags = ANIMATION_ENDED;
		player->player.jump_attack = 0u;
		player_attack_land(effect_look, player);
		return;
	}
	if (player->player.blow_landed == 0u)
	{
		if (player->z <= (int16_t)(player->floor_z + 0x1Eu) || (ram.frame_count & 7u) != 0u)
		{
			player->damage = 0u;
			player->attack = HIT_NONE;
			player->z_speed -= player->player.attack_gravity;
			player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
			if (((below_floor ^ compare_overflow) | at_floor) == 0u)
			{
				player_take_touches(effect_look, player);
				return;
			}
			player->animation_flags = ANIMATION_ENDED;
			player->player.jump_attack = 0u;
			player_attack_land(effect_look, player);
			return;
		}
		damage_halfword = player->player.move_hit;
		player->damage = damage_halfword >> 8;
		player->attack = damage_halfword;
		player->z_speed -= player->player.attack_gravity;
		player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
		if (((below_floor ^ compare_overflow) | at_floor) == 0u)
		{
			player_take_touches(effect_look, player);
			return;
		}
		player->animation_flags = ANIMATION_ENDED;
		player->player.jump_attack = 0u;
		player_attack_land(effect_look, player);
		return;
	}
	effect_look = player_show_hit_spark(hit_spark_height_in_air, player);
	player->damage = 0u;
	player->attack = HIT_NONE;
	player->z_speed -= player->player.attack_gravity;
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player_take_touches(effect_look, player);
		return;
	}
	player->animation_flags = ANIMATION_ENDED;
	player->player.jump_attack = 0u;
	player_attack_land(effect_look, player);
}

/* An attack on the floor: at the animation's hit frame gives its hit and its box from
   player_attack_boxes (the team attack has its own), else no box. */
void player_ground_attack(struct object *player)
{
	uint16_t effect_look = LOOK_LEFT_BY_HIT;
	uint8_t state_value = 0;
	uint32_t damage_halfword = 0;

	if (player->player.blow_landed != 0u)
		effect_look = player_show_hit_spark(hit_spark_height, player);
	if ((player->animation_flags & ANIMATION_MARK) == 0u)
	{
		effect_look = player_reset_box(player);
		player->damage = 0u;
		player->attack = HIT_NONE;
		player->flags &= ~OBJECT_ATTACKING;
		player_attack_fall(effect_look, player);
		return;
	}
	damage_halfword = player->player.move_hit;
	player->damage = damage_halfword >> 8;
	player->attack = damage_halfword;
	state_value = player->player.player_state;
	if (state_value == PLAYER_TEAM_ATTACK_HOMER)
	{
		player->box_width = 0x12u;
		player->box_dx = 0x10;
		player_attack_fall(effect_look, player);
		return;
	}
	player->box_width = player_attack_boxes[state_value * 4 + player->kind - 0x18].width;
	player->box_dx = player_attack_boxes[state_value * 4 + player->kind - 0x18].x_offset;
	player->flags |= OBJECT_ATTACKING;
	player_attack_fall(effect_look, player);
}

/* Lets an attacking player fall to the floor, then ends the move when its animation does. */
void player_attack_fall(uint16_t effect_look, struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;

	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (at_floor)
	{
		player_attack_end(effect_look, player);
		return;
	}
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_attack_land(effect_look, player);
		return;
	}
	player->z_speed -= 0x60u;
	player_attack_end(effect_look, player);
}

/* Puts an attacking player on the floor at a stop. */
void player_attack_land(uint16_t effect_look, struct object *player)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player_attack_end(effect_look, player);
}

/* Ends an attack move when its animation does, a team's its own way. */
void player_attack_end(uint16_t effect_look, struct object *player)
{
	uint16_t x_speed = 0;
	int16_t floor = 0;
	struct object *teammate = NULL;
	uint8_t facing_left_bit = 0;

	if (player->player.teamed >= 0)
	{
		player_end_on_animation(effect_look, player);
		return;
	}
	if ((player->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_team_go_on(effect_look, player);
		return;
	}
	player->damage = 0u;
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
	floor = player->floor_z;
	if (player->z <= floor)
	{
		player->z = floor;
		player->z_fraction = 0u;
		player->z_speed = 0;
		player->x_speed = 0;
	}
	player->y_speed = 0;
	teammate = OBJECT(player->player.partner);
	player->player.player_state = PLAYER_TEAM_THROWN;
	player->player.state_timer = 3;
	teammate->player.player_state = 0x36u;
	player->animation = ANIMATION_RESTART | 0x79u;
	teammate->animation = ANIMATION_RESTART | 0x79u;
	player->damage = 8u;
	player->attack = HIT_FLINCH;
	player->z = teammate->z + 0x38u;
	x_speed = 0x800u;
	facing_left_bit = player->attributes & OBJECT_FACES_LEFT;
	if (facing_left_bit != 0u)
		x_speed = 0xF800u;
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
	if ((player->animation_flags & ANIMATION_ENDED) == 0u)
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
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	player_back_to_stand(effect_look, player);
}

/* Back to standing or falling, its attack box off, turned round when its reaction flipped it. */
void player_back_to_stand(uint16_t effect_look, struct object *player)
{
	if ((player->player.status & 0x80u) != 0u)
	{
		player->attributes ^= OBJECT_FACES_LEFT;
		player->player.status = 0u;
	}
	player->flags = (player->flags & ~OBJECT_ATTACKING) | OBJECT_HITTABLE;
	player->box_dx = 0;
	player->damage = 0u;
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
	uint32_t no_crash = 0, blocked_ahead = 0;

	player->x_speed = 0x100;
	player->z_speed = 0x500;
	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	player->y_speed = -0x600;
	if (player->y >= 0x98)
	{
		player_keep_life(player);
		return;
	}
	player_play_voice(player, VOICE_FLUNG);
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player_stop(player);
	player->y = 0x98;
	player->player.player_state = PLAYER_STUCK_ON_BACK;
	player->player.state_timer = 0x10;
	player_stuck_on_back(player);
}

/* Hangs against the back for 16 frames, then starts sliding down. */
void player_stuck_on_back(struct object *player)
{
	if (--player->player.state_timer != 0u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = -0x80;
	player->player.player_state = PLAYER_SLIDE_DOWN_BACK;
	player->player.state_timer = 0x10;
	player_slide_down_back(player);
}

/* Slides down the back for 16 frames, then stops. */
void player_slide_down_back(struct object *player)
{
	if (--player->player.state_timer != 0u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->player.player_state = PLAYER_PEEL_OFF_BACK;
	player->player.state_timer = 0x10;
	player_peel_off_back(player);
}

/* After 16 frames more, the player drops off the back. */
void player_peel_off_back(struct object *player)
{
	if (--player->player.state_timer != 0u)
	{
		player_keep_life(player);
		return;
	}
	player_set_state(PLAYER_DROP_AFTER_CRASH, 0x10u, player, ANIMATION_RESTART | 0x5Eu);
}

/* Squashed flat: waits on the floor until its animation ends, then lies down. */
void player_squashed(struct object *player)
{
	int16_t floor_z = 0;

	floor_z = player->floor_z;
	if (player->z <= floor_z)
	{
		player->z = floor_z;
		player->z_fraction = 0u;
		player->z_speed = 0;
		if (player->animation_flags & ANIMATION_ENDED)
		{
			player_lie_down(player);
			return;
		}
	}
	player_keep_life(player);
}

/* Knocked flying: falls (crashing into the screen's edge), then slides along the floor until its timer
   or speed runs out and lies down. */
void player_knocked_flying(struct object *player)
{
	uint32_t at_floor = 0, no_crash = 0, below_floor = 0, compare_overflow = 0, blocked_ahead = 0;

	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_set_on_floor(player);
		if (--player->player.state_timer == 0u || player->x_speed == 0u)
		{
			player_lie_down(player);
			return;
		}
		player->z_speed = 0;
		player->z = player->floor_z;
		player->z_fraction = 0u;
		player_check_screen_edges(player, &no_crash, &blocked_ahead);
		if (blocked_ahead == 0u)
		{
			player_keep_life(player);
			return;
		}
		player_lie_down(player);
		return;
	}
	player_set_in_air(player);
	player->z_speed -= 0x60u;
	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	if (no_crash)
	{
		player_keep_life(player);
		return;
	}
	player_crash_into_edge(player);
}

/* Waits for the reaction's animation to end, then ends the state (picking up, a blow from the front,
   getting up). */
void player_wait_for_animation(struct object *player)
{
	if ((player->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_keep_life(player);
		return;
	}
	player_end_state(LOOK_LEFT_BY_STATE, player);
}

/* Knocked down: when the animation ends, the player dies if it has no life left, else gets up. */
void player_knocked_down(struct object *player)
{
	if ((player->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_keep_life(player);
		return;
	}
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	player_set_floor_state(0x23u, 0u, player, ANIMATION_RESTART | 0x5Cu);
}

/* Lying down: when the animation ends, the player dies if it has no life left, else gets up. */
void player_lying_down(struct object *player)
{
	if ((player->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_keep_life(player);
		return;
	}
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	player_set_floor_state(0x24u, 0u, player, ANIMATION_RESTART | 0x5Du);
}

/* After a crash (into the back, the screen's edge, or a wall when joining): drops to the floor, waits,
   and stands (blinking, when it was joining). */
void player_drop_after_crash(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;

	if (player->player.state_timer != 0x10u)
	{
		if (--player->player.state_timer == 0u)
		{
			player_end_state(LOOK_LEFT_BY_STATE, player);
			return;
		}
		player_keep_life(player);
		return;
	}
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player->z_speed = -0x300;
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
	player->z_fraction = 0u;
	player->z_speed = 0;
	player_keep_life(player);
}

/* After a strong blow (a sound and the player's voice): falls to the floor and stands when its 60 frames
   run out. */
void player_stunned(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;

	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player->z_speed -= 0x60u;
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->z = player->floor_z;
	player->z_fraction = 0u;
	if (--player->player.state_timer == 0u)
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
	struct object *grabber = NULL;
	uint8_t hit = 0, life_before = 0;

	grabber = OBJECT(player->player.holder);
	if ((player->flags & OBJECT_WAS_HIT) != 0u)
	{
		hit = player->hit;
		if (hit != HIT_NONE && hit < 0x10u)
		{
			grabber->grabber.squeeze_step = 2u;
			player_play_voice(player, VOICE_HURT);
			if (AFTER(player, 1)->flags == OBJECT_FREE)
				player_show_hurt_spark(player, &grabber, &effect_look);
			player_flash_palette(player);
			player->flags = OBJECT_SHOWN;
			player->player.player_state = PLAYER_GRABBED_AND_HIT;
		}
	}
	if (--player->player.state_timer != 0u)
	{
		player_struggle(grabber, effect_look, player);
		return;
	}
	player_flash_palette(player);
	player->player.state_timer = 0x3C;
	life_before = player->vitality;
	player->vitality = life_before - 4u;
	if (life_before < 4u)
		player->vitality = 0u;
	player_struggle(grabber, effect_look, player);
}

/* While held: the player escapes at the stage's end, when its holder is thrown, or after enough presses;
   with no life left it falls down. */
void player_struggle(struct object *holder, uint16_t effect_look, struct object *player)
{
	struct object *holder_object = NULL;

	if (player->vitality == 0u)
	{
		player_start_effect(effect_look, player, 0xDu);
		holder_object = OBJECT(player->player.holder);
		holder_object->grabber.squeeze_step = 0u;
		player_fall_down(player);
		return;
	}
	if (ram.players_stop_request != 0u || holder->state == ENEMY_REACT)
	{
		player_start_effect(effect_look, player, 0xDu);
		holder->grabber.squeeze_step = 0u;
		player->player.hold_presses = 0u;
		player->flags = OBJECT_SHOWN;
		player->player.player_state = PLAYER_ESCAPE;
		player_keep_life(player);
		return;
	}
	if (player->player.controls_pressed != 0u)
	{
		if (--player->player.hold_presses == 0u)
		{
			player_start_effect(effect_look, player, 0xDu);
			holder->grabber.squeeze_step = 0u;
			player->player.hold_presses = 0u;
			player->flags = OBJECT_SHOWN;
			player->player.player_state = PLAYER_ESCAPE;
			player_keep_life(player);
			return;
		}
	}
	player_keep_life(player);
}

/* Held and hit: waits for its holder's animation to end, then is held again. */
void player_grabbed_and_hit(struct object *player)
{
	struct object *grabber = NULL;

	grabber = OBJECT(player->player.holder);
	if ((grabber->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_struggle(grabber, LOOK_LEFT_BY_STATE, player);
		return;
	}
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	player->player.player_state = PLAYER_HELD;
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
	uint32_t at_floor = 0, no_crash = 0, below_floor = 0, compare_overflow = 0, blocked_ahead = 0;
	uint8_t state_value = 0;
	int8_t x_speed_high = 0, time = 0;
	int16_t place_x = 0, x_speed = 0;

	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player->z_speed -= 0x60u;
		player_check_screen_edges(player, &no_crash, &blocked_ahead);
		if (no_crash)
		{
			player_keep_life(player);
			return;
		}
		player_crash_into_edge(player);
		return;
	}
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_set_on_floor(player);
	player->z_speed = 0;
	x_speed_high = player->x_speed >> 8;
	player->x_speed = 0;
	state_value = player->player.player_state;
	if (state_value == 0x18u)
	{
		place_x = player->x;
		if (place_x < 0x140 && place_x > 0x70)
		{
			state_value = player->x;
			if ((state_value & 1u) == 0u)
			{
				player_end_state(LOOK_LEFT_BY_STATE, player);
				return;
			}
		}
	}
	if ((state_value & 2u) == 0u)
	{
		player_fall_down(player);
		return;
	}
	x_speed = 0x400;
	if (x_speed_high == 0u)
	{
		player_fall_down(player);
		return;
	}
	if (x_speed_high < 0)
		x_speed = -0x400;
	player->x_speed = x_speed;
	time = 0x20;
	if (player->player.player_state != PLAYER_KNOCKED_UP_2)
		time = 8;
	player_set_floor_state(0x14u, time, player, ANIMATION_RESTART | 0x53u);
}

/* The player crashes into the screen's edge, with its sound and crash animation. */
void player_crash_into_edge(struct object *player)
{
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player->animation = ANIMATION_RESTART | 0x56u;
	player->player.player_state = PLAYER_CRASHED;
	player->player.state_timer = 0x20;
	player->z_speed = 0;
	player_keep_life(player);
}

/* The player falls down where it is. */
void player_fall_down(struct object *player)
{
	player->x_speed = 0;
	player_set_floor_state(0x15u, 0u, player, ANIMATION_RESTART | 0x54u);
}

/* Puts the player on the floor and sets its state, timer and animation. */
void player_set_floor_state(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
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
	player->player.state_frames = 1u;
	player->player.teamed = 0;
	player_reset_box(player);
	player_check_motion(player);
}

/* The player lies down where it is, its count of blows taken cleared. */
void player_lie_down(struct object *player)
{
	player->x_speed = 0;
	player->player.blows_taken = 0;
	player_set_floor_state(0x16u, 0u, player, ANIMATION_RESTART | 0x55u);
}

/* The player's life is gone: drops what it carries and resets the rank's time step; loses a life, or on
   the last one starts the game-over sprite rising above it. */
void player_die(struct object *player)
{
	struct player_values *player_vars = NULL;
	struct object *held = NULL;

	held = OBJECT(player->player.held);
	if (ADDRESS(held) != 0u && (player->player.held >> 8) != 0u)
	{
		player->player.held = 0u;
		if (held->attack != 0xFEu)
		{
			held->x_speed = 0;
			held->y_speed = 0;
			held->state = 6u;
		}
	}
	player_stop(player);
	vector_queue_sound(SOUND_PLAYER_DIES);
	ram.rank_time_step = 0u;
	if (PLAYER_VALUES(ram.running_player_values)->lives != 1u)
	{
		player->animation = ANIMATION_RESTART | 0x5Fu;
		player->player.player_state = PLAYER_LOSE_LIFE;
		player->player.state_timer = 0x78;
		player_keep_life(player);
		return;
	}
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->grab_hints = 0;
	player->animation = ANIMATION_RESTART | 0x4Eu;
	player_start_effect(0x2E0u, player, 0xBu);
	AFTER(player, 1)->x = player->x;
	player->y -= 0x50;
	AFTER(player, 1)->y = player->y + 0x10u;
	player->z += 0x50;
	AFTER(player, 1)->z = player->z;
	player->player.player_state = PLAYER_GAME_OVER_START;
	player->player.state_timer = 0x52;
	player_keep_life(player);
}

/* Losing a life: blinks, vanishes, then takes a life off its record, clears the rank's counts and has it
   join again. */
void player_lose_life(struct object *player)
{
	int8_t timer_value = 0;
	struct player_values *player_vars = NULL;
	struct player_values *lives_address = NULL;

	if (--player->player.state_timer == 0u)
	{
		ram.camera_wait_frames = 0u;
		ram.rank_frames = 0u;
		player_vars = PLAYER_VALUES(ram.running_player_values);
		player_vars->entry_status = 0u;
		player->player.status = 0u;
		lives_address = PLAYER_VALUES(ram.running_player_values);
		lives_address->lives--;
		player_keep_life(player);
		return;
	}
	timer_value = player->player.state_timer;
	if (timer_value == 0x1Eu)
	{
		player->flags = OBJECT_FREE;
		player_keep_life(player);
		return;
	}
	if ((int8_t)(timer_value - 0x1Eu) < 0 || timer_value >= 0x50)
	{
		player_keep_life(player);
		return;
	}
	player_blink(player);
	player_keep_life(player);
}

/* On the player's last life: when the second sprite's animation ends, gives it its next animation. */
void player_game_over_start(struct object *player)
{
	if (AFTER(player, 1)->animation_flags & ANIMATION_ENDED)
	{
		AFTER(player, 1)->kind = KIND_BART;
		AFTER(player, 1)->animation = ANIMATION_RESTART | 0x64u;
		player->player.player_state++;
	}
	player_blink(player);
	player_keep_life(player);
}

/* During the game over: when the player's timer runs out, gives the second sprite its next animation. */
void player_game_over_rise(struct object *player)
{
	if (--player->player.state_timer == 0u)
	{
		AFTER(player, 1)->kind = KIND_BART;
		AFTER(player, 1)->animation = ANIMATION_RESTART | 0x68u;
		player->player.player_state++;
	}
	player_blink(player);
	player_keep_life(player);
}

/* When the second sprite's animation ends, the player and the sprite are gone and its last life is taken
   off. */
void player_game_over_end(struct object *player)
{
	struct player_values *player_vars = NULL;
	struct player_values *lives_address = NULL;

	if ((AFTER(player, 1)->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_keep_life(player);
		return;
	}
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->entry_status = 0u;
	AFTER(player, 1)->flags = OBJECT_FREE;
	player->flags = OBJECT_FREE;
	ram.camera_wait_frames = 0u;
	ram.rank_frames = 0u;
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->entry_status = 0u;
	player->player.status = 0u;
	lives_address = PLAYER_VALUES(ram.running_player_values);
	lives_address->lives--;
	player_keep_life(player);
}

/* Joining with a leap in from the left: rises while its x speed falls off, then falls; a wall on the way
   crashes it. */
void player_jump_in(struct object *player)
{
	player_set_in_air(player);
	player->z_speed += 8u;
	player->x_speed -= 0x70u;
	if (player->x_speed < 0)
	{
		player->player.player_state++;
		player->animation = ANIMATION_RESTART | 0x3Bu;
		player->attributes |= OBJECT_FACES_LEFT;
		player_entry_crash(player);
		return;
	}
	if ((int16_t)player->x >= 0x72)
	{
		player_entry_crash(player);
		return;
	}
	player_keep_life(player);
}

/* A joining player falls to the floor, after the leap or from above in some scenes, and lands. */
void player_drop_in(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	int16_t old_x_speed = 0;

	player_set_in_air(player);
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_entry_land(player);
		return;
	}
	player->z_speed -= 0x60u;
	old_x_speed = player->x_speed;
	if (old_x_speed <= -0x300)
	{
		player_entry_crash(player);
		return;
	}
	player->x_speed = old_x_speed - 0x60u;
	player_entry_crash(player);
}

/* A joining player that meets a wall crashes into it, with a sound and its crash animation. */
void player_entry_crash(struct object *player)
{
	uint32_t no_crash = 0, blocked_ahead = 0;

	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	if (blocked_ahead == 0u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->damage = 0u;
	player->attack = HIT_NONE;
	vector_queue_sound(SOUND_PLAYER_CRASHES);
	player_set_state(PLAYER_DROP_AFTER_CRASH_2, 0x20u, player, ANIMATION_RESTART | 0x56u);
}

/* A joining player lands: standing, blinking and safe for 120 frames. */
void player_entry_land(struct object *player)
{
	player->x_speed = 0;
	player->z_speed = 0;
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_start_blinking(player);
	player->player.player_state = PLAYER_STAND;
	player->damage = 0u;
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
	if (--player->player.state_timer != 0u)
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
	int16_t effect_look = 0;
	struct object *held_object = NULL;

	if ((player->player.controls & JOYSTICK_AND_JUMP) != 0u)
	{
		player->player.held = 0u;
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
	if ((player->player.controls_pressed & BUTTON_ATTACK) == 0u)
	{
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	held_object = OBJECT(player->player.held);
	held_object->action = 2u;
	effect_look = player_face_heavy_object(player, ANIMATION_RESTART | 0x49u);
	player->player.heavy_object_presses++;
	player_take_touches(effect_look, player);
}

/* A pair just teamed up waits for either's direction or attack to start, with their balloon in the first
   scene; a jump or a stage's end splits them. */
void player_team_ready(struct object *player)
{
	uint8_t pressed_either = 0;
	struct object *teammate = NULL;

	teammate = OBJECT(player->player.partner);
	if (ram.players_stop_request != 0u)
	{
		player_team_split(teammate, player);
		teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player_stand(player);
		return;
	}
	if (player->floor_z < player->z)
	{
		player_team_split(teammate, player);
		teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player_stand(player);
		return;
	}
	pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
	if ((pressed_either & BUTTON_JUMP) != 0u)
	{
		player_team_split(teammate, player);
		teammate->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		player_stand(player);
		return;
	}
	if ((pressed_either & JOYSTICK_AND_ATTACK) == 0u)
	{
		player_take_touches(LOOK_LEFT_BY_STATE, player);
		return;
	}
	if (player->player.team_move_number < 2 && ram.scene == SCENE_STAGE_1)
	{
		AFTER(player, 1)->player.blink_frames = 0u;
		player_start_effect(0xB180u, player, 3u);
	}
	player->player.voice_timer = 3u;
	player->player.player_state = PLAYER_TEAM_START;
	player_team_set_animation(player, 0xE4u);
}

/* Starts the team move: 480 frames for both, then moving together. */
void player_team_start(struct object *player)
{
	struct object *teammate = NULL;

	teammate = OBJECT(player->player.partner);
	player->action = 1u;
	player->action_step = 0xE0u;
	teammate->action = 1u;
	teammate->action_step = 0xE0u;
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
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player->player.attack_started = 0u;
	player->player.player_state = PLAYER_TEAM_MOVE;
	if (player->player.team_move_number == 0u)
	{
		player_team_go_on(player->z, player);
		return;
	}
	player_team_set_animation(player, 0xECu);
}

/* The team's animation, from the first of its state's, the move and the character; then
   player_team_go_on. */
void player_team_set_animation(struct object *player, uint8_t animation_base)
{
	int8_t animation_entry = 0;

	ram.team_animation_base = animation_base;
	animation_entry = team_move_animation_offsets[(uint8_t)player->player.team_move_number * 4 + player->kind];
	if (animation_entry < 0)
	{
		player_team_go_on(LOOK_LEFT_BY_TEAM, player);
		return;
	}
	player->animation = animation_entry + ram.team_animation_base;
	player_team_go_on(LOOK_LEFT_BY_TEAM, player);
}

/* The end of a team's frame: the partner follows, the shadow is one of the two's by chance; when the 480
   frames run out the pair splits, but for move 2, which attacks first. */
void player_team_go_on(uint16_t effect_look, struct object *player)
{
	uint8_t owner_kind = 0;
	struct object *teammate = NULL;
	uint16_t action = 0;
	uint32_t action_halfword = 0;

	teammate = OBJECT(player->player.partner);
	player_team_follow(teammate, player);
	owner_kind = teammate->kind;
	if ((ram.random_number & 0x80u) != 0u)
		owner_kind = player->kind;
	player->shadow_player = owner_kind << 4;
	action = ((player->action << 8) | player->action_step);
	action_halfword = action - 1u;
	player->action = action_halfword >> 8;
	player->action_step = action_halfword;
	if (action != 1u)
	{
		player_take_touches(effect_look, player);
		return;
	}
	if (player->player.team_move_number == 2u)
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

/* Sets the player's walking or standing animation by what it holds (a weapon's or a carried object's set
   of animations) and carries the object above it, bobbing; at a stage's end what it carries is removed. */
void player_set_animation(const struct xz_offset *carry_offsets, struct object *player, uint8_t base_animation)
{
	const struct xz_offset *offset = NULL;
	uint8_t animation = 0, animation_offset = 0, offset_or_facing = 0, facing_left_bit = 0;
	int8_t dx = 0, height = 0;
	struct object *dropped_object = NULL;
	uint16_t kind = 0, held_look = 0;
	struct object *held = NULL;

	animation = base_animation;
	held = OBJECT(player->player.held);
	if (ADDRESS(held) == 0u)
	{
		player->animation = animation;
		player_take_touches(data_place(carry_offsets), player);
		return;
	}
	if ((player->player.held >> 8) == 0u)
	{
		offset_or_facing = (player->player.held - 3u) << 3;
		player->animation = animation + offset_or_facing;
		if (ram.players_stop_request != 0u)
		{
			player_drop_held(held, player);
			return;
		}
		player_take_touches(data_place(carry_offsets), player);
		return;
	}
	if (player->kind == KIND_HOMER)
	{
		kind = ((held->kind << 8) | held->animation);
		held_look = kind & ~(ANIMATION_RESTART | 1u);
		if (held_look == 0x41Au)
		{
			player->animation = animation + 0x61u;
			player_team_follow(held, player);
			if (ram.players_stop_request != 0u)
			{
				player_drop_held(held, player);
				return;
			}
			player_take_touches(data_place(carry_offsets), player);
			return;
		}
	}
	animation_offset = (held->kind - 3u) << 3;
	player->animation = animation + animation_offset;
	if (ram.players_stop_request == 0u)
	{
		offset = &carry_offsets[(int8_t)(animation_offset + player->kind + player->kind) / 2];
		dx = offset->dx;
		facing_left_bit = player->attributes & OBJECT_FACES_LEFT;
		if (facing_left_bit != 0u)
			dx = -dx;
		held->attributes = (held->attributes & ~OBJECT_FACES_LEFT) | facing_left_bit;
		held->x = dx + player->x;
		player->player.status ^= (player->animation_flags & ANIMATION_MARK) >> 1;
		height = player->player.status + offset->dz;
		player_place_carried_above(held, player, height);
		player_take_touches(data_place(offset) + 1u, player);
		return;
	}
	dropped_object = OBJECT(player->player.held);
	if (ADDRESS(dropped_object) != 0u && (player->player.held >> 8) != 0u)
	{
		dropped_object->flags = OBJECT_FREE;
		player->player.held = 0u;
	}
	player_break_team(player);
}
