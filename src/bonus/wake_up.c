/**
 *    Name:        bonus/wake_up.c
 *    Description: bonus 2: wake up (the step after stage 6), yelling to fill a level
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The second bonus's introduction: starts its music. */
void bonus_2_start_music(void)
{
	vector_queue_sound(SONG_BONUS_START);
	ram.bonus_2_state++;
}

/* Bonus 2's introduction: the title and the camera's pan, then the first player in the game is put in
   the middle to show how it goes. */
void bonus_2_intro_set_up(void)
{
	bonus_title(1);
	if (!bonus_pan())
		return;
	bonus_keep_backdrop();
	uint8_t player_number = bonus_first_player_in_game();
	if (player_number & 0x80)
	{
		ram.bonus_2_state++;
		return;
	}
	ram.bonus_2_player_number = player_number;
	ram.bonus_2_player_bits = 0xF;
	struct object *object = OBJECT_NUMBER(0);
	bonus_2_put_player(object);
	object->parameter = 1;
	bonus_2_move_player(168 - OBJECT_NUMBER(0)->x, WORD_VARIABLE(ADDRESS(&object->x)));
	bonus_2_move_player(40, WORD_VARIABLE(ADDRESS(&object->z)));
	object->attributes = OBJECT_PRIORITY_3;
	ram.bonus_2_state++;
}

/* Bonus 2: adds an amount to a field of a player's object and of its two partners. */
void bonus_2_move_player(uint16_t amount, struct word_variable *player)
{
	ram.bonus_2_move_amount = amount;
	player->value += ram.bonus_2_move_amount;
	AFTER(player, 48)->value += ram.bonus_2_move_amount;
	AFTER(player, 1056)->value += ram.bonus_2_move_amount;
}

/* Bonus 2's introduction: the shown player reacts to the first player's presses while the hints blink. */
void bonus_2_intro_try(void)
{
	bonus_blink_hints();
	bonus_title(1);
	ram.bonus_2_player_number = 0;
	uint8_t controls = ELEMENT(ram.player_controls, 2);
	uint8_t bit = 0;
	bonus_2_player(PLAYER_VALUES_NUMBER(0), OBJECT_NUMBER(0), &controls, &bit);
}

/* Bonus 2's contest: puts the four players, shows READY and sets the timer to 10 seconds. */
void bonus_2_set_up(void)
{
	struct object *player_object = OBJECT_NUMBER(0);

	ram.bonus_2_player_bits = ram.players_playing;
	for (ram.bonus_2_player_number = 0; ram.bonus_2_player_number < 4; ram.bonus_2_player_number++)
	{
		bonus_2_put_player(player_object);
		player_object = AFTER(player_object, 2);
	}
	ram.marge_entry_status = 0;
	ram.homer_entry_status = 0;
	ram.bart_entry_status = 0;
	ram.lisa_entry_status = 0;
	uint8_t ignored_last_controls, ignored_bit;
	bonus_2_all_players(&ignored_last_controls, &ignored_bit);
	ram.bonus_2_state = BONUS_2_COUNTDOWN;
	ram.bonus_2_timer = 100;
	bonus_show_ready();
	ram.bonus_seconds = 0x10;
	ram.bonus_draw_x = 224;
	ram.bonus_draw_y = 184;
	bonus_2_draw_sign();
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2: puts a player's portrait, its level meter and the sign beside it (another one for an absent
   player). */
void bonus_2_put_player(struct object *player)
{
	player->flags = OBJECT_SHOWN;
	AFTER(player, 1)->flags = OBJECT_SHOWN;
	AFTER(player, 22)->flags = OBJECT_SHOWN;
	player->kind = ram.bonus_2_player_number + 0xA;
	AFTER(player, 1)->kind = player->kind;
	player->animation = ANIMATION_RESTART | 8;
	AFTER(player, 1)->animation = ANIMATION_RESTART | 17;
	player->x = bonus_2_portrait_x();
	LOW_BYTE(player->y) = 0xC0;
	ram.bonus_2_meter_offset = 0;
	uint16_t placed_x = bonus_2_place_meter(player);
	AFTER(player, 22)->kind = KIND_SCREEN_PIECES;
	AFTER(player, 22)->x = placed_x + bonus_2_side_object_x_offsets[ram.bonus_2_player_number];
	LOW_BYTE(AFTER(player, 22)->y) = 0x90;
	LOW_BYTE(AFTER(player, 22)->z) = 0x30;
	AFTER(player, 22)->animation = ANIMATION_RESTART | 8;
	uint8_t player_bits_before = ram.bonus_2_player_bits;
	ram.bonus_2_player_bits = player_bits_before >> 1;
	if (!(player_bits_before & 1))
		AFTER(player, 22)->animation = ANIMATION_RESTART | 69;
	AFTER(player, 22)->bonus_2.sign_kept_animation = AFTER(player, 22)->animation;
}

/* The second bonus's contest: waits 100 frames with the players reacting, then starts the music and the
   yelling. */
void bonus_2_countdown(void)
{
	uint8_t ignored_last_controls, ignored_bit;

	bonus_2_all_players(&ignored_last_controls, &ignored_bit);
	if (--ram.bonus_2_timer == 0)
	{
		vector_queue_sound(SONG_BONUS_2);
		ram.bonus_2_state = BONUS_2_YELL;
	}
	bonus_2_show_portraits();
}

/* Bonus 2's contest: the players yell to fill their levels while the time runs; when a level is full or
   the time is up, the results' music. */
void bonus_2_yell(void)
{
	bonus_show_go();
	uint8_t ignored_last_controls, ignored_bit;
	if (bonus_2_all_players(&ignored_last_controls, &ignored_bit) || bonus_timer_tick())
	{
		vector_queue_sound(SONG_BONUS_END);
		ram.bonus_2_state = BONUS_2_RESULTS;
		ram.bonus_2_timer = 40;
	}
	else
	{
		ram.bonus_draw_x = 224;
		ram.bonus_draw_y = 184;
		bonus_draw_timer();
	}
	bonus_2_show_portraits();
}

/* Bonus 2's end: shows the results; when they are done, the players take their end pose. */
void bonus_2_results(void)
{
	if (ram.bonus_2_timer != 0)
		ram.bonus_2_timer--;
	uint8_t ignored_last_controls, ignored_bit;
	bonus_2_all_players(&ignored_last_controls, &ignored_bit);
	if (bonus_results())
	{
		ram.bonus_2_state = BONUS_2_END;
		ram.bonus_2_timer = 10;
		OBJECT_NUMBER(0)->parameter = 6;
		OBJECT_NUMBER(2)->parameter = 6;
		OBJECT_NUMBER(4)->parameter = 6;
		OBJECT_NUMBER(6)->parameter = 6;
	}
	bonus_2_show_portraits();
}

/* Bonus 2's last state: after a wait, gives the winner its health and goes on to the step's next part. */
void bonus_2_end(void)
{
	uint8_t step_offset, step_countdown;

	bonus_2_all_players(&step_offset, &step_countdown);
	if (--ram.bonus_2_timer == 0)
	{
		bonus_reward_winners();
		ram.step_phase++;
		ram.step_subphase = step_offset;
		ram.step_countdown = step_countdown;
	}
	bonus_2_show_portraits();
}

/* Bonus 2: shows the players' portraits along the bottom. */
void bonus_2_show_portraits(void)
{
	ram.bonus_draw_x = 120;
	ram.bonus_draw_y = 168;
	ram.portrait_animation = ANIMATION_RESTART | 16;
	bonus_show_player_portraits();
}

/* Bonus 2: runs each player's reactions with its presses, until one has filled its level (true). */
bool bonus_2_all_players(uint8_t *p_last_controls, uint8_t *p_bit)
{
	ram.bonus_2_player_number = 0;
	uint8_t controls = ELEMENT(ram.player_controls, 2);
	uint8_t bit = 1;
	bool level_full = bonus_2_player(PLAYER_VALUES_NUMBER(0), OBJECT_NUMBER(0), &controls, &bit);
	if (!level_full)
	{
		ram.bonus_2_player_number = 1;
		controls = ELEMENT(ram.player_controls, 6);
		bit = 2;
		level_full = bonus_2_player(PLAYER_VALUES_NUMBER(1), OBJECT_NUMBER(2), &controls, &bit);
		if (!level_full)
		{
			ram.bonus_2_player_number = 2;
			controls = ELEMENT(ram.player_controls, 10);
			bit = 4;
			level_full = bonus_2_player(PLAYER_VALUES_NUMBER(2), OBJECT_NUMBER(4), &controls, &bit);
			if (!level_full)
			{
				ram.bonus_2_player_number = 3;
				controls = ELEMENT(ram.player_controls, 14);
				bit = 8;
				level_full = bonus_2_player(PLAYER_VALUES_NUMBER(3), OBJECT_NUMBER(6), &controls, &bit);
			}
		}
	}
	*p_last_controls = controls;
	*p_bit = bit;
	return level_full;
}

/* The second bonus, one player: takes its presses (an absent player presses at random), plays the sign's
   sound on its marked frame and runs its reaction. */
bool bonus_2_player(struct player_values *player_vars, struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	uint8_t bit = *p_bit;
	uint8_t controls = *p_controls;

	ram.bonus_2_meter_offset = 0;
	LOW_BYTE(player->target_dy) = controls;
	ram.bonus_2_player_bit = bit;
	set_bonus_2_player_variables(player_vars);
	if ((uint8_t)AFTER(player, 14)->target_dy != 3)
	{
		player->target_dy &= 0xFF00;
		if ((((player->kind - 0xA) ^ ram.random_number) & 0xF) < 2)
			LOW_BYTE(player->target_dy) = 0x10;
	}
	if (AFTER(player, 22)->animation_flags & ANIMATION_MARK)
	{
		controls = 0x49;
		bit = 0;
		vector_queue_sound(SOUND_BONUS_2_SHAKE);
	}
	bool level_full = false;
	switch (player->bonus_2.reaction & 0x7F)
	{
	case BONUS_2_WAIT_START:
		bonus_2_wait_start(player);
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_LEVEL:
		level_full = bonus_2_level(player, &controls, &bit);
		break;
	case BONUS_2_NOT_FULL:
	case BONUS_2_NOT_FULL_2:
	case BONUS_2_NOT_FULL_3:
	case BONUS_2_NOT_FULL_4:
		bonus_2_not_full();
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_END_POSE:
		level_full = bonus_2_end_pose(player, &controls, &bit);
		break;
	case BONUS_2_FULL:
		bonus_2_full(player);
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_SHAKE:
		level_full = bonus_2_shake(player, &controls, &bit);
		break;
	case BONUS_2_SQUASH:
		level_full = bonus_2_squash(player, &controls, &bit);
		break;
	case BONUS_2_METER_JUMPS:
		level_full = bonus_2_meter_jumps(player, &controls, &bit);
		break;
	case BONUS_2_BOUNCE:
		level_full = bonus_2_bounce(player, &controls, &bit);
		break;
	}
	*p_controls = controls;
	*p_bit = bit;
	return level_full;
}

/* Bonus 2: a player waits for the yelling to start. */
void bonus_2_wait_start(struct object *player)
{
	if (ram.bonus_2_state == BONUS_2_YELL)
		player->bonus_2.reaction = BONUS_2_LEVEL;
}

/* Bonus 2: a player's end pose. */
bool bonus_2_end_pose(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	player->bonus_2.reaction++;
	HIGH_BYTE(player->bonus_2.level) = 0x5C;
	if (AFTER(player, 14)->bonus_2.result_place == 1)
	{
		player->animation = ANIMATION_RESTART | 10;
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation + 2;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a player whose level is full: its meter shows it. */
void bonus_2_full(struct object *player)
{
	if ((uint8_t)(ram.random_number + player->kind) == 0)
		AFTER(player, 1)->animation = ANIMATION_RESTART | 11;
	bonus_2_not_full();
}

/* Bonus 2: a reaction to yelling: the player shakes from side to side. */
bool bonus_2_shake(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
	}
	else
	{
		player->x = bonus_2_portrait_x() + bonus_2_shake_x_offsets[player->bonus_2.reaction_time >> 1];
		player->animation |= ANIMATION_RESTART;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the player squashes and stretches. */
bool bonus_2_squash(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
	}
	else if ((int8_t)(player->bonus_2.level >> 8) > 48)
	{
		player->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		AFTER(player, 1)->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		uint8_t zoom_index = player->bonus_2.reaction_time >> 1;
		player->zoom_y = bonus_2_squash_zooms_y[zoom_index];
		player->zoom_x = bonus_2_squash_zooms_x[zoom_index];
		AFTER(player, 1)->zoom_x = player->zoom_x;
		AFTER(player, 1)->zoom_y = player->zoom_y;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the level meter moves aside. */
bool bonus_2_meter_jumps(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
	}
	else if ((int8_t)(player->bonus_2.level >> 8) > 72)
	{
		uint8_t jump_step = player->bonus_2.reaction_time >> 1;

		ram.bonus_2_meter_offset = bonus_2_level_object_x_moves[jump_step + ram.bonus_2_player_number * 8];
		if (jump_step == 7)
			player->animation = ANIMATION_RESTART | 9;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the player bounces up and down. */
bool bonus_2_bounce(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
	}
	else if ((int8_t)(player->bonus_2.level >> 8) > 24)
	{
		player->y = 192 + (((player->bonus_2.reaction_time & 2) << 2) - 4);
		player->animation |= ANIMATION_RESTART;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a player's level: shows it on the meter; it falls each frame, a press raises it and sometimes
   starts a reaction, and a long silence drops it. True when it is full. */
bool bonus_2_level(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	uint32_t random_rolled_once = 0, random_rolled_twice = 0;
	bool level_full = false;
	uint8_t level_quarter = 0, random_bits = 0, reaction = 0, wake_up_state = 0, controls = 0, bit = 0;

	bonus_2_place_meter(player);
	level_quarter = player->bonus_2.level >> 10;
	AFTER(player, 1)->animation = (level_quarter >> 2) - 111;
	if (level_quarter <= 20)
	{
		wake_up_state = ram.bonus_2_state;
		if (wake_up_state == BONUS_2_INTRO_TRY || wake_up_state == BONUS_2_YELL)
		{
			player->bonus_2.level -= 8;
			if (player->bonus_2.level & 0x8000)
				player->bonus_2.level = 0;
			if (!(player->target_dy & 0x30))
			{
				if (player->bonus_2.quiet_frames == 15)
				{
					player->bonus_2.level -= 176;
					if (player->bonus_2.level & 0x8000)
					{
						player->bonus_2.level = 0;
						player->bonus_2.quiet_frames = 0;
					}
				}
				else
					player->bonus_2.quiet_frames++;
				bonus_2_not_full();
				level_full = false;
				controls = 0;
				bit = player->bonus_2.level;
			}
			else
			{
				player->bonus_2.level += 384;
				level_quarter = player->bonus_2.level;
				player->bonus_2.quiet_frames = 0;
				reaction = player->bonus_2.reaction;
				level_full = reaction < BONUS_2_NOT_FULL_2;
				if ((int8_t)reaction < BONUS_2_NOT_FULL_2)
				{
					level_quarter &= 3;
					if (level_quarter == 0)
					{
						random_bits = ram.random_number;
						random_rolled_once = (random_bits << 1) | level_full;
						level_full = (random_bits & 0x80) != 0;
						random_bits = random_rolled_once;
						random_rolled_twice = (random_bits << 1) | level_full;
						level_full = (random_bits & 0x80) != 0;
						level_quarter = 16;
						player->bonus_2.reaction = (((random_rolled_twice << 1) | level_full) & 3) + 8;
						player->bonus_2.reaction_time = 16;
						player->animation = ANIMATION_RESTART | 8;
						AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation + 1;
						player->y = 192;
					}
				}
				bit = level_quarter;
				bonus_2_not_full();
				level_full = false;
				controls = 0;
			}
		}
		else
		{
			bit = level_quarter;
			bonus_2_not_full();
			level_full = false;
			controls = 0;
		}
	}
	else
	{
		reaction = player->bonus_2.reaction;
		if ((int8_t)reaction < BONUS_2_SHAKE)
		{
			level_quarter = 7;
			player->bonus_2.reaction = BONUS_2_FULL;
		}
		level_full = true;
		controls = ~reaction;
		bit = level_quarter;
	}
	*p_controls = controls;
	*p_bit = bit;
	return level_full;
}

/* Bonus 2: a player's state that only says its level is not full. */
void bonus_2_not_full(void)
{
}

/* Bonus 2: the x of the current player's portrait (the middle while it shows how it goes). */
uint16_t bonus_2_portrait_x(void)
{
	if (ram.bonus_2_state != BONUS_2_INTRO_TRY)
		return bonus_2_player_x[ram.bonus_2_player_number];
	return 168;
}

/* Bonus 2: places a player's level meter beside its portrait. */
uint16_t bonus_2_place_meter(struct object *player)
{
	AFTER(player, 1)->x = player->x + bonus_2_level_object_offsets[player->kind].dx + ram.bonus_2_meter_offset;
	AFTER(player, 1)->y = player->y - 2;
	AFTER(player, 1)->z = player->z + bonus_2_level_object_offsets[player->kind].dz;
	return AFTER(player, 1)->x;
}

/* Does nothing: the sign that would go with bonus 2 (unused_bonus_2_put_sign, right after it) is not
   put. */
void bonus_2_draw_sign(void)
{
}

/* Unused: would put a sign 40 pixels left of the bonus screen's drawing position. */
void unused_bonus_2_put_sign(void)
{
	OBJECT_NUMBER(31)->flags = OBJECT_SHOWN;
	OBJECT_NUMBER(31)->x = ram.bonus_draw_x - 40;
	OBJECT_NUMBER(31)->y = 160;
	OBJECT_NUMBER(31)->z = ram.bonus_draw_y;
	OBJECT_NUMBER(31)->kind = KIND_SCREEN_PIECES;
	OBJECT_NUMBER(31)->animation = ANIMATION_RESTART | 15;
}

/* Unused: a bare return. */
void unused_bonus_rts(void)
{
}

/* Unreached: would take the sign of unused_bonus_2_put_sign off. */
void unreached_bonus_clear_sign(void)
{
	OBJECT_NUMBER(31)->flags = OBJECT_FREE;
}
