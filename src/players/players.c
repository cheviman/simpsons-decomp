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
	ram.window_bank = PLAYERS_DATA;
	ram.players_idle_count = 0;
	ram.heavy_object_workers = 0;
	ram.players_push_y = 0;
	uint8_t buttons_now = ELEMENT(ram.player_controls, 0);
	uint8_t pressed_buttons = ELEMENT(ram.player_controls, 2);
	set_running_player_values(PLAYER_VALUES_NUMBER(0));
	player_run(PLAYER_VALUES_NUMBER(0), buttons_now, pressed_buttons, OBJECT_NUMBER(0), 1, 0);
	buttons_now = ELEMENT(ram.player_controls, 4);
	pressed_buttons = ELEMENT(ram.player_controls, 6);
	set_running_player_values(PLAYER_VALUES_NUMBER(1));
	player_run(PLAYER_VALUES_NUMBER(1), buttons_now, pressed_buttons, OBJECT_NUMBER(2), 2, 1);
	buttons_now = ELEMENT(ram.player_controls, 8);
	pressed_buttons = ELEMENT(ram.player_controls, 10);
	set_running_player_values(PLAYER_VALUES_NUMBER(2));
	player_run(PLAYER_VALUES_NUMBER(2), buttons_now, pressed_buttons, OBJECT_NUMBER(4), 4, 2);
	buttons_now = ELEMENT(ram.player_controls, 12);
	pressed_buttons = ELEMENT(ram.player_controls, 14);
	set_running_player_values(PLAYER_VALUES_NUMBER(3));
	player_run(PLAYER_VALUES_NUMBER(3), buttons_now, pressed_buttons, OBJECT_NUMBER(6), 8, 3);
	ram.players_all_idle = 0;
	if (ram.players_stop_request)
	{
		uint8_t idle_players = ram.players_idle_count;

		if (idle_players != 4)
			return;
		ram.players_all_idle = idle_players;
		struct object *player = OBJECT_NUMBER(0);
		for (uint8_t players_left = 4; players_left != 0; players_left--)
		{
			if (player->flags != OBJECT_FREE)
			{
				if (holds_object(player))
					held_object_of(player)->flags = OBJECT_FREE;
			}
			player = AFTER(player, 2);
		}
	}
}

/* Runs one player: brings a new or rejoining one in (full life unless it rejoins), jumping, dropping
   from above or blinking, then takes its controls and runs its state. */
void player_run(struct player_values *record, uint8_t buttons_now, uint8_t pressed_buttons, struct object *player, uint8_t bit, uint8_t number)
{
	if (!(bit & ram.players_playing))
	{
		ram.players_idle_count++;
		return;
	}
	if (record->entry_status == 0)
	{
		if (ram.players_all_idle)
		{
			ram.players_idle_count++;
			return;
		}
		uint8_t status = player->player.status;
		player->animation = ANIMATION_RESTART;
		CLEAR_FIELDS(player, damage, per_kind_58);
		player->player.status = status;
		if (!(status & 2))
		{
			player->attributes = 0;
			player->vitality = 40;
			record->kept_life = 40;
		}
		player->shadow_player |= number << 4;
		AFTER(player, 1)->shadow_player = player->shadow_player;
		player->vitality = record->kept_life;
		record->entry_status = 1;
		if (player->player.status & 2)
		{
			player_start_blinking(player);
			player_entered(ADDRESS(record), player);
			return;
		}
		uint8_t scene_number = ram.scene;
		if (scene_number == SCENE_CEMETERY || scene_number == SCENE_STAGE_8)
		{
			player_start_drop_in(player);
			return;
		}
		player->y = 184;
		for (ram.entry_tries_left = 4; ram.entry_tries_left != 0; ram.entry_tries_left--)
		{
			if (!player_find_entry_floor(player))
			{
				player_start_jump_in(player);
				return;
			}
			player->y -= 8;
		}
		player->y = 184;
		for (ram.entry_tries_left = 9; ram.entry_tries_left != 0; ram.entry_tries_left--)
		{
			if (!player_find_entry_floor(player))
			{
				player_start_jump_in(player);
				return;
			}
			player->y += 8;
		}
		player_start_drop_in(player);
		return;
	}
	if (!ram.players_stop_request)
	{
		player->target_dy = (buttons_now << 8) | pressed_buttons;
		player_run_state(ADDRESS(record), player);
		return;
	}
	if (player->player.blink_frames != 0)
	{
		player->player.blink_frames = 0;
		player->flags = OBJECT_SHOWN;
	}
	AFTER(player, 1)->flags = OBJECT_FREE;
	AFTER(player, 1)->animation_flags |= ANIMATION_ENDED;
	player->player.controls = 0;
	player->player.controls_pressed = 0;
	if (player->player.teamed >= 0)
	{
		player_run_state(ADDRESS(record), player);
		return;
	}
	struct object *partner_object = player_partner_of(player);
	player_team_split(partner_object, player);
	player->player.state_frames = 0;
	partner_object->player.state_frames = 0;
	player_run_state(ADDRESS(partner_object), player);
}

/* Has the player come in falling from above, over the first place with a floor. */
void player_start_drop_in(struct object *player)
{
	uint16_t drop_offset = (int8_t)(player->kind << 5);

	player->x = drop_offset + 208;
	ram.player_drop_x = player->x;
	player->y = 192;
	player->z = 208;
	for (ram.entry_tries_left = 8; ram.entry_tries_left != 0; ram.entry_tries_left--)
	{
		if (vector_floor_ahead(player) != 0xFF)
		{
			player_drop_in_here(player, player);
			return;
		}
		player->x -= 16;
	}
	player->x = ram.player_drop_x;
	uint8_t floor_value;
	do
	{
		player->x += 16;
		floor_value = vector_floor_ahead(player);
	} while (floor_value == 0xFF);
	player_drop_in_here(player, player);
}

/* Has the player fall in over the place it is at, with a sound. */
void player_drop_in_here(struct object *left_in_x, struct object *player)
{
	player->z_speed = -PIXELS(4);
	player->attributes = OBJECT_FACES_LEFT;
	player->player.player_state = PLAYER_DROP_IN;
	player->animation = ANIMATION_RESTART | 59;
	vector_queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(ADDRESS(left_in_x), player);
}

/* Looks for a way in at the player's depth, checking 8 places 8 pixels apart: reports a wall if one is
   met and keeps the highest floor. */
bool player_find_entry_floor(struct object *player)
{
	player->x = 64;
	ram.entry_floor_height = 0;
	bool wall = false;
	for (ram.entry_places_left = 8; ram.entry_places_left != 0; ram.entry_places_left--)
	{
		int8_t floor_height;

		wall = player_floor_at_next_place(player, &floor_height);
		if (wall)
			return true;
		if (ram.entry_floor_height < floor_height)
			ram.entry_floor_height = floor_height;
		player->x += 8;
	}
	return wall;
}

/* Has the player come in jumping from the left. */
void player_start_jump_in(struct object *player)
{
	player->z = (uint8_t)ram.entry_floor_height + 32;
	player->z_speed = PIXELS(1);
	uint16_t kind_offset = (int8_t)(player->kind << 5);
	player->x = kind_offset - 16;
	player->x_speed = PIXELS(14);
	player->player.player_state = PLAYER_JUMP_IN;
	player->animation = ANIMATION_RESTART | 58;
	vector_queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(0xE00, player);
}

/* The player is in: its box and flags, then its state. */
void player_entered(uint16_t left_in_x, struct object *player)
{
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	player->player.status &= ~2;
	player_reset_box(player);
	player->box_height = 24;
	player->box_dz = 24;
	player->player.state_frames++;
	player->damage = 0;
	player->attack = HIT_SEND_FLYING;
	player_run_state(left_in_x, player);
}

/* Runs the player's state. */
void player_run_state(uint16_t left_in_x, struct object *player)
{
	if (player->player.frames_since_press < 14u)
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
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->player.player_state++;
		object->flags &= ~OBJECT_INVULNERABLE;
	}
	player_take_touches(LOOK_LEFT_BY_STATE, object);
}

/* Player state: lands the player when its animation ends; until then takes its touches. */
void player_land_at_animation_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		player_take_touches(LOOK_LEFT_BY_STATE, object);
		return;
	}
	player_land(object);
}

/* Runs each player's state: out, joining, playing, the continue's countdown, game over */
void update_players(void)
{
	struct coin_slot *coin = COIN_SLOT_NUMBER(0);

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		const struct player *player = player_records[player_counter];

		switch (player_state_of(player)->value & 0x7F)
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
	player_play_status_of(player)->value = PLAY_STATUS_OUT;
	if (ram.separate_coin_slots)
	{
		if (slot->own_credits != 0)
			player_state_of(player)->value = PLAYER_JOIN;
		return;
	}
	if (ram.credits != 0)
		player_state_of(player)->value = PLAYER_JOIN;
}

/* Turns all the credits of the player's coin slot into lives, up to 255. */
static void player_turn_credits_into_lives(const struct player *player, struct coin_slot *slot)
{
	uint8_t new_lives = player_lives_of(player)->value;
	uint16_t coins = slot->own_credits;

	do
	{
		uint8_t lives_added = ram.lives_per_credit;
		uint8_t lives_before = new_lives;

		new_lives += lives_added;
		if ((uint8_t)(lives_before + lives_added) < lives_before)
			new_lives = 0xFF;
		coins--;
	} while (coins != 0);
	player_lives_of(player)->value = new_lives;
	slot->own_credits = 0;
}

/* A player who may join: start or a button with a credit gives it its lives, its place in
   players_in_game and a full life; a new player's last score goes into the high scores first; then it
   plays */
void player_join(const struct player *player, struct coin_slot *slot)
{
	player_play_status_of(player)->value = PLAY_STATUS_OUT;
	if (ram.separate_coin_slots)
	{
		if (!(player_pressed_of(player)->value & BUTTONS_START_ATTACK_JUMP))
			return;
		player_turn_credits_into_lives(player, slot);
	}
	else
	{
		if (ram.credits == 0)
		{
			player_state_of(player)->value = PLAYER_OUT;
			return;
		}
		if (!(player_pressed_of(player)->value & BUTTONS_START_ATTACK_JUMP))
			return;
		ram.credits--;
		player_lives_of(player)->value += ram.lives_per_credit;
	}
	ram.players_playing |= player->bit;
	player_life_of(player)->value = 40;
	player_object_life_of(player)->value = 40;
	player_countdown_of(player)->seconds = 0;
	player_countdown_of(player)->frames = 0;
	if (player_state_of(player)->value != PLAYER_JOIN_AGAIN)
	{
		uint16_t last_score = player_score_of(player)->value;

		ram.new_high_score_points = last_score;
		player_score_of(player)->value = 0;
		if (high_score_rank(last_score))
		{
			ram.new_high_score = (player->initial_1 << 8) | player->initial_2;
			ram.new_high_score_initial_3 = player->initial_3;
			ram.new_high_score_player = player->number;
			insert_high_score(ram.high_score_place_found);
		}
	}
	player_play_status_of(player)->value = PLAY_STATUS_PLAYING;
	player_state_of(player)->value = PLAYER_PLAYING;
}

/* A player playing: when its lives run out it leaves players_in_game and its continue's countdown starts
   at 20 seconds, which the continue screen shows; with separate coin slots its slot's coins add lives */
void player_playing(const struct player *player, struct coin_slot *slot)
{
	player_play_status_of(player)->value = PLAY_STATUS_PLAYING;
	if (player_lives_of(player)->value == 0)
	{
		ram.players_playing &= ~player->bit;
		ram.continue_player = player->number;
		player_countdown_of(player)->seconds = 0;
		player_countdown_of(player)->frames = 0;
		player_countdown_of(player)->seconds = 0x20;
		ram.continue_seconds = 0x20;
		ram.continue_frames = 0;
		player_play_status_of(player)->value = PLAY_STATUS_CONTINUING;
		player_state_of(player)->value = PLAYER_CONTINUE_COUNTDOWN;
		return;
	}
	if (!ram.separate_coin_slots || slot->own_credits == 0)
		return;
	player_turn_credits_into_lives(player, slot);
}

/* A player whose lives ran out: a credit lets it join again; else its countdown loses a second each 60
   frames while the gauges are shown, and at 0 it is game over */
void player_continue_countdown(const struct player *player, struct coin_slot *slot)
{
	player_play_status_of(player)->value = PLAY_STATUS_CONTINUING;
	if (ram.separate_coin_slots)
	{
		if (slot->own_credits != 0)
		{
			player_play_status_of(player)->value = PLAY_STATUS_OUT;
			player_state_of(player)->value = PLAYER_JOIN_AGAIN;
			return;
		}
	}
	else if (ram.credits != 0)
	{
		player_play_status_of(player)->value = PLAY_STATUS_OUT;
		player_state_of(player)->value = PLAYER_JOIN_AGAIN;
		return;
	}
	if (ram.gauges_shown)
	{
		struct player_counters *countdown_digits = player_countdown_of(player);

		if (++countdown_digits->frames == 60)
		{
			countdown_digits->frames = 0;
			countdown_digits->seconds = bcd_add8(0x99, countdown_digits->seconds);
			if (countdown_digits->seconds == 0x99)
			{
				countdown_digits->seconds = 0;
				countdown_digits->frames = 0;
				player_credit_given_of(player)->value = 0;
				player_play_status_of(player)->value = PLAY_STATUS_OUT;
				player_state_of(player)->value = PLAYER_GAME_OVER;
			}
		}
	}
}

/* A player's game over: 192 frames during which a credit still lets it in, then it is out of the game. */
void player_game_over(const struct player *player, struct coin_slot *slot)
{
	player_play_status_of(player)->value = PLAY_STATUS_OUT;
	slot->credit_given = false;
	player_countdown_of(player)->seconds++;
	if (player_countdown_of(player)->seconds < 0xC0)
	{
		player_out(player, slot);
		return;
	}
	player_countdown_of(player)->seconds = 0;
	player_countdown_of(player)->frames = 0;
	player_state_of(player)->value = PLAYER_OUT;
}

/* Counts the players in players_in_game into player_count, at least 1 */
void count_players_in_game(void)
{
	ram.player_count = 0;
	uint8_t playing_bits = ram.players_playing;
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		if (playing_bits & 1)
			ram.player_count++;
		playing_bits >>= 1;
	}
	if (ram.player_count == 0)
		ram.player_count++;
}

/* Outside the attract, gives the points of each beaten enemy to the player who beat it, through the
   score jobs */
void award_enemy_points(void)
{
	if (ram.in_attract)
		return;
	struct object *object = OBJECT_NUMBER(14);
	for (ram.points_objects_left = 8; ram.points_objects_left != 0; ram.points_objects_left--)
	{
		uint8_t points = object->points;

		if ((points & 0x80) && !(points & 0x40))
		{
			ram.enemy_points = points;
			queue_job(((ram.enemy_points & 0x30) >> 4) + 3, points & 0xF);
			object->points = 0;
		}
		object = AFTER(object, 1);
	}
}
