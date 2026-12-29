/**
 *    Name:        players/players.c
 *    Description: the four players run each frame with their controls, and how a player joins the stage
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the four players' objects with their controls and records, adding their y scroll requests; at a
   stage's end, once all four stand idle, says so in 184E and removes the objects they carry. */
void player_run_all(void)
{
	uint8_t idle_players = 0, players_left = 0;
	uint16_t bit_and_number = 0, controls = 0, record = 0;
	struct object *held_object = NULL, *player = NULL, *player_2 = NULL;
	uint8_t buttons_now = 0, pressed_buttons = 0;
	uint8_t players_before = 0;
	struct object *held = NULL;

	ram.players_idle_count = 0u;
	ram.heavy_object_workers = 0u;
	ram.players_push_y = 0;
	buttons_now = ELEMENT(ram.player_controls, 0);
	pressed_buttons = ELEMENT(ram.player_controls, 2);
	controls = ((uint32_t)buttons_now << 8) | pressed_buttons;
	player = OBJECT_NUMBER(0);
	record = ADDRESS(&ram.player_variables);
	ram.running_player_values = ADDRESS(&ram.player_variables);
	bit_and_number = 0x100u;
	player_run(record, controls, player, bit_and_number);
	buttons_now = ELEMENT(ram.player_controls, 4);
	pressed_buttons = ELEMENT(ram.player_controls, 6);
	controls = ((uint32_t)buttons_now << 8) | pressed_buttons;
	player = OBJECT_NUMBER(2);
	record = ADDRESS(&ram.homer_lives);
	ram.running_player_values = ADDRESS(&ram.homer_lives);
	bit_and_number = 0x201u;
	player_run(record, controls, player, bit_and_number);
	buttons_now = ELEMENT(ram.player_controls, 8);
	pressed_buttons = ELEMENT(ram.player_controls, 10);
	controls = ((uint32_t)buttons_now << 8) | pressed_buttons;
	player = OBJECT_NUMBER(4);
	record = ADDRESS(&ram.bart_lives);
	ram.running_player_values = ADDRESS(&ram.bart_lives);
	bit_and_number = 0x402u;
	player_run(record, controls, player, bit_and_number);
	buttons_now = ELEMENT(ram.player_controls, 12);
	pressed_buttons = ELEMENT(ram.player_controls, 14);
	controls = ((uint32_t)buttons_now << 8) | pressed_buttons;
	player = OBJECT_NUMBER(6);
	record = ADDRESS(&ram.lisa_lives);
	ram.running_player_values = ADDRESS(&ram.lisa_lives);
	bit_and_number = 0x803u;
	player_run(record, controls, player, bit_and_number);
	ram.players_all_idle = 0u;
	if (ram.players_stop_request != 0u)
	{
		idle_players = ram.players_idle_count;
		if (idle_players != 4u)
			return;
		ram.players_all_idle = idle_players;
		player_2 = OBJECT_NUMBER(0);
		players_left = 4u;
		do
		{
			if (player_2->flags != 0u)
			{
				held = OBJECT(player_2->player.held);
				held_object = held;
				if (ADDRESS(held) != 0u && (uint8_t)(player_2->player.held >> 8u) != 0u)
					held_object->flags = 0u;
			}
			player_2 = AFTER(player_2, 2);
			players_before = players_left;
			players_left = players_before - 1u;
		} while (players_before != 1u);
	}
}

/* Runs one player: when its record says it has not entered yet, sets it up afresh (full life unless it
   rejoins) and brings it in, jumping in from the left or dropping from above in scenes 4 and 0B, or
   blinking in place when it rejoins; then takes its controls (none at a stage's end, where its team-up
   is undone) and runs its state. */
void player_run(uint16_t record, uint16_t controls, struct object *player, uint16_t bit_and_number)
{
	bool L_038159 = false;
	uint32_t no_floor = 0, wall = 0;
	uint8_t clear_value = 0, drop_x_high = 0, drop_x_low = 0, floor_value = 0, player_number = 0, scene_number = 0, shadow_player = 0, status = 0;
	uint16_t bytes_left = 0, command = 0, cursor = 0, floor_cell = 0, state_handlers = 0;
	uint8_t saved_player_number = 0;
	uint16_t saved_record = 0;
	struct object *saved_player = NULL;
	uint8_t tries_before = 0, second_tries_before = 0, drop_tries_before = 0;
	uint16_t entry_z = 0, kind_offset = 0, entry_x = 0, drop_offset = 0, drop_x = 0, player_x = 0, moved_x = 0, scan_x = 0, next_scan_x = 0;

	player_number = (uint8_t)bit_and_number;
	if (((bit_and_number >> 8) & ram.players_playing) == 0u)
	{
		ram.players_idle_count++;
		return;
	}
	if (PLAYER_VALUES(record)->entry_status == 0u)
	{
		if (ram.players_all_idle != 0u)
		{
			ram.players_idle_count++;
			return;
		}
		saved_record = record;
		saved_player_number = player_number;
		status = player->player.status;
		player->animation = 0x80u;
		saved_player = player;
		cursor = ADDRESS(player) + 0x1Cu;
		bytes_left = 0x3Du;
		clear_value = 0u;
		while (bytes_left != 0u)
		{
			mem_write8(cursor, clear_value);
			cursor++;
			bytes_left--;
		}
		player = saved_player;
		player->player.status = status;
		if ((status & 2u) == 0u)
		{
			player->attributes = 0u;
			player->vitality = 0x28u;
			record = saved_record;
			PLAYER_VALUES(record)->kept_life = 0x28u;
		}
		record = saved_record;
		shadow_player = (((((uint32_t)saved_player_number << 1) << 1) << 1) << 1) | player->shadow_player;
		player->shadow_player = shadow_player;
		AFTER(player, 1)->shadow_player = shadow_player;
		player->vitality = PLAYER_VALUES(record)->kept_life;
		PLAYER_VALUES(record)->entry_status = 1u;
		if ((player->player.status & 2u) != 0u)
		{
			player_start_blinking(player);
			player->flags = 0xC4u;
			player->player.status &= ~2u;
			player_reset_box(player);
		}
		else
		{
			scene_number = ram.scene;
			if (scene_number == 4u || scene_number == 0xBu)
				L_038159 = true;
			else
			{
				player->y = 0xB8u;
				ram.entry_tries_left = 4u;
				wall = player_find_entry_floor(player);
				for (;;)
				{
					if (wall)
					{
						player->y -= 8u;
						tries_before = ram.entry_tries_left;
						ram.entry_tries_left = tries_before - 1u;
						if (tries_before != 1u)
						{
							wall = player_find_entry_floor(player);
							continue;
						}
						ram.entry_tries_left = 9u;
						player->y = 0xB8u;
						wall = player_find_entry_floor(player);
						for (;;)
						{
							if (wall == 0u)
							{
								entry_z = (uint8_t)ram.entry_floor_height + 0x20u;
								player->z = entry_z;
								player->z_speed = 0x100;
								kind_offset = (int8_t)((((((uint32_t)player->kind << 1) << 1) << 1) << 1) << 1);
								entry_x = kind_offset - 0x10u;
								player->x = entry_x;
								record = 0xE00u;
								player->x_speed = 0xE00;
								player->player.player_state = 0x26u;
								player->animation = 0xBAu;
								command = 0x1601u;
								vector_queue_sound(command);
								break;
							}
							player->y += 8u;
							second_tries_before = ram.entry_tries_left;
							ram.entry_tries_left = second_tries_before - 1u;
							if (second_tries_before != 1u)
							{
								wall = player_find_entry_floor(player);
								continue;
							}
							L_038159 = true;
							break;
						}
						if (!L_038159)
							break;
					}
					if (L_038159)
						break;
					entry_z = (uint8_t)ram.entry_floor_height + 0x20u;
					player->z = entry_z;
					player->z_speed = 0x100;
					kind_offset = (int8_t)((((((uint32_t)player->kind << 1) << 1) << 1) << 1) << 1);
					entry_x = kind_offset - 0x10u;
					player->x = entry_x;
					record = 0xE00u;
					player->x_speed = 0xE00;
					player->player.player_state = 0x26u;
					player->animation = 0xBAu;
					command = 0x1601u;
					vector_queue_sound(command);
					break;
				}
			}
			if (L_038159)
			{
				drop_offset = (int8_t)((((((uint32_t)player->kind << 1) << 1) << 1) << 1) << 1);
				drop_x = drop_offset + 0xD0u;
				drop_x_high = (uint8_t)(drop_x >> 8);
				drop_x_low = (uint8_t)drop_x;
				player->x = ((uint32_t)drop_x_high << 8) | drop_x_low;
				ram.player_drop_x = ((uint32_t)drop_x_high << 8) | drop_x_low;
				player->y = 0xC0u;
				player->z = 0xD0u;
				ram.entry_tries_left = 8u;
				record = ADDRESS(player);
				vector_floor_ahead(OBJECT(record), &floor_cell, &no_floor);
				floor_value = (uint8_t)(floor_cell >> 8);
				for (;;)
				{
					if ((uint8_t)(floor_value + 1u) != 0u)
					{
						player->z_speed = -0x400;
						player->attributes = 0x40u;
						player->player.player_state = 0x27u;
						player->animation = 0xBBu;
						break;
					}
					player_x = player->x;
					moved_x = player_x - 0x10u;
					player->x = moved_x;
					drop_tries_before = ram.entry_tries_left;
					ram.entry_tries_left = drop_tries_before - 1u;
					if (drop_tries_before != 1u)
					{
						record = ADDRESS(player);
						vector_floor_ahead(OBJECT(record), &floor_cell, &no_floor);
						floor_value = (uint8_t)(floor_cell >> 8);
						continue;
					}
					player->x = ram.player_drop_x;
					do
					{
						scan_x = player->x;
						next_scan_x = scan_x + 0x10u;
						player->x = next_scan_x;
						record = ADDRESS(player);
						vector_floor_ahead(OBJECT(record), &floor_cell, &no_floor);
						floor_value = (uint8_t)(floor_cell >> 8);
					} while ((uint8_t)(floor_value + 1u) == 0u);
					player->z_speed = -0x400;
					player->attributes = 0x40u;
					player->player.player_state = 0x27u;
					player->animation = 0xBBu;
					break;
				}
				command = 0x1601u;
				vector_queue_sound(command);
			}
			player->flags = 0xC4u;
			player->player.status &= ~2u;
			player_reset_box(player);
		}
		player->box_height = 0x18u;
		player->box_dz = 0x18u;
		player->player.state_frames++;
		player->damage = 0u;
		player->attack = 0x13u;
	}
	else if (ram.players_stop_request == 0u)
		player->target_dy = controls;
	else
	{
		if (player->player.blink_frames != 0u)
		{
			player->player.blink_frames = 0u;
			player->flags = 0x80u;
		}
		AFTER(player, 1)->flags = 0u;
		AFTER(player, 1)->animation_flags |= 1u;
		player->player.controls = 0u;
		player->player.controls_pressed = 0u;
		if ((int8_t)player->player.teamed < 0)
		{
			record = player->player.partner;
			player_team_split(OBJECT(record), player);
			player->player.state_frames = 0u;
			OBJECT(record)->player.state_frames = 0u;
		}
	}
	if (player->player.frames_since_press < 0xEu)
		player->player.frames_since_press++;
	state_handlers = player_state_handlers_ADDRESS;
	switch ((int16_t)(uint8_t)((uint32_t)player->player.player_state << 1))
	{
	case 0:
		player_stand(state_handlers, player);
		return;
	case 2:
	case 92:
	case 114:
	case 126:
		player_keep_life(player);
		return;
	case 4:
		player_jump(player);
		return;
	case 6:
		player_fall(player);
		return;
	case 8:
		player_throw_carried_4(state_handlers, player);
		return;
	case 10:
		player_throw_carried_5(state_handlers, player);
		return;
	case 12:
		player_swing_6(player);
		return;
	case 14:
		player_swing_7(player);
		return;
	case 16:
		player_throw_weapon_8(state_handlers, player);
		return;
	case 18:
		player_attack_1(player);
		return;
	case 20:
		player_attack_2(player);
		return;
	case 22:
		player_attack_3(player);
		return;
	case 24:
		player_attack_finish(player);
		return;
	case 26:
		player_jump_kick(player);
		return;
	case 28:
	case 46:
	case 80:
		player_drop_after_crash(state_handlers, player);
		return;
	case 30:
		player_flung_back(player);
		return;
	case 32:
	case 36:
	case 38:
	case 58:
	case 60:
	case 70:
	case 72:
		player_wait_for_animation(state_handlers, player);
		return;
	case 34:
		player_squashed(player);
		return;
	case 40:
		player_knocked_flying(player);
		return;
	case 42:
		player_knocked_down(player);
		return;
	case 44:
		player_lying_down(player);
		return;
	case 48:
	case 50:
		player_knocked_up(state_handlers, player);
		return;
	case 52:
	case 54:
		player_stunned(state_handlers, player);
		return;
	case 56:
		player_grabbed(state_handlers, player);
		return;
	case 62:
		player_lose_life(player);
		return;
	case 64:
		player_game_over_start(player);
		return;
	case 66:
		player_game_over_rise(player);
		return;
	case 68:
		player_game_over_end(player);
		return;
	case 74:
		player_idle(player);
		return;
	case 76:
		player_jump_in(player);
		return;
	case 78:
		player_drop_in(player);
		return;
	case 82:
		player_choose_attack(player);
		return;
	case 84:
		player_hold_pose(state_handlers, player);
		return;
	case 86:
		player_throw_weapon_away(state_handlers, player);
		return;
	case 88:
		player_work_heavy_object(state_handlers, player);
		return;
	case 90:
		player_heave_heavy_object(state_handlers, player);
		return;
	case 94:
		player_end_on_animation(state_handlers, player);
		return;
	case 96:
		player_team_ready(state_handlers, player);
		return;
	case 98:
		player_team_start(player);
		return;
	case 100:
		player_team_move(player);
		return;
	case 102:
		player_team_jump(player);
		return;
	case 104:
		player_team_fall(player);
		return;
	case 106:
	case 108:
		player_attack_fall(state_handlers, player);
		return;
	case 110:
		player_team_thrown(state_handlers, player);
		return;
	case 112:
		player_team_attack_homer(OBJECT(record), state_handlers, player);
		return;
	case 116:
		player_grabbed_and_hit(state_handlers, player);
		return;
	case 118:
		player_escape(player);
		return;
	case 120:
		player_stuck_on_back(player);
		return;
	case 122:
		player_slide_down_back(player);
		return;
	case 124:
		player_peel_off_back(player);
		return;
	case 128:
		player_next_state_at_animation_end(state_handlers, player);
		return;
	case 130:
		player_land_at_animation_end(state_handlers, player);
		return;
	}
}

/* Checks the 8 places 8 pixels apart from x 40 at the player's depth for a way in: carry when one is a
   wall; the highest floor met in F3. */
uint32_t player_find_entry_floor(struct object *player)
{
	uint32_t wall = 0;
	uint16_t floor_height = 0;
	uint8_t places_before = 0;

	player->x = 0x40u;
	ram.entry_floor_height = 0;
	ram.entry_places_left = 8u;
	do
	{
		player_floor_at_next_place(player, &floor_height, &wall);
		if (wall)
			return wall;
		if (ram.entry_floor_height < (int8_t)floor_height)
			ram.entry_floor_height = (uint8_t)floor_height;
		player->x += 8u;
		places_before = ram.entry_places_left;
		ram.entry_places_left = places_before - 1u;
	} while (places_before != 1u);
	wall = 0u;
	return wall;
}

/* Player state 40: when its animation ends, the next state with bit 2 of its flags off; then takes its
   touches. */
void player_next_state_at_animation_end(uint16_t kind, struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		player_take_touches(kind, object);
		return;
	}
	object->parameter++;
	object->flags &= ~4u;
	player_take_touches(kind, object);
}

/* Player state 41: lands the player when its animation ends; until then takes its touches. */
void player_land_at_animation_end(uint16_t kind, struct object *object)
{
	if ((object->animation_flags & 1u) == 0u)
	{
		player_take_touches(kind, object);
		return;
	}
	player_land(object);
}

/* Runs each player's state: out, joining, playing, the continue's countdown, game over */
uint16_t update_players(void)
{
	uint16_t player = 0, slot = 0;
	uint8_t player_counter = 0;

	slot = ADDRESS(&ram.slot_credits);
	player_counter = 0u;
	do
	{
		player = player_records[(int8_t)((uint8_t)((uint32_t)player_counter << 1)) / 2];
		switch ((int8_t)(uint8_t)((uint32_t)BYTE_VARIABLE(PLAYER(player)->state)->value << 1))
		{
		case 0:
			player_out(player, COIN_SLOT(slot));
			break;
		case 2:
		case 10:
			player_join(player, COIN_SLOT(slot));
			break;
		case 4:
			player_playing(player, COIN_SLOT(slot));
			break;
		case 6:
			player_continue_countdown(player, COIN_SLOT(slot));
			break;
		case 8:
			player_game_over(player, COIN_SLOT(slot));
			break;
		}
		slot += 8u;
		player_counter = player_counter + 1u;
	} while (player_counter != 4u);
	return slot;
}

/* A player out of the game: not playing; a credit (its slot's own with separate coin slots) lets it join */
void player_out(uint16_t player, struct coin_slot *slot)
{
	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
	if (ram.separate_coin_slots != 0u)
	{
		if (slot->own_credits != 0u)
			BYTE_VARIABLE(PLAYER(player)->state)->value = 1u;
		return;
	}
	if (ram.credits != 0u)
		BYTE_VARIABLE(PLAYER(player)->state)->value = 1u;
}

/* A player who may join: start or a button with a credit gives it its lives, its place in
   players_in_game and a full life; a new player's last score goes into the high scores first; then it
   plays */
void player_join(uint16_t player, struct coin_slot *slot)
{
	uint32_t in_high_scores = 0;
	uint8_t last_score_high = 0, last_score_low = 0, new_lives = 0, place = 0, rank_taken = 0;
	uint16_t coins = 0, score_and_place = 0;
	uint8_t high_score_place = 0;
	uint8_t lives_added = 0, lives_before = 0;
	uint16_t coins_left = 0, credits_before = 0, credits_left = 0, last_score = 0, initial = 0;

	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
	if (ram.separate_coin_slots != 0u)
	{
		if ((BYTE_VARIABLE(PLAYER(player)->pressed)->value & BUTTONS_START_ATTACK_JUMP) == 0u)
			return;
		new_lives = BYTE_VARIABLE(PLAYER(player)->lives)->value;
		coins = slot->own_credits;
		do
		{
			lives_added = ram.lives_per_credit;
			lives_before = new_lives;
			new_lives = lives_before + lives_added;
			if ((uint8_t)(lives_before + lives_added) < lives_before)
				new_lives = 0xFFu;
			coins_left = coins - 1u;
			coins = coins_left;
		} while (coins_left != 0u);
		BYTE_VARIABLE(PLAYER(player)->lives)->value = new_lives;
		slot->own_credits = 0u;
	}
	else
	{
		if (ram.credits == 0u)
		{
			BYTE_VARIABLE(PLAYER(player)->state)->value = 0u;
			return;
		}
		if ((BYTE_VARIABLE(PLAYER(player)->pressed)->value & BUTTONS_START_ATTACK_JUMP) == 0u)
			return;
		credits_before = ram.credits;
		credits_left = credits_before - 1u;
		ram.credits = credits_left;
		BYTE_VARIABLE(PLAYER(player)->lives)->value += ram.lives_per_credit;
	}
	ram.players_playing |= PLAYER(player)->bit;
	BYTE_VARIABLE(PLAYER(player)->life)->value = 0x28u;
	BYTE_VARIABLE(PLAYER(player)->object_life)->value = 0x28u;
	PLAYER_COUNTERS(PLAYER(player)->countdown)->seconds = 0u;
	PLAYER_COUNTERS(PLAYER(player)->countdown)->frames = 0u;
	if (BYTE_VARIABLE(PLAYER(player)->state)->value == 5u)
	{
		BYTE_VARIABLE(PLAYER(player)->play_status)->value = 2u;
		BYTE_VARIABLE(PLAYER(player)->state)->value = 2u;
		return;
	}
	last_score = WORD_VARIABLE(PLAYER(player)->score)->value;
	last_score_high = (uint8_t)(last_score >> 8);
	last_score_low = (uint8_t)last_score;
	ram.new_high_score_points = ((uint32_t)last_score_high << 8) | last_score_low;
	WORD_VARIABLE(PLAYER(player)->score)->value = 0u;
	score_and_place = ((uint32_t)last_score_high << 8) | last_score_low;
	high_score_rank(&score_and_place, &in_high_scores);
	rank_taken = (uint8_t)(score_and_place >> 8);
	if (in_high_scores == 0u)
	{
		BYTE_VARIABLE(PLAYER(player)->play_status)->value = 2u;
		BYTE_VARIABLE(PLAYER(player)->state)->value = 2u;
		return;
	}
	high_score_place = rank_taken;
	initial = (((uint32_t)PLAYER(player)->initial_1 << 8u) | PLAYER(player)->initial_2);
	ram.new_high_score = initial;
	ram.new_high_score_initial_3 = PLAYER(player)->initial_3;
	ram.new_high_score_player = PLAYER(player)->number;
	place = high_score_place;
	insert_high_score(place);
	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 2u;
	BYTE_VARIABLE(PLAYER(player)->state)->value = 2u;
}

/* A player playing: when its lives run out it leaves players_in_game and its continue's countdown starts
   at 20 seconds, which the continue screen shows; with separate coin slots its slot's coins add lives */
void player_playing(uint16_t player, struct coin_slot *slot)
{
	uint8_t new_lives = 0;
	uint16_t coins = 0;
	uint8_t lives_added = 0, lives_before = 0;
	uint16_t coins_left = 0;

	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 2u;
	if (BYTE_VARIABLE(PLAYER(player)->lives)->value == 0u)
	{
		ram.players_playing &= ~PLAYER(player)->bit;
		ram.continue_player = PLAYER(player)->number;
		PLAYER_COUNTERS(PLAYER(player)->countdown)->seconds = 0u;
		PLAYER_COUNTERS(PLAYER(player)->countdown)->frames = 0u;
		PLAYER_COUNTERS(PLAYER(player)->countdown)->seconds = 0x20u;
		ram.continue_seconds = 0x20u;
		ram.continue_frames = 0u;
		BYTE_VARIABLE(PLAYER(player)->play_status)->value = 1u;
		BYTE_VARIABLE(PLAYER(player)->state)->value = 3u;
		return;
	}
	if (ram.separate_coin_slots == 0u || slot->own_credits == 0u)
		return;
	new_lives = BYTE_VARIABLE(PLAYER(player)->lives)->value;
	coins = slot->own_credits;
	do
	{
		lives_added = ram.lives_per_credit;
		lives_before = new_lives;
		new_lives = lives_before + lives_added;
		if ((uint8_t)(lives_before + lives_added) < lives_before)
			new_lives = 0xFFu;
		coins_left = coins - 1u;
		coins = coins_left;
	} while (coins_left != 0u);
	BYTE_VARIABLE(PLAYER(player)->lives)->value = new_lives;
	slot->own_credits = 0u;
}

/* A player whose lives ran out: a credit lets it join again; else its countdown loses a second each 60
   frames while the gauges are shown, and at 0 it is game over */
void player_continue_countdown(uint16_t player, struct coin_slot *slot)
{
	uint8_t seconds_left = 0;
	struct player_counters *countdown_digits = NULL;

	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 1u;
	if (ram.separate_coin_slots != 0u)
	{
		if (slot->own_credits != 0u)
		{
			BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
			BYTE_VARIABLE(PLAYER(player)->state)->value = 5u;
			return;
		}
	}
	else if (ram.credits != 0u)
	{
		BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
		BYTE_VARIABLE(PLAYER(player)->state)->value = 5u;
		return;
	}
	if (ram.gauges_shown != 0u)
	{
		countdown_digits = PLAYER_COUNTERS(PLAYER(player)->countdown);
		countdown_digits->frames++;
		if (countdown_digits->frames == 0x3Cu)
		{
			countdown_digits->frames = 0u;
			seconds_left = bcd_add8(0x99u, countdown_digits->seconds);
			countdown_digits->seconds = seconds_left;
			if (seconds_left == 0x99u)
			{
				countdown_digits->seconds = 0u;
				countdown_digits->frames = 0u;
				BYTE_VARIABLE(PLAYER(player)->credit_given)->value = 0u;
				BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
				BYTE_VARIABLE(PLAYER(player)->state)->value = 4u;
			}
		}
	}
}

/* A player's game over: C0 frames during which a credit still lets it in, then out of the game */
void player_game_over(uint16_t player, struct coin_slot *slot)
{
	struct player_counters *countdown = NULL;

	BYTE_VARIABLE(PLAYER(player)->play_status)->value = 0u;
	slot->credit_given = 0u;
	countdown = PLAYER_COUNTERS(PLAYER(player)->countdown);
	countdown->seconds++;
	if (PLAYER_COUNTERS(PLAYER(player)->countdown)->seconds < 0xC0u)
	{
		player_out(player, slot);
		return;
	}
	PLAYER_COUNTERS(PLAYER(player)->countdown)->seconds = 0u;
	PLAYER_COUNTERS(PLAYER(player)->countdown)->frames = 0u;
	BYTE_VARIABLE(PLAYER(player)->state)->value = 0u;
}

/* Counts the players in players_in_game into player_count, at least 1 */
void count_players_in_game(void)
{
	uint8_t players_left = 0, playing_bits = 0;
	uint8_t players_before = 0;

	ram.player_count = 0u;
	playing_bits = ram.players_playing;
	players_left = 4u;
	do
	{
		if ((playing_bits & 1u) != 0u)
			ram.player_count++;
		playing_bits = playing_bits >> 1;
		players_before = players_left;
		players_left = players_before - 1u;
	} while (players_before != 1u);
	if (ram.player_count == 0u)
		ram.player_count++;
}

/* Outside the attract, gives the points of each beaten enemy to the player who beat it, through the
   score jobs */
void award_enemy_points(void)
{
	uint8_t points_code = 0;
	uint16_t job = 0;
	struct object *object = NULL;
	uint8_t points = 0, objects_before = 0;

	if (ram.in_attract != 0u)
		return;
	object = OBJECT_NUMBER(14);
	ram.points_objects_left = 8u;
	do
	{
		points = object->points;
		points_code = points;
		if ((int8_t)points < 0 && (points_code & 0x40u) == 0u)
		{
			ram.enemy_points = points_code;
			job = ((uint32_t)(uint8_t)((((((ram.enemy_points & 0x30u) >> 1) >> 1) >> 1) >> 1) + 3u) << 8) | (points_code & 0xFu);
			queue_job(job);
			object->points = 0u;
		}
		object = AFTER(object, 1);
		objects_before = ram.points_objects_left;
		ram.points_objects_left = objects_before - 1u;
	} while (objects_before != 1u);
}
