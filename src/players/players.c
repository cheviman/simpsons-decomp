/**
 *    Name:        players/players.c
 *    Description: the four players run each frame with their controls, and how a player joins the stage
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the four players with their controls, adding up their scroll requests; at a stage's end, once all
   four stand idle, says so and removes what they carry. */
void player_run_all(void)
{
	uint8_t idle_players = 0, players_left = 0, buttons_now = 0, pressed_buttons = 0;
	struct object *player_2 = NULL;
	struct object *held = NULL;

	ram.players_idle_count = 0u;
	ram.heavy_object_workers = 0;
	ram.players_push_y = 0;
	buttons_now = ELEMENT(ram.player_controls, 0);
	pressed_buttons = ELEMENT(ram.player_controls, 2);
	ram.running_player_values = ADDRESS(&ram.player_variables);
	player_run(PLAYER_VALUES(ADDRESS(&ram.player_variables)), buttons_now, pressed_buttons, OBJECT_NUMBER(0), 1u, 0u);
	buttons_now = ELEMENT(ram.player_controls, 4);
	pressed_buttons = ELEMENT(ram.player_controls, 6);
	ram.running_player_values = ADDRESS(&ram.homer_lives);
	player_run(PLAYER_VALUES(ADDRESS(&ram.homer_lives)), buttons_now, pressed_buttons, OBJECT_NUMBER(2), 2u, 1u);
	buttons_now = ELEMENT(ram.player_controls, 8);
	pressed_buttons = ELEMENT(ram.player_controls, 10);
	ram.running_player_values = ADDRESS(&ram.bart_lives);
	player_run(PLAYER_VALUES(ADDRESS(&ram.bart_lives)), buttons_now, pressed_buttons, OBJECT_NUMBER(4), 4u, 2u);
	buttons_now = ELEMENT(ram.player_controls, 12);
	pressed_buttons = ELEMENT(ram.player_controls, 14);
	ram.running_player_values = ADDRESS(&ram.lisa_lives);
	player_run(PLAYER_VALUES(ADDRESS(&ram.lisa_lives)), buttons_now, pressed_buttons, OBJECT_NUMBER(6), 8u, 3u);
	ram.players_all_idle = 0u;
	if (ram.players_stop_request != 0u)
	{
		idle_players = ram.players_idle_count;
		if (idle_players != 4u)
			return;
		ram.players_all_idle = idle_players;
		player_2 = OBJECT_NUMBER(0);
		for (players_left = 4u; players_left != 0u; players_left--)
		{
			if (player_2->flags != OBJECT_FREE)
			{
				held = OBJECT(player_2->player.held);
				if (ADDRESS(held) != 0u && (player_2->player.held >> 8) != 0u)
					held->flags = OBJECT_FREE;
			}
			player_2 = AFTER(player_2, 2);
		}
	}
}

/* Runs one player: brings a new or rejoining one in (full life unless it rejoins), jumping, dropping
   from above or blinking, then takes its controls and runs its state. */
void player_run(struct player_values *record, uint8_t buttons_now, uint8_t pressed_buttons, struct object *player, uint8_t bit, uint8_t number)
{
	uint8_t scene_number = 0, status = 0;
	struct object *partner_object = NULL;

	if ((bit & ram.players_playing) == 0u)
	{
		ram.players_idle_count++;
		return;
	}
	if (record->entry_status == 0u)
	{
		if (ram.players_all_idle != 0u)
		{
			ram.players_idle_count++;
			return;
		}
		status = player->player.status;
		player->animation = ANIMATION_RESTART;
		fill_bytes(ADDRESS(player) + 0x1Cu, 0u, 0x3Du);
		player->player.status = status;
		if ((status & 2u) == 0u)
		{
			player->attributes = 0u;
			player->vitality = 0x28u;
			record->kept_life = 0x28u;
		}
		player->shadow_player |= number << 4;
		AFTER(player, 1)->shadow_player = player->shadow_player;
		player->vitality = record->kept_life;
		record->entry_status = 1u;
		if ((player->player.status & 2u) != 0u)
		{
			player_start_blinking(player);
			player_entered(ADDRESS(record), player);
			return;
		}
		scene_number = ram.scene;
		if (scene_number == SCENE_CEMETERY || scene_number == SCENE_STAGE_8)
		{
			player_start_drop_in(player);
			return;
		}
		player->y = 0xB8;
		for (ram.entry_tries_left = 4u; ram.entry_tries_left != 0u; ram.entry_tries_left--)
		{
			if (player_find_entry_floor(player) == 0u)
			{
				player_start_jump_in(player);
				return;
			}
			player->y -= 8;
		}
		player->y = 0xB8;
		for (ram.entry_tries_left = 9u; ram.entry_tries_left != 0u; ram.entry_tries_left--)
		{
			if (player_find_entry_floor(player) == 0u)
			{
				player_start_jump_in(player);
				return;
			}
			player->y += 8;
		}
		player_start_drop_in(player);
		return;
	}
	if (ram.players_stop_request == 0u)
	{
		player->target_dy = (buttons_now << 8) | pressed_buttons;
		player_run_state(ADDRESS(record), player);
		return;
	}
	if (player->player.blink_frames != 0u)
	{
		player->player.blink_frames = 0u;
		player->flags = OBJECT_SHOWN;
	}
	AFTER(player, 1)->flags = OBJECT_FREE;
	AFTER(player, 1)->animation_flags |= ANIMATION_ENDED;
	player->player.controls = 0u;
	player->player.controls_pressed = 0u;
	if (player->player.teamed >= 0)
	{
		player_run_state(ADDRESS(record), player);
		return;
	}
	partner_object = OBJECT(player->player.partner);
	player_team_split(partner_object, player);
	player->player.state_frames = 0u;
	partner_object->player.state_frames = 0u;
	player_run_state(ADDRESS(partner_object), player);
}

/* Has the player come in falling from above, over the first place with a floor. */
void player_start_drop_in(struct object *player)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	uint16_t drop_offset = 0;

	drop_offset = (int8_t)(player->kind << 5);
	player->x = drop_offset + 0xD0u;
	ram.player_drop_x = player->x;
	player->y = 0xC0;
	player->z = 0xD0;
	for (ram.entry_tries_left = 8u; ram.entry_tries_left != 0u; ram.entry_tries_left--)
	{
		vector_floor_ahead(player, &floor_value, &no_floor);
		if (floor_value != 0xFFu)
		{
			player_drop_in_here(player, player);
			return;
		}
		player->x -= 0x10u;
	}
	player->x = ram.player_drop_x;
	do
	{
		player->x += 0x10u;
		vector_floor_ahead(player, &floor_value, &no_floor);
	} while (floor_value == 0xFFu);
	player_drop_in_here(player, player);
}

/* Has the player fall in over the place it is at, with a sound. */
void player_drop_in_here(struct object *left_in_x, struct object *player)
{
	player->z_speed = -0x400;
	player->attributes = OBJECT_FACES_LEFT;
	player->player.player_state = PLAYER_DROP_IN;
	player->animation = ANIMATION_RESTART | 0x3Bu;
	vector_queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(ADDRESS(left_in_x), player);
}

/* Looks for a way in at the player's depth, checking 8 places 8 pixels apart: reports a wall if one is
   met and keeps the highest floor. */
uint32_t player_find_entry_floor(struct object *player)
{
	uint32_t wall = 0;
	int8_t floor_height = 0;

	player->x = 0x40u;
	ram.entry_floor_height = 0;
	for (ram.entry_places_left = 8u; ram.entry_places_left != 0u; ram.entry_places_left--)
	{
		player_floor_at_next_place(player, &floor_height, &wall);
		if (wall)
			return wall;
		if (ram.entry_floor_height < floor_height)
			ram.entry_floor_height = floor_height;
		player->x += 8u;
	}
	return wall;
}

/* Has the player come in jumping from the left. */
void player_start_jump_in(struct object *player)
{
	uint16_t kind_offset = 0;

	player->z = (uint8_t)ram.entry_floor_height + 0x20u;
	player->z_speed = 0x100;
	kind_offset = (int8_t)(player->kind << 5);
	player->x = kind_offset - 0x10u;
	player->x_speed = 0xE00;
	player->player.player_state = PLAYER_JUMP_IN;
	player->animation = ANIMATION_RESTART | 0x3Au;
	vector_queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(0xE00u, player);
}

/* The player is in: its box and flags, then its state. */
void player_entered(uint16_t left_in_x, struct object *player)
{
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	player->player.status &= ~2u;
	player_reset_box(player);
	player->box_height = 0x18u;
	player->box_dz = 0x18u;
	player->player.state_frames++;
	player->damage = 0u;
	player->attack = HIT_SEND_FLYING;
	player_run_state(left_in_x, player);
}

/* Runs the player's state. */
void player_run_state(uint16_t left_in_x, struct object *player)
{
	if (player->player.frames_since_press < 0xEu)
		player->player.frames_since_press++;
	switch (player->player.player_state)
	{
	case PLAYER_STAND:
		player_stand(player);
		return;
	case PLAYER_HOLDS_BALLOON:
	case PLAYER_KEEP_LIFE:
	case PLAYER_KEEP_LIFE_2:
	case PLAYER_KEEP_LIFE_3:
		player_keep_life(player);
		return;
	case PLAYER_JUMP:
		player_jump(player);
		return;
	case PLAYER_FALL:
		player_fall(player);
		return;
	case PLAYER_THROW_THROWABLE:
		player_throw_throwable(player);
		return;
	case PLAYER_THROW_OBSTACLE:
		player_throw_obstacle(player);
		return;
	case PLAYER_BROOM_SWING:
		player_broom_swing(player);
		return;
	case PLAYER_HAMMER_SWING:
		player_hammer_swing(player);
		return;
	case PLAYER_SLINGSHOT_SHOT:
		player_slingshot_shot(player);
		return;
	case PLAYER_ATTACK_1:
		player_attack_1(player);
		return;
	case PLAYER_ATTACK_2:
		player_attack_2(player);
		return;
	case PLAYER_ATTACK_3:
		player_attack_3(player);
		return;
	case PLAYER_ATTACK_FINISH:
		player_attack_finish(player);
		return;
	case PLAYER_JUMP_KICK:
		player_jump_kick(player);
		return;
	case PLAYER_DROP_AFTER_CRASH:
	case PLAYER_CRASHED:
	case PLAYER_DROP_AFTER_CRASH_2:
		player_drop_after_crash(player);
		return;
	case PLAYER_FLUNG_BACK:
		player_flung_back(player);
		return;
	case PLAYER_WAIT_FOR_ANIMATION:
	case PLAYER_WAIT_FOR_ANIMATION_2:
	case PLAYER_WAIT_FOR_ANIMATION_3:
	case PLAYER_PICKS_UP:
	case PLAYER_WAIT_FOR_ANIMATION_4:
	case PLAYER_WAIT_FOR_ANIMATION_5:
	case PLAYER_WAIT_FOR_ANIMATION_6:
		player_wait_for_animation(player);
		return;
	case PLAYER_SQUASHED:
		player_squashed(player);
		return;
	case PLAYER_KNOCKED_FLYING:
		player_knocked_flying(player);
		return;
	case PLAYER_KNOCKED_DOWN:
		player_knocked_down(player);
		return;
	case PLAYER_LYING_DOWN:
		player_lying_down(player);
		return;
	case PLAYER_KNOCKED_UP:
	case PLAYER_KNOCKED_UP_2:
		player_knocked_up(player);
		return;
	case PLAYER_STUNNED:
	case PLAYER_STUNNED_2:
		player_stunned(player);
		return;
	case PLAYER_HELD:
		player_grabbed(player);
		return;
	case PLAYER_LOSE_LIFE:
		player_lose_life(player);
		return;
	case PLAYER_GAME_OVER_START:
		player_game_over_start(player);
		return;
	case PLAYER_GAME_OVER_RISE:
		player_game_over_rise(player);
		return;
	case PLAYER_GAME_OVER_END:
		player_game_over_end(player);
		return;
	case PLAYER_IDLE:
		player_idle(player);
		return;
	case PLAYER_JUMP_IN:
		player_jump_in(player);
		return;
	case PLAYER_DROP_IN:
		player_drop_in(player);
		return;
	case PLAYER_CHOOSE_ATTACK:
		player_choose_attack(player);
		return;
	case PLAYER_HOLD_POSE:
		player_hold_pose(player);
		return;
	case PLAYER_THROW_WEAPON_AWAY:
		player_throw_weapon_away(player);
		return;
	case PLAYER_WORK_HEAVY_OBJECT:
		player_work_heavy_object(player);
		return;
	case PLAYER_HEAVE_HEAVY_OBJECT:
		player_heave_heavy_object(player);
		return;
	case PLAYER_END_ON_ANIMATION:
		player_end_on_animation(LOOK_LEFT_BY_STATE, player);
		return;
	case PLAYER_TEAM_READY:
		player_team_ready(player);
		return;
	case PLAYER_TEAM_START:
		player_team_start(player);
		return;
	case PLAYER_TEAM_MOVE:
		player_team_move(player);
		return;
	case PLAYER_TEAM_JUMP:
		player_team_jump(player);
		return;
	case PLAYER_TEAM_FALL:
		player_team_fall(player);
		return;
	case PLAYER_ATTACK_FALL:
	case PLAYER_ATTACK_FALL_2:
		player_attack_fall(LOOK_LEFT_BY_STATE, player);
		return;
	case PLAYER_TEAM_THROWN:
		player_team_thrown(player);
		return;
	case PLAYER_TEAM_ATTACK_HOMER:
		player_team_attack_homer(OBJECT(left_in_x), player);
		return;
	case PLAYER_GRABBED_AND_HIT:
		player_grabbed_and_hit(player);
		return;
	case PLAYER_ESCAPE:
		player_escape(player);
		return;
	case PLAYER_STUCK_ON_BACK:
		player_stuck_on_back(player);
		return;
	case PLAYER_SLIDE_DOWN_BACK:
		player_slide_down_back(player);
		return;
	case PLAYER_PEEL_OFF_BACK:
		player_peel_off_back(player);
		return;
	case PLAYER_NEXT_STATE_AT_ANIMATION_END:
		player_next_state_at_animation_end(player);
		return;
	case PLAYER_LAND_AT_ANIMATION_END:
		player_land_at_animation_end(player);
		return;
	}
}

/* Player state: when its animation ends, moves on to the next state and clears one of its flags;
   meanwhile takes its touches. */
void player_next_state_at_animation_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_take_touches(LOOK_LEFT_BY_STATE, object);
		return;
	}
	object->parameter++;
	object->flags &= ~OBJECT_INVULNERABLE;
	player_take_touches(LOOK_LEFT_BY_STATE, object);
}

/* Player state: lands the player when its animation ends; until then takes its touches. */
void player_land_at_animation_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
	{
		player_take_touches(LOOK_LEFT_BY_STATE, object);
		return;
	}
	player_land(object);
}

/* Runs each player's state: out, joining, playing, the continue's countdown, game over */
void update_players(void)
{
	struct coin_slot *coin = NULL;
	const struct player *player = NULL;
	uint8_t player_counter = 0;

	coin = COIN_SLOT(ADDRESS(&ram.slot_credits));
	for (player_counter = 0u; player_counter < 4u; player_counter++)
	{
		player = player_records[player_counter];
		switch (BYTE_VARIABLE(player->state)->value & 0x7Fu)
		{
		case PLAYER_OUT:
			player_out(player, coin);
			break;
		case PLAYER_JOIN:
		case PLAYER_JOIN_AGAIN:
			player_join(player, coin);
			break;
		case PLAYER_PLAYING:
			player_playing(player, coin);
			break;
		case PLAYER_CONTINUE_COUNTDOWN:
			player_continue_countdown(player, coin);
			break;
		case PLAYER_GAME_OVER:
			player_game_over(player, coin);
			break;
		}
		coin = AFTER(coin, 1);
	}
}

/* A player out of the game: not playing; a credit (its slot's own with separate coin slots) lets it join */
void player_out(const struct player *player, struct coin_slot *slot)
{
	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
	if (ram.separate_coin_slots != 0u)
	{
		if (slot->own_credits != 0u)
			BYTE_VARIABLE(player->state)->value = PLAYER_JOIN;
		return;
	}
	if (ram.credits != 0u)
		BYTE_VARIABLE(player->state)->value = PLAYER_JOIN;
}

/* A player who may join: start or a button with a credit gives it its lives, its place in
   players_in_game and a full life; a new player's last score goes into the high scores first; then it
   plays */
void player_join(const struct player *player, struct coin_slot *slot)
{
	uint32_t in_high_scores = 0;
	uint8_t new_lives = 0, lives_added = 0, lives_before = 0;
	int8_t rank_taken = 0;
	uint16_t coins = 0, last_score = 0;

	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
	if (ram.separate_coin_slots != 0u)
	{
		if ((BYTE_VARIABLE(player->pressed)->value & BUTTONS_START_ATTACK_JUMP) == 0u)
			return;
		new_lives = BYTE_VARIABLE(player->lives)->value;
		coins = slot->own_credits;
		do
		{
			lives_added = ram.lives_per_credit;
			lives_before = new_lives;
			new_lives = lives_before + lives_added;
			if ((uint8_t)(lives_before + lives_added) < lives_before)
				new_lives = 0xFFu;
			coins--;
		} while (coins != 0u);
		BYTE_VARIABLE(player->lives)->value = new_lives;
		slot->own_credits = 0u;
	}
	else
	{
		if (ram.credits == 0u)
		{
			BYTE_VARIABLE(player->state)->value = PLAYER_OUT;
			return;
		}
		if ((BYTE_VARIABLE(player->pressed)->value & BUTTONS_START_ATTACK_JUMP) == 0u)
			return;
		ram.credits--;
		BYTE_VARIABLE(player->lives)->value += ram.lives_per_credit;
	}
	ram.players_playing |= player->bit;
	BYTE_VARIABLE(player->life)->value = 0x28u;
	BYTE_VARIABLE(player->object_life)->value = 0x28u;
	PLAYER_COUNTERS(player->countdown)->seconds = 0u;
	PLAYER_COUNTERS(player->countdown)->frames = 0u;
	if (BYTE_VARIABLE(player->state)->value == PLAYER_JOIN_AGAIN)
	{
		BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_PLAYING;
		BYTE_VARIABLE(player->state)->value = PLAYER_PLAYING;
		return;
	}
	last_score = WORD_VARIABLE(player->score)->value;
	ram.new_high_score_points = last_score;
	WORD_VARIABLE(player->score)->value = 0u;
	high_score_rank(&last_score, &in_high_scores);
	rank_taken = last_score >> 8;
	if (in_high_scores == 0u)
	{
		BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_PLAYING;
		BYTE_VARIABLE(player->state)->value = PLAYER_PLAYING;
		return;
	}
	ram.new_high_score = ((player->initial_1 << 8) | player->initial_2);
	ram.new_high_score_initial_3 = player->initial_3;
	ram.new_high_score_player = player->number;
	insert_high_score(rank_taken);
	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_PLAYING;
	BYTE_VARIABLE(player->state)->value = PLAYER_PLAYING;
}

/* A player playing: when its lives run out it leaves players_in_game and its continue's countdown starts
   at 20 seconds, which the continue screen shows; with separate coin slots its slot's coins add lives */
void player_playing(const struct player *player, struct coin_slot *slot)
{
	uint8_t new_lives = 0;
	uint16_t coins = 0;
	uint8_t lives_added = 0, lives_before = 0;

	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_PLAYING;
	if (BYTE_VARIABLE(player->lives)->value == 0u)
	{
		ram.players_playing &= ~player->bit;
		ram.continue_player = player->number;
		PLAYER_COUNTERS(player->countdown)->seconds = 0u;
		PLAYER_COUNTERS(player->countdown)->frames = 0u;
		PLAYER_COUNTERS(player->countdown)->seconds = 0x20u;
		ram.continue_seconds = 0x20u;
		ram.continue_frames = 0u;
		BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_CONTINUING;
		BYTE_VARIABLE(player->state)->value = PLAYER_CONTINUE_COUNTDOWN;
		return;
	}
	if (ram.separate_coin_slots == 0u || slot->own_credits == 0u)
		return;
	new_lives = BYTE_VARIABLE(player->lives)->value;
	coins = slot->own_credits;
	do
	{
		lives_added = ram.lives_per_credit;
		lives_before = new_lives;
		new_lives = lives_before + lives_added;
		if ((uint8_t)(lives_before + lives_added) < lives_before)
			new_lives = 0xFFu;
		coins--;
	} while (coins != 0u);
	BYTE_VARIABLE(player->lives)->value = new_lives;
	slot->own_credits = 0u;
}

/* A player whose lives ran out: a credit lets it join again; else its countdown loses a second each 60
   frames while the gauges are shown, and at 0 it is game over */
void player_continue_countdown(const struct player *player, struct coin_slot *slot)
{
	struct player_counters *countdown_digits = NULL;

	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_CONTINUING;
	if (ram.separate_coin_slots != 0u)
	{
		if (slot->own_credits != 0u)
		{
			BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
			BYTE_VARIABLE(player->state)->value = PLAYER_JOIN_AGAIN;
			return;
		}
	}
	else if (ram.credits != 0u)
	{
		BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
		BYTE_VARIABLE(player->state)->value = PLAYER_JOIN_AGAIN;
		return;
	}
	if (ram.gauges_shown != 0u)
	{
		countdown_digits = PLAYER_COUNTERS(player->countdown);
		if (++countdown_digits->frames == 0x3Cu)
		{
			countdown_digits->frames = 0u;
			countdown_digits->seconds = bcd_add8(0x99u, countdown_digits->seconds);
			if (countdown_digits->seconds == 0x99u)
			{
				countdown_digits->seconds = 0u;
				countdown_digits->frames = 0u;
				BYTE_VARIABLE(player->credit_given)->value = 0u;
				BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
				BYTE_VARIABLE(player->state)->value = PLAYER_GAME_OVER;
			}
		}
	}
}

/* A player's game over: 192 frames during which a credit still lets it in, then it is out of the game. */
void player_game_over(const struct player *player, struct coin_slot *slot)
{
	struct player_counters *countdown = NULL;

	BYTE_VARIABLE(player->play_status)->value = PLAY_STATUS_OUT;
	slot->credit_given = 0u;
	countdown = PLAYER_COUNTERS(player->countdown);
	countdown->seconds++;
	if (PLAYER_COUNTERS(player->countdown)->seconds < 0xC0u)
	{
		player_out(player, slot);
		return;
	}
	PLAYER_COUNTERS(player->countdown)->seconds = 0u;
	PLAYER_COUNTERS(player->countdown)->frames = 0u;
	BYTE_VARIABLE(player->state)->value = PLAYER_OUT;
}

/* Counts the players in players_in_game into player_count, at least 1 */
void count_players_in_game(void)
{
	uint8_t players_left = 0, playing_bits = 0;

	ram.player_count = 0u;
	playing_bits = ram.players_playing;
	for (players_left = 4u; players_left != 0u; players_left--)
	{
		if ((playing_bits & 1u) != 0u)
			ram.player_count++;
		playing_bits >>= 1;
	}
	if (ram.player_count == 0u)
		ram.player_count++;
}

/* Outside the attract, gives the points of each beaten enemy to the player who beat it, through the
   score jobs */
void award_enemy_points(void)
{
	struct object *object = NULL;
	uint8_t points = 0;

	if (ram.in_attract != 0u)
		return;
	object = OBJECT_NUMBER(14);
	for (ram.points_objects_left = 8u; ram.points_objects_left != 0u; ram.points_objects_left--)
	{
		points = object->points;
		if ((points & 0x80u) != 0u && (points & 0x40u) == 0u)
		{
			ram.enemy_points = points;
			queue_job(((ram.enemy_points & 0x30u) >> 4) + 3u, points & 0xFu);
			object->points = 0u;
		}
		object = AFTER(object, 1);
	}
}
