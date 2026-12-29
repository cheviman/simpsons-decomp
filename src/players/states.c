/**
 *    Name:        players/states.c
 *    Description: the players' states: standing, walking, jumping, attacks, weapons, carrying, team moves, hit reactions, losing a life
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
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
	bool L_038311 = false, L_038314 = false, L_038365 = false, L_03836A = false, L_0384D1 = false, L_0386E1 = false, L_0391EB = false, L_039205 = false, L_039216 = false;
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, joystick_bits = 0, move_number = 0, owner_kind = 0, pressed_either = 0, voice_high = 0, voice_low = 0, walk_controls = 0;
	uint16_t player_z = 0, spark_height = 0, voice_command = 0, walk_velocities = 0;
	struct object *teammate = NULL;
	uint16_t saved_walk_velocities = 0;
	uint8_t animation_entry = 0, partner_joystick = 0, own_joystick = 0, voice_timer = 0, active_controls = 0;
	uint16_t z = 0, action = 0;
	uint32_t action_halfword = 0;

	teammate = OBJECT(player->player.partner);
	z = player->z;
	if ((int16_t)z <= (int16_t)player->floor_z)
	{
		pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
		do
		{
			do
			{
				do
				{
					if (L_039205 || L_0391EB || L_0386E1 || (pressed_either & BUTTON_JUMP) != 0u)
					{
						do
						{
							if (L_0391EB || !L_039205)
							{
								if (L_0391EB || L_0391EB || !L_0386E1)
								{
									if (!L_0391EB)
									{
										if (!L_0391EB)
										{
											player->z_speed = 0x780;
											player_set_in_air(player);
											player->player.state_frames = 1u;
											player->player.player_state = 0x33u;
											player->player.state_timer = 0u;
											player->timer = 0x33u;
											animation_base = 0xF0u;
										}
									}
									L_0391EB = false;
									ram.team_animation_base = animation_base;
									walk_velocities = team_move_animation_offsets_ADDRESS;
									animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
									animation_offset = animation_entry;
								}
							}
							for (;;)
							{
								if (L_039205 || L_039205 || L_0386E1 || (int8_t)animation_entry < 0)
								{
									if (L_039205 || L_039205 || !L_0386E1)
									{
										L_039205 = false;
										teammate = OBJECT(player->player.partner);
										player_team_follow(teammate, player);
										owner_kind = teammate->kind;
									}
									for (;;)
									{
										if (L_039216 || L_0386E1 || (int8_t)ram.random_number >= 0)
										{
											if (L_039216 || !L_0386E1)
											{
												L_039216 = false;
												player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
												action = (((uint32_t)player->action << 8u) | player->action_step);
												action_halfword = action - 1u;
												player->action = (uint8_t)(action_halfword >> 8u);
												player->action_step = (uint8_t)action_halfword;
												if (action != 1u)
												{
													player_take_touches(walk_velocities, player);
													return;
												}
											}
											if (L_0386E1 || player->player.team_move_number == 2u)
											{
												L_0386E1 = false;
												attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
												player->player.attack_started = attack_state;
												player->damage = 0xCu;
												player->attack = 0x13u;
												player_z = player->z;
												if ((int16_t)player->floor_z < (int16_t)player_z)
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
												L_0391EB = true;
											}
											if (!L_0391EB)
											{
												player_team_split(teammate, player);
												teammate->flags = 0xC0u;
												player->x_speed = 0;
												teammate->x_speed = 0;
												player->y_speed = 0;
												teammate->y_speed = 0;
												player_take_touches(walk_velocities, player);
												return;
											}
										}
										if (L_0391EB)
											break;
										owner_kind = player->kind;
										L_039216 = true;
									}
								}
								if (L_0391EB)
									break;
								player->animation = animation_offset + ram.team_animation_base;
								L_039205 = true;
							}
						} while (L_0391EB);
					}
					player->damage = 0u;
					player->attack = 0u;
					walk_velocities = player_walk_velocities_ADDRESS;
					do
					{
						if (L_0384D1 || (pressed_either & BUTTON_ATTACK) == 0u)
						{
							if (L_0384D1 || (int8_t)player->player.team_move_number >= 2)
							{
								if (!L_0384D1)
								{
									partner_joystick = teammate->player.controls & 0xFu;
									joystick_bits = partner_joystick;
									if (partner_joystick != 0u)
									{
										player_walk(walk_velocities, player, joystick_bits);
										return;
									}
									own_joystick = player->player.controls & 0xFu;
									joystick_bits = own_joystick;
									if (own_joystick != 0u)
									{
										player_walk(walk_velocities, player, joystick_bits);
										return;
									}
								}
								L_0384D1 = false;
								player->player.state_frames = 1u;
								player->x_speed = 0;
								player->y_speed = 0;
								if (player->player.team_move_number == 0u)
								{
									player->animation_flags |= 0x40u;
									L_039205 = true;
								}
								if (!L_039205)
								{
									animation_base = 0xE8u;
									L_0391EB = true;
								}
							}
						}
						else
						{
							move_number = player->player.team_move_number;
							L_0386E1 = (int8_t)move_number >= 2;
							if (!L_0386E1)
							{
								L_038314 = move_number != 1u;
								if (!L_038314)
								{
									voice_timer = player->player.voice_timer;
									player->player.voice_timer = voice_timer - 1u;
									L_038314 = voice_timer != 1u;
									if (!L_038314)
									{
										player->player.voice_timer = 3u;
										if ((player->player.controls_pressed & BUTTON_ATTACK) != 0u)
										{
											voice_high = 0x3Fu;
											voice_low = 0x2Au;
											L_038311 = true;
										}
										else
										{
											L_038314 = (teammate->player.controls_pressed & BUTTON_ATTACK) == 0u;
											if (!L_038314)
											{
												voice_high = 0x3Fu;
												voice_low = 0x2Bu;
												L_038311 = true;
											}
										}
										if (!L_038314)
										{
											if (L_038311)
											{
												L_038311 = false;
												voice_command = ((uint32_t)voice_high << 8) | voice_low;
												vector_queue_sound(voice_command);
											}
										}
									}
								}
								player->damage = 4u;
								player->attack = 0x13u;
								walk_velocities = team_walk_velocities_ADDRESS;
							}
						}
						if (L_039205)
							break;
						if (L_0391EB)
							break;
						if (L_0386E1)
							break;
						if ((ram.frame_count & 0xFu) == 0u)
						{
							player->damage = 4u;
							player->attack = 0x11u;
						}
						if (player->player.blow_landed != 0u)
						{
							saved_walk_velocities = walk_velocities;
							spark_height = hit_spark_height_ADDRESS;
							player_show_hit_spark(spark_height, player);
							walk_velocities = saved_walk_velocities;
						}
						for (;;)
						{
							if (L_03836A || (int8_t)player->player.team_direction >= 0)
							{
								if (!L_03836A)
								{
									ram.team_attack_pressed = (player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK;
									walk_controls = player->player.controls;
								}
								for (;;)
								{
									if (L_038365 || L_03836A || player->player.team_direction != 0u)
									{
										if (L_038365 || !L_03836A)
										{
											L_038365 = false;
											walk_controls = (walk_controls & ALL_BUT_ATTACK) | ram.team_attack_pressed;
										}
										L_03836A = false;
										active_controls = walk_controls & JOYSTICK_AND_ATTACK;
										walk_controls = active_controls;
										if (active_controls != 0u)
										{
											walk_controls &= 0xFu;
											player_walk(walk_velocities, player, walk_controls);
											return;
										}
										L_0384D1 = true;
									}
									if (L_0384D1)
										break;
									walk_controls = teammate->player.controls;
									L_038365 = true;
								}
							}
							if (L_0384D1)
								break;
							walk_controls = player->player.controls | teammate->player.controls;
							L_03836A = true;
						}
					} while (L_0384D1);
				} while (L_039205);
			} while (L_0391EB);
		} while (L_0386E1);
	}
	player_set_in_air(player);
	player->z_speed = 0x600;
	player_team_start_fall(player);
}

/* The player standing: jumps, attacks, picks up or uses what it touches, walks by its joystick, gets
   bored after 160 idle frames and, after 32 still frames, offers a team move to a player that touches
   it. */
void player_stand(uint16_t state_handlers, struct object *player)
{
	uint32_t effect_busy = 0;
	uint8_t balloon_kind = 0, base_animation = 0, effect_state = 0, joystick_bits = 0, joystick_x = 0, kind = 0, pressed = 0, state_frames = 0, touched_by = 0;
	uint16_t animation = 0, carry_offsets = 0, command = 0, kind_2 = 0, move_and_animation = 0, velocities = 0, weapon_effect = 0, x_speed = 0;
	struct object *held = NULL, *picked_up = NULL;
	uint8_t effect_low_or_shadow_bits = 0, weapon_effect_kind = 0;
	uint8_t jump_joystick_x = 0, facing_joystick_x = 0, walk_joystick = 0, state_frames_2 = 0;
	uint16_t z = 0, held_3 = 0;
	struct object *held_2 = NULL;

	z = player->z;
	if ((int16_t)player->floor_z < (int16_t)z)
	{
		player->player.player_state = 3u;
		player_set_in_air(player);
		player->z_speed = 0x600;
		player->player.state_frames = 1u;
		player_fall(player);
		return;
	}
	pressed = player->player.controls_pressed;
	if ((pressed & 0x20u) != 0u)
	{
		if (player->player.controls_pressed != 0x30u)
		{
			player_set_in_air(player);
			player->player.state_frames = 1u;
			player->player.teamed = 0u;
			player_reset_box(player);
			player->player.player_state = 2u;
			player->player.state_timer = 0u;
			player->timer = 2u;
			player->z_speed = 0x780;
			player_jump(player);
			return;
		}
		if (player->player.held == 0u)
		{
			player->z_speed = 0x600;
			command = 0x3F20u;
			player_play_voice(player, command);
			player_set_in_air(player);
			jump_joystick_x = player->player.controls & 3u;
			joystick_x = jump_joystick_x;
			if (jump_joystick_x == 0u)
			{
				animation = 0xDB9u;
				player_set_move_stopped(state_handlers, player, animation);
				return;
			}
			x_speed = 0xC0u;
			if ((joystick_x & 1u) != 0u)
				x_speed = 0xFF40u;
			player->x_speed = x_speed;
			animation = 0xDB9u;
			player_set_move_stopped(state_handlers, player, animation);
			return;
		}
		if ((uint8_t)(player->player.held >> 8u) != 0u)
		{
			player_set_in_air(player);
			player->player.state_frames = 1u;
			player->player.teamed = 0u;
			player_reset_box(player);
			player->player.player_state = 2u;
			player->player.state_timer = 0u;
			player->timer = 2u;
			player->z_speed = 0x780;
			player_jump(player);
			return;
		}
		effect_low_or_shadow_bits = 0x80u;
		weapon_effect_kind = (uint8_t)player->player.held;
		weapon_effect = ((uint32_t)weapon_effect_kind << 8) | effect_low_or_shadow_bits;
		effect_state = 0xAu;
		effect_busy = player_start_effect(weapon_effect, player, effect_state);
		if (effect_busy == 0u)
		{
			player->player.held = 0u;
			move_and_animation = 0x2BB1u;
			player_set_move_on_floor(weapon_effect, player, move_and_animation);
			return;
		}
		player_set_in_air(player);
		player->player.state_frames = 1u;
		player->player.teamed = 0u;
		player_reset_box(player);
		player->player.player_state = 2u;
		player->player.state_timer = 0u;
		player->timer = 2u;
		player->z_speed = 0x780;
		player_jump(player);
		return;
	}
	if ((pressed & 0x10u) != 0u)
	{
		player->x_speed = 0;
		player->player.attack_facing = player->attributes & 0x40u;
		held_2 = OBJECT(player->player.held);
		held = held_2;
		if (ADDRESS(held_2) != 0u)
		{
			player_use_held(held, player);
			return;
		}
		touched_by = player->hit;
		if (touched_by == 0xFEu)
		{
			player->damage = 0u;
			player->attack = 0u;
			player->player.held = player->hit_by;
			base_animation = 0xC9u;
			player_face_heavy_object(player, base_animation);
			player->player.player_state = 0x2Cu;
			player_keep_life(player);
			return;
		}
		facing_joystick_x = player->player.controls & 3u;
		joystick_x = facing_joystick_x;
		if (facing_joystick_x != 0u)
		{
			player->attributes = 0u;
			if ((joystick_x & 1u) != 0u)
				player->attributes = 0x40u;
		}
		if (touched_by != 0xFFu)
		{
			player_start_attack(state_handlers, player);
			return;
		}
		player->damage = 0u;
		player->attack = 0u;
		picked_up = OBJECT(player->hit_by);
		if (picked_up->attack != 0xFFu || picked_up->throwable.carrier_kind != 0u)
		{
			player_start_attack(state_handlers, player);
			return;
		}
		kind = picked_up->kind;
		if ((int8_t)kind <= 5 || (int8_t)kind >= 9)
		{
			player->player.held = ADDRESS(picked_up);
			effect_low_or_shadow_bits = player->shadow_player & 0x30u;
			picked_up->shadow_player = (picked_up->shadow_player & 0xCFu) | effect_low_or_shadow_bits;
		}
		else
			player->player.held = kind;
		command = 0x1800u;
		vector_queue_sound(command);
		AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFFu) | 0x1400u;
		player->y_speed = 0;
		picked_up->carried = 1u;
		picked_up->parent = ADDRESS(player);
		picked_up->throwable.carrier_kind = player->kind + 1u;
		picked_up->state = 3u;
		carry_offsets = carry_offsets_picking_up_ADDRESS;
		carry_offsets = player_place_carried(picked_up, carry_offsets, player);
		animation = 0x2FBDu;
		player_set_move(carry_offsets, player, animation);
		return;
	}
	if ((pressed & JOYSTICK) != 0u)
	{
		if ((int8_t)player->player.frames_since_press <= 0xC && player->player.quick_presses < 4u)
			player->player.quick_presses++;
		player->player.frames_since_press = 0u;
	}
	walk_joystick = player->player.controls & JOYSTICK;
	joystick_bits = walk_joystick;
	if (walk_joystick != 0u)
	{
		velocities = player_walk_velocities_ADDRESS;
		player_walk(velocities, player, joystick_bits);
		return;
	}
	ram.players_idle_count++;
	state_frames_2 = player->player.state_frames;
	state_frames = state_frames_2;
	if (state_frames_2 != 0u)
	{
		state_frames++;
		if (state_frames == 0xA0u)
		{
			command = 0x3F10u;
			player_play_voice(player, command);
			balloon_kind = 2u;
			player_show_balloon(state_handlers, player, balloon_kind);
			player->animation = 0xAFu;
			player->player.state_frames = 1u;
			player_take_touches(state_handlers, player);
			return;
		}
		held_3 = player->player.held;
		kind_2 = held_3;
		if (held_3 != 0u)
		{
			player_take_touches(kind_2, player);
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
		player_take_touches(kind_2, player);
		return;
	}
	player->player.state_frames++;
	player->x_speed = 0;
	player->y_speed = 0;
	carry_offsets = carry_offsets_still_ADDRESS;
	base_animation = 0x80u;
	player_set_animation(carry_offsets, player, base_animation);
}

/* Walks the player by its joystick: its x and y speeds from the velocities Y points at, its facing (and
   its partner's), the scroll request, and the walking animation, or the team's when teamed up. */
void player_walk(uint16_t velocities, struct object *player, uint8_t joystick)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, base_animation = 0, owner_kind = 0, team_way = 0, walk_animation = 0, x_speed_high = 0;
	uint16_t carry_offsets = 0, player_z = 0, velocity = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t velocity_record = 0, x_speed = 0, walk_x_speed = 0, action = 0;
	uint32_t action_halfword = 0;

	velocity_record = velocities + (uint8_t)(((uint32_t)joystick << 1) << 1);
	velocity = velocity_record + 2u;
	x_speed = VELOCITY(velocity_record)->x_speed;
	x_speed_high = (uint8_t)(x_speed >> 8);
	walk_x_speed = ((uint32_t)x_speed_high << 8) | (uint8_t)x_speed;
	player->x_speed = walk_x_speed;
	if (walk_x_speed != 0u)
	{
		ram.walk_facing = x_speed_high & 0x40u;
		player->attributes = (player->attributes & 0xBFu) | ram.walk_facing;
		if ((int8_t)player->player.teamed < 0)
		{
			teammate = OBJECT(player->player.partner);
			teammate->attributes = (teammate->attributes & 0xBFu) | ram.walk_facing;
		}
	}
	player_request_scroll(velocity, player);
	if (player->player.state_frames != 0u)
	{
		if ((int8_t)player->player.teamed >= 0)
		{
			player->player.state_frames = 0u;
			player->player.teamed = 0u;
			player->player.status = 0u;
			player_reset_box(player);
			walk_animation = 0x81u;
			carry_offsets = carry_offsets_walking_ADDRESS;
			if ((player->player.controls & JOYSTICK_UP) == 0u)
			{
				base_animation = walk_animation;
				player_set_animation(carry_offsets, player, base_animation);
				return;
			}
			base_animation = (uint8_t)(walk_animation + 1u);
			player_set_animation(carry_offsets, player, base_animation);
			return;
		}
		teammate = OBJECT(player->player.partner);
		if ((int8_t)player->player.team_direction >= 0)
		{
			player->player.state_frames = 0u;
			player_team_together(player);
			return;
		}
		team_way = 1u;
		if ((player->player.controls & JOYSTICK_AND_ATTACK) == 0u)
		{
			player->player.team_direction = 0u;
			teammate->player.team_direction = team_way;
		}
		else
		{
			player->player.team_direction = team_way;
			teammate->player.team_direction = 0u;
		}
		player->player.state_frames = 0u;
		player_team_together(player);
		return;
	}
	if ((int8_t)player->player.teamed >= 0)
	{
		player->player.teamed = 0u;
		player_reset_box(player);
		walk_animation = 1u;
		carry_offsets = carry_offsets_walking_ADDRESS;
		if ((player->player.controls & JOYSTICK_UP) == 0u)
		{
			base_animation = walk_animation;
			player_set_animation(carry_offsets, player, base_animation);
			return;
		}
		base_animation = (uint8_t)(walk_animation + 1u);
		player_set_animation(carry_offsets, player, base_animation);
		return;
	}
	for (;;)
	{
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(velocity, player);
			return;
		}
		if (player->player.team_move_number != 2u)
			break;
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
		ram.team_animation_base = animation_base;
		velocity = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry < 0)
			continue;
		player->animation = animation_offset + ram.team_animation_base;
	}
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(velocity, player);
}

/* A team going up in its jump, steered by both joysticks; the jump goes higher while either holds jump;
   moves 2 and 3 can attack in the air. */
void player_team_jump(struct object *player)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, joystick = 0, owner_kind = 0;
	uint16_t player_z = 0, velocity = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t z_speed = 0, new_z_speed = 0, slowed_z_speed = 0, action = 0;
	uint32_t action_halfword = 0, action_halfword_2 = 0;

	teammate = OBJECT(player->player.partner);
	joystick = player->player.controls | teammate->player.controls;
	velocity = player_steer(player, joystick);
	if (player->player.attack_started != 0u || (int8_t)player->player.team_move_number < 2 || ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK) == 0u)
	{
		player->player.state_timer++;
		z_speed = player->z_speed;
		new_z_speed = z_speed - 0x40u;
		slowed_z_speed = new_z_speed;
		player->z_speed = slowed_z_speed;
		if ((int16_t)slowed_z_speed < 0 || (((player->player.controls | teammate->player.controls) & BUTTON_JUMP) == 0u && (int8_t)player->player.state_timer > 3))
		{
			player_team_start_fall(player);
			return;
		}
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(velocity, player);
			return;
		}
		if (player->player.team_move_number != 2u)
		{
			player_team_split(teammate, player);
			teammate->flags = 0xC0u;
			player->x_speed = 0;
			teammate->x_speed = 0;
			player->y_speed = 0;
			teammate->y_speed = 0;
			player_take_touches(velocity, player);
			return;
		}
	}
	do
	{
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
		ram.team_animation_base = animation_base;
		velocity = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry >= 0)
			player->animation = animation_offset + ram.team_animation_base;
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword_2 = action - 1u;
		player->action = (uint8_t)(action_halfword_2 >> 8u);
		player->action_step = (uint8_t)action_halfword_2;
		if (action != 1u)
		{
			player_take_touches(velocity, player);
			return;
		}
	} while (player->player.team_move_number == 2u);
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(velocity, player);
}

/* Starts the team's fall (state 34) with its falling animation. */
void player_team_start_fall(struct object *player)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, owner_kind = 0;
	uint16_t animation_offsets = 0, player_z = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t action = 0;
	uint32_t action_halfword = 0;

	player->player.player_state = 0x34u;
	animation_base = 0xF4u;
	for (;;)
	{
		ram.team_animation_base = animation_base;
		animation_offsets = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry >= 0)
			player->animation = animation_offset + ram.team_animation_base;
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(animation_offsets, player);
			return;
		}
		if (player->player.team_move_number != 2u)
			break;
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
	}
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(animation_offsets, player);
}

/* A team falling: lands both on the floor, back to moving together; a team Marge leads bounces first. */
void player_team_fall(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, joystick = 0, owner_kind = 0, z_speed_high = 0, z_speed_low = 0;
	uint16_t floor_z = 0, player_z = 0, velocity = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t z_speed = 0, bounce_z_speed = 0, bounce_up_speed = 0, z_speed_2 = 0, new_z_speed = 0, faster_z_speed = 0, action = 0;
	uint32_t action_halfword = 0, action_halfword_2 = 0;

	teammate = OBJECT(player->player.partner);
	joystick = player->player.controls | teammate->player.controls;
	velocity = player_steer(player, joystick);
	if (player->player.attack_started != 0u || (int8_t)player->player.team_move_number < 2 || ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK) == 0u)
	{
		player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
		if ((below_floor ^ compare_overflow) | at_floor)
		{
			player->x_speed = 0;
			player->y_speed = 0;
			floor_z = player->floor_z;
			player->z = floor_z;
			teammate->z = floor_z;
			player->z_fraction = 0u;
			teammate->z_fraction = 0u;
			if (player->kind == 0u)
			{
				z_speed = player->z_speed;
				bounce_z_speed = (int16_t)z_speed >> 1;
				z_speed_high = (uint8_t)(bounce_z_speed >> 8);
				z_speed_low = (uint8_t)bounce_z_speed;
				if ((int8_t)z_speed_high >= -4)
				{
					player->z_speed = 0;
					player_team_resume(player);
					return;
				}
				bounce_up_speed = 0u - (((uint32_t)z_speed_high << 8) | z_speed_low);
				z_speed_high = (uint8_t)(bounce_up_speed >> 8);
				player->z_speed = ((uint32_t)z_speed_high << 8) | (uint8_t)bounce_up_speed;
				player->z = floor_z + (int8_t)(0u - z_speed_high);
				player_team_start_fall(player);
				return;
			}
			player_set_on_floor(player);
			player->z_speed = 0;
			player_team_resume(player);
			return;
		}
		z_speed_2 = player->z_speed;
		new_z_speed = z_speed_2 - 0x40u;
		z_speed_high = (uint8_t)(new_z_speed >> 8);
		z_speed_low = (uint8_t)new_z_speed;
		if ((int16_t)(((uint32_t)z_speed_high << 8) | z_speed_low) > -0x300)
		{
			faster_z_speed = (((uint32_t)z_speed_high << 8) | z_speed_low) - 0x80u;
			z_speed_high = (uint8_t)(faster_z_speed >> 8);
			z_speed_low = (uint8_t)faster_z_speed;
		}
		player->z_speed = ((uint32_t)z_speed_high << 8) | z_speed_low;
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(velocity, player);
			return;
		}
		if (player->player.team_move_number != 2u)
		{
			player_team_split(teammate, player);
			teammate->flags = 0xC0u;
			player->x_speed = 0;
			teammate->x_speed = 0;
			player->y_speed = 0;
			teammate->y_speed = 0;
			player_take_touches(velocity, player);
			return;
		}
	}
	do
	{
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
		ram.team_animation_base = animation_base;
		velocity = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry >= 0)
			player->animation = animation_offset + ram.team_animation_base;
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword_2 = action - 1u;
		player->action = (uint8_t)(action_halfword_2 >> 8u);
		player->action_step = (uint8_t)action_halfword_2;
		if (action != 1u)
		{
			player_take_touches(velocity, player);
			return;
		}
	} while (player->player.team_move_number == 2u);
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(velocity, player);
}

/* Throwing its weapon away (both buttons with a weapon in hand): sound 19 at the throw, back to standing
   when the animation ends. */
void player_throw_weapon_away(uint16_t kind, struct object *player)
{
	uint8_t frame_flags = 0;
	uint16_t command = 0;

	frame_flags = player->animation_flags;
	if ((frame_flags & 2u) == 0u)
	{
		if ((frame_flags & 1u) == 0u)
		{
			player_take_touches(kind, player);
			return;
		}
		player_end_state(kind, player);
		return;
	}
	command = 0x1900u;
	vector_queue_sound(command);
	player_take_touches(kind, player);
}

/* The player going up in its jump, steered by its joystick: higher while jump is held, an attack once 24
   above the floor, the fall once it stops rising. */
void player_jump(struct object *player)
{
	uint8_t base_animation = 0, controls = 0, jump_animation = 0;
	uint16_t carry_offsets = 0, velocity = 0;
	uint16_t z = 0, height_above_floor = 0, z_speed = 0, new_z_speed = 0, slowed_z_speed = 0;

	controls = player->player.controls;
	velocity = player_steer(player, controls);
	if (player->player.attack_started == 0u)
	{
		z = player->z;
		height_above_floor = z - player->floor_z;
		if ((int16_t)height_above_floor > 0x18 && (player->player.controls_pressed & BUTTON_ATTACK) != 0u)
		{
			player_attack_in_air(velocity, player);
			return;
		}
	}
	player->player.state_timer++;
	z_speed = player->z_speed;
	new_z_speed = z_speed - 0x40u;
	slowed_z_speed = new_z_speed;
	player->z_speed = slowed_z_speed;
	if ((int16_t)slowed_z_speed < 0 || ((player->player.controls & BUTTON_JUMP) == 0u && (int8_t)player->player.state_timer > 3))
	{
		player_start_fall(velocity, player);
		return;
	}
	jump_animation = 0x83u;
	carry_offsets = carry_offsets_still_ADDRESS;
	if (player->z_speed > 0x480)
	{
		base_animation = jump_animation;
		player_set_animation(carry_offsets, player, base_animation);
		return;
	}
	base_animation = (uint8_t)(jump_animation + 1u);
	player_set_animation(carry_offsets, player, base_animation);
}

/* Puts the player in its falling state (03). */
void player_start_fall(uint16_t kind, struct object *player)
{
	player->player.player_state = 3u;
	player_take_touches(kind, player);
}

/* The player falling, steered by its joystick and able to attack, until it lands. */
void player_fall(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t base_animation = 0, controls = 0, z_speed_high = 0, z_speed_low = 0;
	uint16_t carry_offsets = 0, velocity = 0;
	uint16_t z_speed = 0, new_z_speed = 0, faster_z_speed = 0;

	controls = player->player.controls;
	velocity = player_steer(player, controls);
	if (player->player.attack_started == 0u && (player->player.controls_pressed & BUTTON_ATTACK) != 0u)
	{
		player_attack_in_air(velocity, player);
		return;
	}
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_land(player);
		return;
	}
	z_speed = player->z_speed;
	new_z_speed = z_speed - 0x40u;
	z_speed_high = (uint8_t)(new_z_speed >> 8);
	z_speed_low = (uint8_t)new_z_speed;
	if ((int16_t)new_z_speed >= 0)
	{
		faster_z_speed = (((uint32_t)z_speed_high << 8) | z_speed_low) - 0x80u;
		z_speed_high = (uint8_t)(faster_z_speed >> 8);
		z_speed_low = (uint8_t)faster_z_speed;
	}
	player->z_speed = ((uint32_t)z_speed_high << 8) | z_speed_low;
	carry_offsets = carry_offsets_still_ADDRESS;
	base_animation = 0x85u;
	player_set_animation(carry_offsets, player, base_animation);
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

/* Stops the player's y speed and sets it standing (state 00, animation 80 by what it holds). */
void player_set_standing(struct object *player)
{
	uint8_t base_animation = 0;
	uint16_t carry_offsets = 0;

	player->y_speed = 0;
	player->timer = 0u;
	player->player.attack_started = 0u;
	player->player.state_frames = 1u;
	player->player.teamed = 0u;
	player->player.player_state = 0u;
	carry_offsets = carry_offsets_walking_ADDRESS;
	base_animation = 0x80u;
	player_set_animation(carry_offsets, player, base_animation);
}

/* Attack pressed in a jump or fall: uses what the player holds, or starts an attack. */
void player_attack_in_air(uint16_t kind, struct object *player)
{
	struct object *held = NULL;
	struct object *held_2 = NULL;

	player->player.attack_facing = player->attributes & 0x40u;
	held_2 = OBJECT(player->player.held);
	held = held_2;
	if (ADDRESS(held_2) == 0u)
	{
		player_start_attack(kind, player);
		return;
	}
	player_use_held(held, player);
}

/* Uses what the player holds by its kind (4-8): throws a carried object, swings or throws a weapon. */
void player_use_held(struct object *held, struct object *player)
{
	uint8_t held_kind = 0, use_index = 0, use_index_2 = 0;
	uint16_t use_handlers = 0;

	player->player.attack_gravity = 0x40u;
	held_kind = (uint8_t)player->player.held;
	if ((uint8_t)(player->player.held >> 8u) != 0u)
		held_kind = held->kind;
	held_kind -= 4u;
	use_index = held_kind;
	use_handlers = player_use_held_by_kind_ADDRESS;
	switch ((int8_t)(uint8_t)((uint32_t)held_kind << 1))
	{
	case 0:
		use_index_2 = use_index;
		player_start_throw_kind_4(held, use_handlers, player, use_index_2);
		return;
	case 2:
		use_index_2 = use_index;
		player_start_throw(use_handlers, player, use_index_2);
		return;
	case 4:
		use_index_2 = use_index;
		player_start_swing_6(player, use_index_2);
		return;
	case 6:
		use_index_2 = use_index;
		player_start_swing(player, use_index_2);
		return;
	case 8:
		player_start_throw_weapon_8(use_handlers, player);
		return;
	}
}

/* Starts throwing a carried kind-4 object (state 04), with Homer's own animation E0 for the kind-04
   object showing animation 1A. */
void player_start_throw_kind_4(struct object *held, uint16_t use_handlers, struct object *player, uint8_t use_index_2)
{
	uint8_t use_index = 0, use_index_3 = 0;
	uint16_t move_and_animation = 0;
	uint8_t saved_use_index = 0;
	uint16_t held_look = 0, masked_look = 0;

	use_index = (uint8_t)use_index_2;
	if (player->kind == 1u)
	{
		saved_use_index = use_index;
		held_look = (((uint32_t)held->kind << 8u) | held->animation);
		masked_look = ((uint32_t)(held_look >> 8) << 8) | (held_look & 0x7Eu);
		use_index = saved_use_index;
		if (masked_look == 0x41Au)
		{
			player->player.state_timer = 0u;
			move_and_animation = 0x4E0u;
			player_set_move_on_floor(use_handlers, player, move_and_animation);
			return;
		}
	}
	use_index_3 = use_index;
	player_start_throw(use_handlers, player, use_index_3);
}

/* Starts throwing what it carries: the state its kind gives (04 or 05) with animation B0 plus the kind
   less 4. */
void player_start_throw(uint16_t use_handlers, struct object *player, uint16_t use_index)
{
	player->player.state_timer = 0u;
	use_index = ((uint32_t)(uint8_t)(use_index + 4u) << 8) | (uint8_t)(use_index - 0x50u);
	player_set_move_on_floor(use_handlers, player, use_index);
}

/* Starts swinging weapon 6, with its sound (6A). */
void player_start_swing_6(struct object *player, uint8_t use_index_2)
{
	uint8_t use_index = 0;
	uint16_t command = 0;
	uint8_t saved_use_index = 0;

	saved_use_index = use_index_2;
	command = 0x6A00u;
	vector_queue_sound(command);
	use_index = saved_use_index;
	player_start_swing(player, use_index);
}

/* Starts swinging its weapon (6 or 7): the state and animation by its kind, hit 0813. */
void player_start_swing(struct object *player, uint16_t use_index)
{
	uint16_t move_hit = 0;

	player->player.state_timer = 0x3Cu;
	move_hit = 0x813u;
	use_index = ((uint32_t)(uint8_t)(use_index + 4u) << 8) | (uint8_t)(use_index - 0x50u);
	player_set_move_with_hit(move_hit, player, use_index);
}

/* Starts throwing weapon 8 (state 08, animation B4) when its second sprite is free. */
void player_start_throw_weapon_8(uint16_t use_handlers, struct object *player)
{
	uint16_t move_and_animation = 0;

	if (AFTER(player, 1)->flags != 0u)
	{
		player_take_touches(use_handlers, player);
		return;
	}
	player->player.state_timer = 0x3Cu;
	move_and_animation = 0x8B4u;
	player_set_move_on_floor(use_handlers, player, move_and_animation);
}

/* Starts an attack: in the air a jump attack; after 4 quick presses of the joystick a dash attack (move
   0B, every eighth one 0C); else state 29, which picks the move. */
void player_start_attack(uint16_t kind, struct object *player)
{
	uint16_t move_and_animation = 0, move_hit = 0;

	player->player.jump_attack = 1u;
	player->player.attack_started = 1u;
	if ((int16_t)player->floor_z < (int16_t)player->z)
	{
		player_plain_attack(player);
		return;
	}
	if ((int8_t)player->player.frames_since_press >= 8 || player->player.quick_presses < 4u)
	{
		player->box_width = 0x20u;
		player->box_depth = 0x10u;
		player->player.player_state = 0x29u;
		player->flags |= 2u;
		player_take_touches(kind, player);
		return;
	}
	player->player.quick_presses = 0u;
	move_hit = 0x414u;
	player->player.swings++;
	if (player->player.swings >= 8u)
	{
		player->player.swings = 0u;
		move_hit = 0x414u;
		move_and_animation = 0xCB8u;
		player_start_move(move_hit, player, move_and_animation);
		return;
	}
	move_and_animation = 0xBB7u;
	player_start_move(move_hit, player, move_and_animation);
}

/* With its shout, plays the combo's next move (object_1c_move_steps, object_1c_moves) when the swing
   touches an enemy, turned to it; else a plain swing. */
void player_choose_attack(struct object *player)
{
	uint8_t attributes = 0, combo_index = 0, move_number = 0;
	uint16_t command = 0, hit = 0, hit_object = 0, move_and_animation = 0;
	uint8_t move_step = 0;
	uint16_t move_record = 0, state = 0;

	command = 0x3F20u;
	player_play_voice(player, command);
	if ((player->flags & 0x20u) == 0u)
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
	attributes = player->attributes & 0xBFu;
	if ((int16_t)OBJECT(player->hit_by)->x < (int16_t)player->x)
		attributes |= 0x40u;
	player->attributes = attributes;
	combo_index = player->player.combo_step;
	move_step = object_1c_move_steps[(int8_t)combo_index];
	move_number = move_step;
	if ((int8_t)move_step < 0)
	{
		move_number = 0u;
		combo_index = 0u;
	}
	player->player.combo_step = combo_index + 1u;
	move_record = object_1c_moves_ADDRESS + (int8_t)(((uint32_t)move_number << 1) << 1);
	state = (((uint32_t)PLAYER_MOVE(move_record)->state << 8u) | PLAYER_MOVE(move_record)->animation);
	hit = PLAYER_MOVE(move_record)->hit;
	move_and_animation = state;
	player_start_move(hit, player, move_and_animation);
}

/* A swing that touched no enemy: move 09, every third one (or with left or right held) move 0A. */
void player_plain_attack(struct object *player)
{
	uint16_t move_and_animation = 0, move_hit = 0;

	if ((player->player.controls & 3u) == 0u)
	{
		player->player.swings++;
		if (player->player.swings < 3u)
		{
			move_hit = 0x411u;
			move_and_animation = 0x9B5u;
			player_start_move(move_hit, player, move_and_animation);
			return;
		}
	}
	player->player.swings = 0u;
	move_hit = 0x412u;
	move_and_animation = 0xAB6u;
	player_start_move(move_hit, player, move_and_animation);
}

/* Starts the attack move in D (state and animation) with the hit in Y: in the air its jump version. */
void player_start_move(uint16_t move_hit, struct object *player, uint16_t move_and_animation)
{
	uint16_t player_z = 0;

	player_z = player->z;
	if ((int16_t)player_z <= (int16_t)player->floor_z)
	{
		player_set_move_with_hit(move_hit, player, move_and_animation);
		return;
	}
	move_hit = player_start_jump_attack(player_z, player);
	player_set_air_move(move_hit, player, move_and_animation);
}

/* Sets up a jump attack by its height above the floor: its hit, gravity, up and x speeds and box, with
   the player's shout. */
uint16_t player_start_jump_attack(uint16_t z, struct object *player)
{
	uint16_t command = 0, cursor = 0, move_hit = 0;
	uint16_t player_z = 0;
	uint16_t height_above_floor = 0, settings = 0, gravity_address = 0, gravity = 0, rise_address = 0, rise_speed = 0;

	command = 0x3F20u;
	player_play_voice(player, command);
	player_z = z;
	height_above_floor = player_z - player->floor_z;
	cursor = player_jump_attack_settings_ADDRESS;
	if ((int16_t)height_above_floor < 0x40)
		cursor += 0xAu;
	settings = cursor;
	move_hit = JUMP_ATTACK_SETTING(settings);
	gravity_address = settings + 2u;
	gravity = JUMP_ATTACK_SETTING(gravity_address);
	player->player.attack_gravity = gravity;
	player->flags |= 2u;
	rise_address = gravity_address + 2u;
	cursor = rise_address + 2u;
	rise_speed = JUMP_ATTACK_SETTING(rise_address);
	player->z_speed = rise_speed;
	if ((player->attributes & 0x40u) != 0u)
		cursor += 2u;
	player->x_speed = JUMP_ATTACK_SETTING(cursor);
	player->box_width = 8u;
	player->box_depth = 4u;
	player->box_dx = 8;
	return move_hit;
}

/* Keeps the move's hit (Y) and sets the move. */
void player_set_move_with_hit(uint16_t move_hit, struct object *player, uint16_t move_and_animation)
{
	player->player.move_hit = move_hit;
	player_set_move_on_floor(move_hit, player, move_and_animation);
}

/* Sets the move: on the floor stopped, in the air its jump version. */
void player_set_move_on_floor(uint16_t move_hit, struct object *player, uint16_t move_and_animation)
{
	if ((int16_t)player->floor_z < (int16_t)player->z)
	{
		player_set_air_move(move_hit, player, move_and_animation);
		return;
	}
	player->x_speed = 0;
	player_set_move_stopped(move_hit, player, move_and_animation);
}

/* Keeps the move's hit and takes the air version of its animation (16 on). */
void player_set_air_move(uint16_t move_hit, struct object *player, uint16_t move_and_animation)
{
	player->player.move_hit = move_hit;
	move_and_animation = (move_and_animation & ~0xFFu) | (uint8_t)(move_and_animation + 0x10u);
	player_set_move_stopped(move_hit, player, move_and_animation);
}

/* Stops the player's y speed and sets the move. */
void player_set_move_stopped(uint16_t animation_offsets, struct object *player, uint16_t animation)
{
	player->y_speed = 0;
	player_set_move(animation_offsets, player, animation);
}

/* Sets the player's state and animation (A, B), its timer and team flag cleared, and runs the move's
   first frame. */
void player_set_move(uint16_t animation_offsets, struct object *player, uint16_t animation)
{
	uint32_t player_state_halfword = 0;

	player->animation = (uint8_t)animation;
	player_state_halfword = animation & ~0xFFu;
	player->player.player_state = (uint8_t)(player_state_halfword >> 8u);
	player->player.state_timer = (uint8_t)player_state_halfword;
	player->player.teamed = 0u;
	player->player.state_frames = 1u;
	player->animation_flags = 0u;
	player_attack_fall(animation_offsets, player);
}

/* The kid of a Marge team attack, thrown: flies on while it has speed, then turns three times and
   stands. */
void player_team_thrown(uint16_t state_handlers, struct object *player)
{
	uint8_t attributes = 0, x_speed = 0;
	uint8_t state_timer = 0;

	player_set_in_air(player);
	if (player->player.blow_landed != 0u)
	{
		state_handlers = hit_spark_height_in_air_ADDRESS;
		state_handlers = player_show_hit_spark(state_handlers, player);
	}
	if ((uint16_t)player->x_speed != 0u)
	{
		player_take_touches(state_handlers, player);
		return;
	}
	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer == 1u)
	{
		player->player.player_state = 0u;
		player->animation = 0x80u;
		player->damage = 0u;
		player->attack = 0u;
		player_take_touches(state_handlers, player);
		return;
	}
	x_speed = 8u;
	attributes = player->attributes ^ 0x40u;
	player->attributes = attributes;
	if ((attributes & 0x40u) != 0u)
		x_speed = 0u - x_speed;
	player->x_speed = (player->x_speed & 0xFFu) | ((x_speed & 0xFFu) << 8u);
	player_take_touches(state_handlers, player);
}

/* The jump kick (both buttons): faces by the joystick, kicks with hit 0C13 at the top of the jump, lands
   and stands. */
void player_jump_kick(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t flags = 0, joystick_bits = 0;
	uint16_t damage_and_attack = 0, z_speed = 0;
	uint16_t floor_z = 0;

	joystick_bits = player->player.controls;
	if ((joystick_bits & JOYSTICK_LEFT) != 0u)
		player->attributes = 0x40u;
	if ((joystick_bits & 2u) != 0u)
		player->attributes = 0u;
	z_speed = player->z_speed - 0x60u;
	player->z_speed = z_speed;
	flags = player->flags;
	if (z_speed != 0x240u)
	{
		damage_and_attack = player_reset_box(player);
		flags &= ~2u;
	}
	else
	{
		damage_and_attack = 0xC13u;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player->box_width = 0x10u;
		player->box_dx = 8;
		flags |= 2u;
	}
	player->flags = flags;
	if (player->player.blow_landed != 0u)
	{
		damage_and_attack = hit_spark_height_ADDRESS;
		damage_and_attack = player_show_hit_spark(damage_and_attack, player);
	}
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player_take_touches(damage_and_attack, player);
		return;
	}
	player_set_on_floor(player);
	floor_z = player->floor_z;
	player->z = floor_z;
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player_end_state(damage_and_attack, player);
}

/* Holding the heavy object up with another player for 15 frames, then letting it fly (its step 04) and
   standing. */
void player_heave_heavy_object(uint16_t kind, struct object *player)
{
	struct object *held_object = NULL;
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_keep_life(player);
		return;
	}
	held_object = OBJECT(player->player.held);
	player->player.held = 0u;
	held_object->state = 4u;
	player_end_state(kind, player);
}

/* Throwing a carried kind-4 object: holds it by character, lets it fly at the animation's throw frame. */
void player_throw_carried_4(uint16_t animation_offsets, struct object *player)
{
	uint16_t offsets = 0;
	struct object *held_object = NULL;

	held_object = OBJECT(player->player.held);
	if (io_read8(0x31u) != 0u)
	{
		player_attack_fall(animation_offsets, player);
		return;
	}
	offsets = carry_offsets_throwing_ADDRESS;
	if ((player->animation_flags & 2u) != 0u)
	{
		player->player.state_timer++;
		offsets = throw_release_offsets_ADDRESS;
		player_release_throw(held_object, offsets, player);
		return;
	}
	offsets = player_place_carried(held_object, offsets, player);
	player_attack_fall(offsets, player);
}

/* Throwing a carried kind-5 object: the same as for kind 4. */
void player_throw_carried_5(uint16_t animation_offsets, struct object *player)
{
	uint16_t offsets = 0;
	struct object *held_object = NULL;

	held_object = OBJECT(player->player.held);
	if (io_read8(0x31u) != 0u)
	{
		player_attack_fall(animation_offsets, player);
		return;
	}
	offsets = carry_offsets_throwing_ADDRESS;
	if ((player->animation_flags & 2u) != 0u)
	{
		player->player.state_timer++;
		offsets = throw_release_offsets_ADDRESS;
		player_release_throw(held_object, offsets, player);
		return;
	}
	offsets = player_place_carried(held_object, offsets, player);
	player_attack_fall(offsets, player);
}

/* Lets the carried object fly: sound 19, placed in front, its step 04 and x speed 0400 the way the
   player faces; the player holds nothing. */
void player_release_throw(struct object *held, uint16_t offsets, struct object *player)
{
	uint16_t command = 0, throw_speed = 0;
	uint16_t player_y = 0;

	command = 0x1900u;
	vector_queue_sound(command);
	player_place_carried(held, offsets, player);
	player_y = player->y;
	held->y = player_y;
	held->y_fraction = 0u;
	held->state = 4u;
	player->player.held = 0u;
	throw_speed = 0x400u;
	if ((player->attributes & 0x40u) != 0u)
		throw_speed = 0xFC00u;
	held->x_speed = throw_speed;
	held->y_speed = 0;
	held->z_speed = 0;
	player_attack_fall(throw_speed, player);
}

/* Throwing weapon 8: at the throw frame sound 19 and the weapon flies as the second sprite; at the end
   one use less, and none left drops it. */
void player_throw_weapon_8(uint16_t animation_offsets, struct object *player)
{
	uint8_t effect_state = 0, frame_flags = 0;
	uint16_t command = 0, effect = 0;
	uint8_t weapon_uses = 0;

	frame_flags = player->animation_flags;
	if ((frame_flags & 2u) != 0u)
	{
		command = 0x1900u;
		vector_queue_sound(command);
		effect = 0x882u;
		effect_state = 8u;
		player_start_effect(effect, player, effect_state);
		player_attack_fall(effect, player);
		return;
	}
	if (frame_flags & 1u)
	{
		weapon_uses = (uint8_t)(AFTER(player, 1)->player.held >> 8u);
		AFTER(player, 1)->player.held = (AFTER(player, 1)->player.held & 0xFFu) | ((weapon_uses - 1u & 0xFFu) << 8u);
		if (weapon_uses == 1u)
		{
			player->player.held = 0u;
			player_attack_fall(animation_offsets, player);
			return;
		}
	}
	player_attack_fall(animation_offsets, player);
}

/* Swinging weapon 6. */
void player_swing_6(struct object *player)
{
	uint16_t spark_height = 0;

	spark_height = hit_spark_height_ADDRESS;
	player_attack_move(spark_height, player);
}

/* Swinging weapon 7, with sound 1E at its hit frame. */
void player_swing_7(struct object *player)
{
	uint16_t command = 0, spark_height = 0;

	if ((player->animation_flags & 2u) != 0u)
	{
		command = 0x1E00u;
		vector_queue_sound(command);
	}
	spark_height = hit_spark_height_ADDRESS;
	player_attack_move(spark_height, player);
}

/* The team attack of Homer and a kid (state 38), undone at a stage's end. */
void player_team_attack_homer(struct object *teammate, uint16_t state_handlers, struct object *player)
{
	uint16_t spark_height = 0;

	if (ram.players_stop_request == 0u)
	{
		spark_height = hit_spark_height_ADDRESS;
		player_attack_move(spark_height, player);
		return;
	}
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player_stand(state_handlers, player);
}

/* The first attack move (09, animation B5). */
void player_attack_1(struct object *player)
{
	uint16_t spark_height = 0;

	spark_height = hit_spark_height_ADDRESS;
	player_attack_walking(spark_height, player);
}

/* The second attack move (0A, animation B6). */
void player_attack_2(struct object *player)
{
	uint16_t spark_height = 0;

	spark_height = hit_spark_height_ADDRESS;
	player_attack_walking(spark_height, player);
}

/* Moves 09 and 0A on the floor: the player creeps at an eighth of its walk speed by its joystick. */
void player_attack_walking(uint16_t spark_height, struct object *player)
{
	uint16_t x_speed = 0, slow_x_speed = 0;

	if ((int8_t)(player->animation & 0x7Fu) >= 0x40)
	{
		player_jump_attack(spark_height, player);
		return;
	}
	x_speed = player_walk_velocities[player->player.controls & JOYSTICK].x_speed;
	slow_x_speed = (int16_t)x_speed >> 3;
	player->x_speed = slow_x_speed;
	player_ground_attack(spark_height, player);
}

/* The third attack move (0B, animation B7), also the dash attack. */
void player_attack_3(struct object *player)
{
	uint16_t spark_height = 0;

	spark_height = hit_spark_height_ADDRESS;
	player_attack_move(spark_height, player);
}

/* The combo's last move (0C, animation B8). */
void player_attack_finish(struct object *player)
{
	uint16_t spark_height = 0;

	spark_height = hit_spark_height_ADDRESS;
	player_attack_move(spark_height, player);
}

/* Runs an attack move, on the floor or as a jump attack by its animation. */
void player_attack_move(uint16_t spark_height, struct object *player)
{
	uint8_t animation_number = 0;

	animation_number = player->animation & 0x7Fu;
	if ((int8_t)animation_number < 0x40 || animation_number == 0x7Bu)
	{
		player_ground_attack(spark_height, player);
		return;
	}
	player_jump_attack(spark_height, player);
}

/* A jump attack: falls with its gravity, hitting every 8 frames while 30 above the floor, until it
   lands. */
void player_jump_attack(uint16_t spark_height, struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint16_t z_speed = 0, new_z_speed = 0;
	uint32_t damage_halfword = 0;

	if (player->player.jump_attack == 0u)
	{
		z_speed = player->z_speed;
		new_z_speed = z_speed - player->player.attack_gravity;
		player->z_speed = new_z_speed;
		player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
		if (((below_floor ^ compare_overflow) | at_floor) == 0u)
		{
			player_take_touches(spark_height, player);
			return;
		}
		player->animation_flags = 1u;
		player->player.jump_attack = 0u;
		player_attack_land(spark_height, player);
		return;
	}
	if (player->player.blow_landed == 0u)
	{
		if ((int16_t)player->z <= (int16_t)(player->floor_z + 0x1Eu) || (ram.frame_count & 7u) != 0u)
		{
			player->damage = 0u;
			player->attack = 0u;
			z_speed = player->z_speed;
			new_z_speed = z_speed - player->player.attack_gravity;
			player->z_speed = new_z_speed;
			player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
			if (((below_floor ^ compare_overflow) | at_floor) == 0u)
			{
				player_take_touches(spark_height, player);
				return;
			}
			player->animation_flags = 1u;
			player->player.jump_attack = 0u;
			player_attack_land(spark_height, player);
			return;
		}
		damage_halfword = player->player.move_hit;
		player->damage = (uint8_t)(damage_halfword >> 8u);
		player->attack = (uint8_t)damage_halfword;
		z_speed = player->z_speed;
		new_z_speed = z_speed - player->player.attack_gravity;
		player->z_speed = new_z_speed;
		player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
		if (((below_floor ^ compare_overflow) | at_floor) == 0u)
		{
			player_take_touches(spark_height, player);
			return;
		}
		player->animation_flags = 1u;
		player->player.jump_attack = 0u;
		player_attack_land(spark_height, player);
		return;
	}
	spark_height = hit_spark_height_in_air_ADDRESS;
	spark_height = player_show_hit_spark(spark_height, player);
	player->damage = 0u;
	player->attack = 0u;
	z_speed = player->z_speed;
	new_z_speed = z_speed - player->player.attack_gravity;
	player->z_speed = new_z_speed;
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | at_floor) == 0u)
	{
		player_take_touches(spark_height, player);
		return;
	}
	player->animation_flags = 1u;
	player->player.jump_attack = 0u;
	player_attack_land(spark_height, player);
}

/* An attack on the floor: at the animation's hit frame its hit and the box of player_attack_boxes (state
   38 its own); otherwise no box. */
void player_ground_attack(uint16_t spark_height, struct object *player)
{
	uint8_t flags = 0, state_value = 0;
	uint16_t width = 0;
	uint32_t damage_halfword = 0;

	if (player->player.blow_landed != 0u)
		spark_height = player_show_hit_spark(spark_height, player);
	if ((player->animation_flags & 2u) == 0u)
	{
		spark_height = player_reset_box(player);
		player->damage = 0u;
		player->attack = 0u;
		flags = player->flags & ~2u;
		player->flags = flags;
		player_attack_fall(spark_height, player);
		return;
	}
	damage_halfword = player->player.move_hit;
	player->damage = (uint8_t)(damage_halfword >> 8u);
	player->attack = (uint8_t)damage_halfword;
	state_value = player->player.player_state;
	if (state_value == 0x38u)
	{
		player->box_width = 0x12u;
		player->box_dx = 0x10;
		player_attack_fall(spark_height, player);
		return;
	}
	width = (((uint32_t)player_attack_boxes[(int8_t)(((((state_value - 6u) << 1) << 1) + player->kind) << 1) / 2].width << 8u) | (uint8_t)player_attack_boxes[(int8_t)(((((state_value - 6u) << 1) << 1) + player->kind) << 1) / 2].x_offset);
	player->box_width = width >> 8;
	player->box_dx = width;
	flags = player->flags | 2u;
	player->flags = flags;
	player_attack_fall(spark_height, player);
}

/* Lets an attacking player fall to the floor, then ends the move when its animation does. */
void player_attack_fall(uint16_t animation_offsets, struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;

	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if (at_floor)
	{
		player_attack_end(animation_offsets, player);
		return;
	}
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_attack_land(animation_offsets, player);
		return;
	}
	player->z_speed -= 0x60u;
	player_attack_end(animation_offsets, player);
}

/* Puts an attacking player on the floor at a stop. */
void player_attack_land(uint16_t animation_offsets, struct object *player)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player_attack_end(animation_offsets, player);
}

/* Ends an attack move when its animation does, a team's its own way. */
void player_attack_end(uint16_t animation_offsets, struct object *player)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, facing_left = 0, floor_high = 0, floor_low = 0, owner_kind = 0;
	uint16_t player_z = 0, x_speed = 0;
	struct object *teammate = NULL;
	uint8_t facing_for_teammate = 0;
	uint8_t animation_entry = 0, facing_left_bit = 0;
	uint16_t action = 0, z = 0, floor_z = 0;
	uint32_t action_halfword = 0;

	if ((int8_t)player->player.teamed >= 0)
	{
		player_end_on_animation(animation_offsets, player);
		return;
	}
	if ((player->animation_flags & 1u) == 0u)
	{
		for (;;)
		{
			teammate = OBJECT(player->player.partner);
			player_team_follow(teammate, player);
			owner_kind = teammate->kind;
			if ((int8_t)ram.random_number < 0)
				owner_kind = player->kind;
			player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
			action = (((uint32_t)player->action << 8u) | player->action_step);
			action_halfword = action - 1u;
			player->action = (uint8_t)(action_halfword >> 8u);
			player->action_step = (uint8_t)action_halfword;
			if (action != 1u)
			{
				player_take_touches(animation_offsets, player);
				return;
			}
			if (player->player.team_move_number != 2u)
				break;
			attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
			player->player.attack_started = attack_state;
			player->damage = 0xCu;
			player->attack = 0x13u;
			player_z = player->z;
			if ((int16_t)player->floor_z < (int16_t)player_z)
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
			ram.team_animation_base = animation_base;
			animation_offsets = team_move_animation_offsets_ADDRESS;
			animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
			animation_offset = animation_entry;
			if ((int8_t)animation_entry < 0)
				continue;
			player->animation = animation_offset + ram.team_animation_base;
		}
		player_team_split(teammate, player);
		teammate->flags = 0xC0u;
		player->x_speed = 0;
		teammate->x_speed = 0;
		player->y_speed = 0;
		teammate->y_speed = 0;
		player_take_touches(animation_offsets, player);
		return;
	}
	player->damage = 0u;
	player->attack = 0u;
	if (player->player.player_state != 0x35u)
	{
		z = player->z;
		if ((int16_t)z <= (int16_t)player->floor_z)
		{
			player_team_together(player);
			return;
		}
		player_team_start_fall(player);
		return;
	}
	floor_z = player->floor_z;
	floor_high = (uint8_t)(floor_z >> 8);
	floor_low = (uint8_t)floor_z;
	if ((int16_t)player->z <= (int16_t)(((uint32_t)floor_high << 8) | floor_low))
	{
		player->z = ((uint32_t)floor_high << 8) | floor_low;
		player->z_fraction = 0u;
		player->z_speed = 0;
		player->x_speed = 0;
	}
	player->y_speed = 0;
	teammate = OBJECT(player->player.partner);
	player->player.player_state = 0x37u;
	player->player.state_timer = 3u;
	teammate->player.player_state = 0x36u;
	player->animation = 0xF9u;
	teammate->animation = 0xF9u;
	player->damage = 8u;
	player->attack = 0x11u;
	player->z = teammate->z + 0x38u;
	x_speed = 0x800u;
	facing_left_bit = player->attributes & 0x40u;
	facing_left = facing_left_bit;
	if (facing_left_bit != 0u)
		x_speed = 0xF800u;
	player->x_speed = x_speed;
	player->y_speed = 0;
	player->z_speed = 0;
	facing_for_teammate = facing_left;
	teammate->attributes = (teammate->attributes & 0x70u) | facing_for_teammate;
	player_team_release(teammate, player);
	teammate->flags = player->flags;
	player_take_touches(x_speed, player);
}

/* When the animation ends (an attack, lifting something), faces the way it attacked and goes back to
   standing or falling. */
void player_end_on_animation(uint16_t kind, struct object *player)
{
	if ((player->animation_flags & 1u) == 0u)
	{
		player_take_touches(kind, player);
		return;
	}
	player->attributes = (player->attributes & 0xBFu) | player->player.attack_facing;
	player_back_to_stand(kind, player);
}

/* Ends the state: the player dies with no life left, else stands or falls. */
void player_end_state(uint16_t kind, struct object *player)
{
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	player_back_to_stand(kind, player);
}

/* Back to standing or falling, its attack box off, turned round when its reaction flipped it. */
void player_back_to_stand(uint16_t kind, struct object *player)
{
	uint16_t z = 0;

	if ((int8_t)player->player.status < 0)
	{
		player->attributes ^= 0x40u;
		player->player.status = 0u;
	}
	player->flags = (player->flags & ~2u) | 0x40u;
	player->box_dx = 0;
	player->damage = 0u;
	player->attack = 0u;
	z = player->z;
	if ((int16_t)z <= (int16_t)player->floor_z)
	{
		player_land(player);
		return;
	}
	player_start_fall(kind, player);
}

/* Flung toward the back of the stage (blow 07): flies up and back until it hits the back line, with a
   thud and its voice. */
void player_flung_back(struct object *player)
{
	uint32_t no_crash = 0, blocked_ahead = 0;
	uint16_t command = 0;

	player->x_speed = 0x100;
	player->z_speed = 0x500;
	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	player->y_speed = -0x600;
	if ((int16_t)player->y >= 0x98)
	{
		player_keep_life(player);
		return;
	}
	command = 0x3F00u;
	player_play_voice(player, command);
	command = 0x1B00u;
	vector_queue_sound(command);
	player_stop(player);
	player->y = 0x98u;
	player->player.player_state = 0x3Cu;
	player->player.state_timer = 0x10u;
	player_stuck_on_back(player);
}

/* Hangs against the back for 16 frames, then starts sliding down. */
void player_stuck_on_back(struct object *player)
{
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = -0x80;
	player->player.player_state = 0x3Du;
	player->player.state_timer = 0x10u;
	player_slide_down_back(player);
}

/* Slides down the back for 16 frames, then stops. */
void player_slide_down_back(struct object *player)
{
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->player.player_state = 0x3Eu;
	player->player.state_timer = 0x10u;
	player_peel_off_back(player);
}

/* After 16 frames more, drops off the back (state 0E, animation DE). */
void player_peel_off_back(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_keep_life(player);
		return;
	}
	state_and_time = 0xE10u;
	animation = 0xDEu;
	player_set_state(state_and_time, player, animation);
}

/* Squashed flat: waits on the floor until its animation ends, then lies down (state 16). */
void player_squashed(struct object *player)
{
	uint16_t floor_z = 0;

	floor_z = player->floor_z;
	if ((int16_t)player->z <= (int16_t)floor_z)
	{
		player->z = floor_z;
		player->z_fraction = 0u;
		player->z_speed = 0;
		if (player->animation_flags & 1u)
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
	uint32_t zero = 0, below_floor = 0, compare_overflow = 0, blocked_ahead = 0;
	uint8_t state_timer = 0;

	player_next_height_against_floor(player, &zero, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | zero)
	{
		player_set_on_floor(player);
		state_timer = player->player.state_timer;
		player->player.state_timer = state_timer - 1u;
		if (state_timer == 1u || (uint16_t)player->x_speed == 0u)
		{
			player_lie_down(player);
			return;
		}
		player->z_speed = 0;
		player->z = player->floor_z;
		player->z_fraction = 0u;
		player_check_screen_edges(player, &zero, &blocked_ahead);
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
	player_check_screen_edges(player, &zero, &blocked_ahead);
	if (zero)
	{
		player_keep_life(player);
		return;
	}
	player_crash_into_edge(player);
}

/* Waits for the reaction's animation to end, then ends the state (picking up, a blow from the front,
   getting up). */
void player_wait_for_animation(uint16_t kind, struct object *player)
{
	if ((player->animation_flags & 1u) == 0u)
	{
		player_keep_life(player);
		return;
	}
	player_end_state(kind, player);
}

/* Knocked down (animation D4): when the animation ends, dies with no life left, else gets up (state 23,
   animation DC). */
void player_knocked_down(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;

	if ((player->animation_flags & 1u) == 0u)
	{
		player_keep_life(player);
		return;
	}
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	state_and_time = 0x2300u;
	animation = 0xDCu;
	player_set_floor_state(state_and_time, player, animation);
}

/* Lying down (animation D5): when the animation ends, dies with no life left, else gets up (state 24,
   animation DD). */
void player_lying_down(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;

	if ((player->animation_flags & 1u) == 0u)
	{
		player_keep_life(player);
		return;
	}
	if (player->vitality == 0u)
	{
		player_die(player);
		return;
	}
	state_and_time = 0x2400u;
	animation = 0xDDu;
	player_set_floor_state(state_and_time, player, animation);
}

/* After a crash (into the back, the screen's edge, or a wall when joining): drops to the floor, waits,
   and stands (blinking, when it was joining). */
void player_drop_after_crash(uint16_t kind, struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t state_timer = 0;

	if (player->player.state_timer != 0x10u)
	{
		state_timer = player->player.state_timer;
		player->player.state_timer = state_timer - 1u;
		if (state_timer == 1u)
		{
			player_end_state(kind, player);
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
	if (player->player.player_state == 0x28u)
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

/* After a blow of strength 03 or 04 (sound 5E and its voice): falls to the floor and stands when its 60
   frames run out. */
void player_stunned(uint16_t kind, struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint8_t state_timer = 0;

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
	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer == 1u)
	{
		player_end_state(kind, player);
		return;
	}
	player_keep_life(player);
}

/* Held by an enemy: a blow frees it (state 3A); every 60 frames it loses 4 of its life. */
void player_grabbed(uint16_t state_handlers, struct object *player)
{
	uint8_t hit_kind = 0, vitality = 0;
	uint16_t command = 0;
	struct object *grabber = NULL;
	uint8_t hit = 0, state_timer = 0, life_before = 0;

	grabber = OBJECT(player->player.holder);
	if ((player->flags & 0x20u) != 0u)
	{
		hit = player->hit;
		hit_kind = hit;
		if (hit != 0u && hit_kind < 0x10u)
		{
			grabber->grabber.squeeze_step = 2u;
			command = 0x3F24u;
			player_play_voice(player, command);
			if (AFTER(player, 1)->flags == 0u)
				player_show_hurt_spark(player, &grabber, &state_handlers);
			state_handlers = player_flash_palette(state_handlers, player);
			player->flags = 0x80u;
			player->player.player_state = 0x3Au;
		}
	}
	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_struggle(grabber, state_handlers, player);
		return;
	}
	state_handlers = player_flash_palette(state_handlers, player);
	player->player.state_timer = 0x3Cu;
	life_before = player->vitality;
	vitality = life_before - 4u;
	if (life_before < 4u)
		vitality = 0u;
	player->vitality = vitality;
	player_struggle(grabber, state_handlers, player);
}

/* While held: escapes (state 3B) at the stage's end, when its holder is thrown, or after enough presses;
   with no life left falls (state 15). */
void player_struggle(struct object *holder, uint16_t kind, struct object *player)
{
	uint8_t effect_state = 0;
	struct object *holder_object = NULL;
	uint8_t hold_presses = 0;

	if (player->vitality == 0u)
	{
		effect_state = 0xDu;
		player_start_effect(kind, player, effect_state);
		holder_object = OBJECT(player->player.holder);
		holder_object->grabber.squeeze_step = 0u;
		player_fall_down(player);
		return;
	}
	if (ram.players_stop_request != 0u || holder->state == 4u)
	{
		effect_state = 0xDu;
		player_start_effect(kind, player, effect_state);
		holder->grabber.squeeze_step = 0u;
		player->player.hold_presses = 0u;
		player->flags = 0x80u;
		player->player.player_state = 0x3Bu;
		player_keep_life(player);
		return;
	}
	if (player->player.controls_pressed != 0u)
	{
		hold_presses = player->player.hold_presses;
		player->player.hold_presses = hold_presses - 1u;
		if (hold_presses == 1u)
		{
			effect_state = 0xDu;
			player_start_effect(kind, player, effect_state);
			holder->grabber.squeeze_step = 0u;
			player->player.hold_presses = 0u;
			player->flags = 0x80u;
			player->player.player_state = 0x3Bu;
			player_keep_life(player);
			return;
		}
	}
	player_keep_life(player);
}

/* Held and hit: waits for its holder's animation to end, then is held again. */
void player_grabbed_and_hit(uint16_t kind, struct object *player)
{
	struct object *grabber = NULL;

	grabber = OBJECT(player->player.holder);
	if ((grabber->animation_flags & 1u) == 0u)
	{
		player_struggle(grabber, kind, player);
		return;
	}
	player->flags = 0xC0u;
	player->player.player_state = 0x1Cu;
	player_struggle(grabber, kind, player);
}

/* Freed from a hold: standing again. */
void player_escape(struct object *player)
{
	player->flags = 0xC0u;
	player->animation = 0x80u;
	player->player.player_state = 0u;
	player_keep_life(player);
}

/* Knocked up into the air: crashes into the screen's edge, or lands on its feet, bounces away, or falls
   down. */
void player_knocked_up(uint16_t kind, struct object *player)
{
	uint32_t zero = 0, below_floor = 0, compare_overflow = 0, blocked_ahead = 0;
	uint8_t animation = 0, animation_number = 0, state_value = 0, x_speed_high = 0;
	uint16_t place_x = 0, state_and_time = 0, x_speed = 0;
	uint16_t z_speed = 0, falling_z_speed = 0;

	player_next_height_against_floor(player, &zero, &below_floor, &compare_overflow);
	if (((below_floor ^ compare_overflow) | zero) == 0u)
	{
		z_speed = player->z_speed;
		falling_z_speed = z_speed - 0x60u;
		player->z_speed = falling_z_speed;
		player_check_screen_edges(player, &zero, &blocked_ahead);
		if (zero)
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
	x_speed_high = (uint8_t)(player->x_speed >> 8u);
	player->x_speed = 0;
	state_value = player->player.player_state;
	if (state_value == 0x18u)
	{
		place_x = player->x;
		if ((int16_t)place_x < 0x140 && (int16_t)place_x > 0x70)
		{
			state_value = (uint8_t)player->x;
			if ((state_value & 1u) == 0u)
			{
				player_end_state(kind, player);
				return;
			}
		}
	}
	if ((state_value & 2u) == 0u)
	{
		player_fall_down(player);
		return;
	}
	x_speed = 0x400u;
	if (x_speed_high == 0u)
	{
		player_fall_down(player);
		return;
	}
	if ((int8_t)x_speed_high < 0)
		x_speed = 0xFC00u;
	player->x_speed = x_speed;
	state_and_time = 0x1420u;
	animation_number = 0xD3u;
	if (player->player.player_state != 0x19u)
		state_and_time = 0x1408u;
	animation = animation_number;
	player_set_floor_state(state_and_time, player, animation);
}

/* Crashes into the screen's edge: sound 1B, state 17 (animation D6). */
void player_crash_into_edge(struct object *player)
{
	uint16_t command = 0;

	command = 0x1B00u;
	vector_queue_sound(command);
	player->animation = 0xD6u;
	player->player.player_state = 0x17u;
	player->player.state_timer = 0x20u;
	player->z_speed = 0;
	player_keep_life(player);
}

/* Falls down where it is (state 15, animation D4). */
void player_fall_down(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;

	player->x_speed = 0;
	state_and_time = 0x1500u;
	animation = 0xD4u;
	player_set_floor_state(state_and_time, player, animation);
}

/* Puts the player on the floor and sets the state in Y with animation B. */
void player_set_floor_state(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player_set_on_floor(player);
	player->z = player->floor_z;
	player->z_fraction = 0u;
	player_set_state(state_and_time, player, animation);
}

/* Sets the player's state and timer (Y) and animation (B), no height speed, its box back to its body,
   and moves it. */
void player_set_state(uint16_t state_and_time, struct object *player, uint8_t animation)
{
	player->animation = animation;
	player->player.player_state = (uint8_t)(state_and_time >> 8u);
	player->player.state_timer = (uint8_t)state_and_time;
	player->z_speed = 0;
	player->player.state_frames = 1u;
	player->player.teamed = 0u;
	player_reset_box(player);
	player_check_motion(player);
}

/* Lies down where it is (state 16, animation D5), its count of blows cleared. */
void player_lie_down(struct object *player)
{
	uint8_t animation = 0;
	uint16_t state_and_time = 0;

	player->x_speed = 0;
	player->player.blows_taken = 0u;
	state_and_time = 0x1600u;
	animation = 0xD5u;
	player_set_floor_state(state_and_time, player, animation);
}

/* The player's life is gone: drops what it carries, sound 1A, the rank's step back to 0; it loses a life
   (state 1F), or on its last life starts the game-over sprite rising above it (state 20). */
void player_die(struct object *player)
{
	uint8_t effect_state = 0;
	uint16_t command = 0, kind = 0, raised_y = 0, z = 0;
	struct object *held_object = NULL;
	struct player_values *player_vars = NULL;
	uint16_t lives_word = 0;
	struct object *held = NULL;

	held = OBJECT(player->player.held);
	held_object = held;
	if (ADDRESS(held) != 0u && (uint8_t)(player->player.held >> 8u) != 0u)
	{
		player->player.held = 0u;
		if (held_object->attack != 0xFEu)
		{
			held_object->x_speed = 0;
			held_object->y_speed = 0;
			held_object->state = 6u;
		}
	}
	player_stop(player);
	command = 0x1A00u;
	vector_queue_sound(command);
	ram.rank_time_step = 0u;
	lives_word = PLAYER_VALUES(ram.running_player_values)->lives;
	if (lives_word != 1u)
	{
		player->animation = 0xDFu;
		player->player.player_state = 0x1Fu;
		player->player.state_timer = 0x78u;
		player_keep_life(player);
		return;
	}
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->grab_hints = 0u;
	player->animation = 0xCEu;
	kind = 0x2E0u;
	effect_state = 0xBu;
	player_start_effect(kind, player, effect_state);
	AFTER(player, 1)->x = player->x;
	raised_y = player->y - 0x50u;
	player->y = raised_y;
	AFTER(player, 1)->y = raised_y + 0x10u;
	z = player->z + 0x50u;
	player->z = z;
	AFTER(player, 1)->z = z;
	player->player.player_state = 0x20u;
	player->player.state_timer = 0x52u;
	player_keep_life(player);
}

/* Losing a life: blinks, vanishes, then takes a life off its record, clears the rank's counts and has it
   join again. */
void player_lose_life(struct object *player)
{
	uint8_t timer_value = 0;
	struct player_values *player_vars = NULL;
	uint8_t state_timer = 0;
	struct player_values *lives_address = NULL;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer == 1u)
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
		player->flags = 0u;
		player_keep_life(player);
		return;
	}
	if ((int8_t)(timer_value - 0x1Eu) < 0 || (int8_t)timer_value >= 0x50)
	{
		player_keep_life(player);
		return;
	}
	player_blink(player);
	player_keep_life(player);
}

/* On its last life: when the second sprite's animation ends, gives it animation E4 (state 21). */
void player_game_over_start(struct object *player)
{
	uint16_t kind = 0;

	if (AFTER(player, 1)->animation_flags & 1u)
	{
		kind = 0x2E4u;
		AFTER(player, 1)->kind = (uint8_t)(kind >> 8u);
		AFTER(player, 1)->animation = (uint8_t)kind;
		player->player.player_state++;
	}
	player_blink(player);
	player_keep_life(player);
}

/* When its timer runs out, gives the second sprite animation E8 (state 22). */
void player_game_over_rise(struct object *player)
{
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer == 1u)
	{
		AFTER(player, 1)->kind = 2u;
		AFTER(player, 1)->animation = 0xE8u;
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

	if ((AFTER(player, 1)->animation_flags & 1u) == 0u)
	{
		player_keep_life(player);
		return;
	}
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->entry_status = 0u;
	AFTER(player, 1)->flags = 0u;
	player->flags = 0u;
	ram.camera_wait_frames = 0u;
	ram.rank_frames = 0u;
	player_vars = PLAYER_VALUES(ram.running_player_values);
	player_vars->entry_status = 0u;
	player->player.status = 0u;
	lives_address = PLAYER_VALUES(ram.running_player_values);
	lives_address->lives--;
	player_keep_life(player);
}

/* Joining with a leap in from the left: rises while its x speed falls off, then falls (state 27); a wall
   on the way crashes it. */
void player_jump_in(struct object *player)
{
	uint16_t x_speed = 0;

	player_set_in_air(player);
	player->z_speed += 8u;
	x_speed = player->x_speed - 0x70u;
	player->x_speed = x_speed;
	if ((int16_t)x_speed < 0)
	{
		player->player.player_state++;
		player->animation = 0xBBu;
		player->attributes |= 0x40u;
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

/* Joining, falling to the floor (from the leap, or from above in scenes 4 and 0B). */
void player_drop_in(struct object *player)
{
	uint32_t at_floor = 0, below_floor = 0, compare_overflow = 0;
	uint16_t old_x_speed = 0;

	player_set_in_air(player);
	player_next_height_against_floor(player, &at_floor, &below_floor, &compare_overflow);
	if ((below_floor ^ compare_overflow) | at_floor)
	{
		player_entry_land(player);
		return;
	}
	player->z_speed -= 0x60u;
	old_x_speed = player->x_speed;
	if ((int16_t)old_x_speed <= -0x300)
	{
		player_entry_crash(player);
		return;
	}
	player->x_speed = old_x_speed - 0x60u;
	player_entry_crash(player);
}

/* A joining player that meets a wall crashes into it (sound 1B, state 28, animation D6). */
void player_entry_crash(struct object *player)
{
	uint32_t no_crash = 0, blocked_ahead = 0;
	uint8_t animation = 0;
	uint16_t command = 0, state_and_time = 0;

	player_check_screen_edges(player, &no_crash, &blocked_ahead);
	if (blocked_ahead == 0u)
	{
		player_keep_life(player);
		return;
	}
	player->z_speed = 0;
	player->damage = 0u;
	player->attack = 0u;
	command = 0x1B00u;
	vector_queue_sound(command);
	state_and_time = 0x2820u;
	animation = 0xD6u;
	player_set_state(state_and_time, player, animation);
}

/* A joining player lands: standing, blinking and safe for 120 frames. */
void player_entry_land(struct object *player)
{
	uint16_t floor_z = 0;

	player->x_speed = 0;
	player->z_speed = 0;
	floor_z = player->floor_z;
	player->z = floor_z;
	player->z_fraction = 0u;
	player_start_blinking(player);
	player->player.player_state = 0u;
	player->damage = 0u;
	player->attack = 0u;
	player->animation = 0x80u;
	player_keep_life(player);
}

/* State 25: nothing but keeping its life in the record. */
void player_idle(struct object *player)
{
	player_keep_life(player);
}

/* Holds the pose a blow of strength 0C gave it until its timer runs out. */
void player_hold_pose(uint16_t kind, struct object *player)
{
	uint8_t state_timer = 0;

	state_timer = player->player.state_timer;
	player->player.state_timer = state_timer - 1u;
	if (state_timer != 1u)
	{
		player_take_touches(kind, player);
		return;
	}
	player_end_state(kind, player);
}

/* At a heavy object that takes two (strength FE): each attack works at it (its field 28 to 2), and after
   3 the player counts in 184D, where bank 1F lifts it once two have (state 2D); a direction or jump lets
   go. */
void player_work_heavy_object(uint16_t kind, struct object *player)
{
	uint8_t first_animation = 0;
	uint16_t left_of_held = 0;
	struct object *held_object = NULL;

	if ((player->player.controls & JOYSTICK_AND_JUMP) != 0u)
	{
		player->player.held = 0u;
		player->player.heavy_object_presses = 0u;
		player_set_standing(player);
		return;
	}
	if ((int8_t)player->player.heavy_object_presses >= 3)
	{
		ram.heavy_object_workers++;
		player_take_touches(kind, player);
		return;
	}
	if ((player->player.controls_pressed & BUTTON_ATTACK) == 0u)
	{
		player_take_touches(kind, player);
		return;
	}
	held_object = OBJECT(player->player.held);
	held_object->action = 2u;
	first_animation = 0xC9u;
	left_of_held = player_face_heavy_object(player, first_animation);
	player->player.heavy_object_presses++;
	player_take_touches(left_of_held, player);
}

/* A pair just teamed up waits for either's input to start (state 31, the pair's balloon in scene 0); a
   jump or a stage's end undoes it. */
void player_team_ready(uint16_t animation_offsets, struct object *player)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, effect_state = 0, owner_kind = 0, pressed_either = 0;
	uint16_t kind = 0, player_z = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t z = 0, action = 0;
	uint32_t action_halfword = 0;

	teammate = OBJECT(player->player.partner);
	if (ram.players_stop_request != 0u)
	{
		player_team_split(teammate, player);
		teammate->flags = 0xC0u;
		player_stand(animation_offsets, player);
		return;
	}
	z = player->z;
	if ((int16_t)player->floor_z < (int16_t)z)
	{
		player_team_split(teammate, player);
		teammate->flags = 0xC0u;
		player_stand(animation_offsets, player);
		return;
	}
	pressed_either = player->player.controls_pressed | teammate->player.controls_pressed;
	if ((pressed_either & BUTTON_JUMP) != 0u)
	{
		player_team_split(teammate, player);
		teammate->flags = 0xC0u;
		player_stand(animation_offsets, player);
		return;
	}
	if ((pressed_either & JOYSTICK_AND_ATTACK) == 0u)
	{
		player_take_touches(animation_offsets, player);
		return;
	}
	if ((int8_t)player->player.team_move_number < 2 && ram.scene == 0u)
	{
		AFTER(player, 1)->player.blink_frames = 0u;
		kind = 0xB180u;
		effect_state = 3u;
		player_start_effect(kind, player, effect_state);
	}
	player->player.voice_timer = 3u;
	player->player.player_state = 0x31u;
	animation_base = 0xE4u;
	for (;;)
	{
		ram.team_animation_base = animation_base;
		animation_offsets = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry >= 0)
			player->animation = animation_offset + ram.team_animation_base;
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(animation_offsets, player);
			return;
		}
		if (player->player.team_move_number != 2u)
			break;
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
	}
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(animation_offsets, player);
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

/* Moving together (state 32) on the floor: the partner follows; when the 480 frames run out the pair
   splits (a Marge-and-kid pair attacks first). */
void player_team_together(struct object *player)
{
	uint8_t animation_base = 0, animation_offset = 0, attack_state = 0, owner_kind = 0;
	uint16_t animation_offsets = 0, player_z = 0;
	struct object *teammate = NULL;
	uint8_t animation_entry = 0;
	uint16_t action = 0;
	uint32_t action_halfword = 0;

	animation_offsets = player->floor_z;
	player->z = animation_offsets;
	player->z_fraction = 0u;
	player_stop(player);
	player->timer = 0u;
	player->player.attack_started = 0u;
	player->player.player_state = 0x32u;
	if (player->player.team_move_number != 0u)
	{
		animation_base = 0xECu;
		ram.team_animation_base = animation_base;
		animation_offsets = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry >= 0)
			player->animation = animation_offset + ram.team_animation_base;
	}
	for (;;)
	{
		teammate = OBJECT(player->player.partner);
		player_team_follow(teammate, player);
		owner_kind = teammate->kind;
		if ((int8_t)ram.random_number < 0)
			owner_kind = player->kind;
		player->shadow_player = ((((uint32_t)owner_kind << 1) << 1) << 1) << 1;
		action = (((uint32_t)player->action << 8u) | player->action_step);
		action_halfword = action - 1u;
		player->action = (uint8_t)(action_halfword >> 8u);
		player->action_step = (uint8_t)action_halfword;
		if (action != 1u)
		{
			player_take_touches(animation_offsets, player);
			return;
		}
		if (player->player.team_move_number != 2u)
			break;
		attack_state = team_move_attack_states[(int8_t)(player->player.team_move_number)];
		player->player.attack_started = attack_state;
		player->damage = 0xCu;
		player->attack = 0x13u;
		player_z = player->z;
		if ((int16_t)player->floor_z < (int16_t)player_z)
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
		ram.team_animation_base = animation_base;
		animation_offsets = team_move_animation_offsets_ADDRESS;
		animation_entry = team_move_animation_offsets[(int8_t)((uint8_t)((((uint32_t)player->player.team_move_number << 1) << 1) + player->kind))];
		animation_offset = animation_entry;
		if ((int8_t)animation_entry < 0)
			continue;
		player->animation = animation_offset + ram.team_animation_base;
	}
	player_team_split(teammate, player);
	teammate->flags = 0xC0u;
	player->x_speed = 0;
	teammate->x_speed = 0;
	player->y_speed = 0;
	teammate->y_speed = 0;
	player_take_touches(animation_offsets, player);
}

/* Sets the player's walking or standing animation by what it holds (a weapon's or a carried object's set
   of animations) and carries the object above it, bobbing; at a stage's end what it carries is removed. */
void player_set_animation(uint16_t carry_offsets, struct object *player, uint8_t base_animation)
{
	uint8_t animation = 0, animation_offset = 0, dx = 0, facing_left = 0, height = 0, status = 0;
	uint16_t height_address = 0;
	struct object *dropped_object = NULL, *held_object = NULL;
	uint8_t offset_or_facing = 0;
	uint8_t facing_left_bit = 0;
	uint16_t kind = 0, held_look = 0, kind_offsets = 0, dx_word = 0, carried_x = 0;
	struct object *held = NULL, *held_2 = NULL;

	animation = (uint8_t)base_animation;
	held = OBJECT(player->player.held);
	held_object = held;
	if (ADDRESS(held) == 0u)
	{
		player->animation = animation;
		player_take_touches(carry_offsets, player);
		return;
	}
	if ((uint8_t)(player->player.held >> 8u) == 0u)
	{
		offset_or_facing = ((((uint8_t)player->player.held - 3u) << 1) << 1) << 1;
		player->animation = animation + offset_or_facing;
		if (ram.players_stop_request != 0u)
		{
			player_drop_held(held_object, player);
			return;
		}
		player_take_touches(carry_offsets, player);
		return;
	}
	if (player->kind == 1u)
	{
		offset_or_facing = animation;
		kind = (((uint32_t)held_object->kind << 8u) | held_object->animation);
		held_look = ((uint32_t)(kind >> 8) << 8) | (kind & 0x7Eu);
		animation = offset_or_facing;
		if (held_look == 0x41Au)
		{
			player->animation = animation + 0x61u;
			player_team_follow(held_object, player);
			if (ram.players_stop_request != 0u)
			{
				player_drop_held(held_object, player);
				return;
			}
			player_take_touches(carry_offsets, player);
			return;
		}
	}
	animation_offset = (((held_object->kind - 3u) << 1) << 1) << 1;
	offset_or_facing = animation_offset;
	player->animation = animation + offset_or_facing;
	if (ram.players_stop_request == 0u)
	{
		kind_offsets = carry_offsets + (int8_t)(animation_offset + player->kind + player->kind);
		height_address = kind_offsets + 1u;
		dx = XZ_OFFSET(kind_offsets)->dx;
		facing_left_bit = player->attributes & 0x40u;
		facing_left = facing_left_bit;
		if (facing_left_bit != 0u)
			dx = 0u - dx;
		offset_or_facing = facing_left;
		held_object->attributes = (held_object->attributes & 0xBFu) | offset_or_facing;
		dx_word = (int8_t)dx;
		carried_x = dx_word + player->x;
		held_object->x = carried_x;
		status = ((player->animation_flags & 2u) >> 1) ^ player->player.status;
		player->player.status = status;
		height = (uint8_t)(status + XZ_OFFSET(height_address)->dx);
		player_place_carried_above(held_object, player, height);
		player_take_touches(height_address, player);
		return;
	}
	held_2 = OBJECT(player->player.held);
	dropped_object = held_2;
	if (ADDRESS(held_2) != 0u && (uint8_t)(player->player.held >> 8u) != 0u)
	{
		dropped_object->flags = 0u;
		player->player.held = 0u;
	}
	player_break_team(player);
}
