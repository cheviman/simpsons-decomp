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
	uint32_t no_player = 0;
	uint8_t player_number = 0;
	struct object *object = NULL;

	bonus_title(1u);
	if (bonus_pan() == 0u)
		return;
	bonus_keep_backdrop();
	bonus_first_player_in_game(&player_number, &no_player);
	if (no_player)
	{
		ram.bonus_2_state++;
		return;
	}
	ram.bonus_2_player_number = player_number;
	ram.bonus_2_player_bits = 0xFu;
	object = OBJECT_NUMBER(0);
	bonus_2_put_player(object);
	object->parameter = 1u;
	bonus_2_move_player(0xA8u - OBJECT_NUMBER(0)->x, WORD_VARIABLE(ADDRESS(&object->x)));
	bonus_2_move_player(0x28u, WORD_VARIABLE(ADDRESS(&object->z)));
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
	uint8_t controls = 0, bit = 0;
	uint32_t level_full = 0;

	bonus_blink_hints();
	bonus_title(1u);
	ram.bonus_2_player_number = 0u;
	controls = ELEMENT(ram.player_controls, 2);
	bit = 0u;
	bonus_2_player(ADDRESS(&ram.player_variables), OBJECT_NUMBER(0), controls, bit, &controls, &bit, &level_full);
}

/* Bonus 2's contest: puts the four players, shows READY and sets the timer to 10 seconds. */
void bonus_2_set_up(void)
{
	uint8_t ignored8 = 0, ignored8_2 = 0;
	uint32_t level_full = 0;
	struct object *player_object = NULL;

	player_object = OBJECT_NUMBER(0);
	ram.bonus_2_player_bits = ram.players_playing;
	for (ram.bonus_2_player_number = 0u; ram.bonus_2_player_number < 4u; ram.bonus_2_player_number++)
	{
		bonus_2_put_player(player_object);
		player_object = AFTER(player_object, 2);
	}
	ram.marge_entry_status = 0u;
	ram.homer_entry_status = 0u;
	ram.bart_entry_status = 0u;
	ram.lisa_entry_status = 0u;
	bonus_2_all_players(&ignored8, &ignored8_2, &level_full);
	ram.bonus_2_state = BONUS_2_COUNTDOWN;
	ram.bonus_2_timer = 0x64u;
	bonus_show_ready();
	ram.bonus_seconds = 0x10u;
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8;
	bonus_2_draw_sign();
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2: puts a player's portrait, its level meter and the sign beside it (another one for an absent
   player). */
void bonus_2_put_player(struct object *player)
{
	uint16_t placed_x = 0;
	uint8_t player_bits_before = 0;

	player->flags = OBJECT_SHOWN;
	AFTER(player, 1)->flags = OBJECT_SHOWN;
	AFTER(player, 22)->flags = OBJECT_SHOWN;
	player->kind = ram.bonus_2_player_number + 0xAu;
	AFTER(player, 1)->kind = player->kind;
	player->animation = ANIMATION_RESTART | 8u;
	AFTER(player, 1)->animation = ANIMATION_RESTART | 0x11u;
	player->x = bonus_2_portrait_x();
	player->y = (player->y & 0xFF00u) | 0xC0u;
	ram.bonus_2_meter_offset = 0;
	placed_x = bonus_2_place_meter(player);
	AFTER(player, 22)->kind = KIND_SCREEN_PIECES;
	AFTER(player, 22)->x = placed_x + bonus_2_side_object_x_offsets[ram.bonus_2_player_number];
	AFTER(player, 22)->y = (AFTER(player, 22)->y & 0xFF00u) | 0x90u;
	AFTER(player, 22)->z = (AFTER(player, 22)->z & 0xFF00u) | 0x30u;
	AFTER(player, 22)->animation = ANIMATION_RESTART | 8u;
	player_bits_before = ram.bonus_2_player_bits;
	ram.bonus_2_player_bits = player_bits_before >> 1;
	if ((player_bits_before & 1u) == 0u)
		AFTER(player, 22)->animation = ANIMATION_RESTART | 0x45u;
	AFTER(player, 22)->bonus_2.sign_kept_animation = AFTER(player, 22)->animation;
}

/* The second bonus's contest: waits 100 frames with the players reacting, then starts the music and the
   yelling. */
void bonus_2_countdown(void)
{
	uint32_t level_full = 0;
	uint8_t ignored8 = 0, ignored8_2 = 0;

	bonus_2_all_players(&ignored8, &ignored8_2, &level_full);
	if (--ram.bonus_2_timer != 0u)
	{
		bonus_2_show_portraits();
		return;
	}
	vector_queue_sound(SONG_BONUS_2);
	ram.bonus_2_state = BONUS_2_YELL;
	bonus_2_show_portraits();
}

/* Bonus 2's contest: the players yell to fill their levels while the time runs; when a level is full or
   the time is up, the results' music. */
void bonus_2_yell(void)
{
	uint8_t ignored8 = 0, ignored8_2 = 0;
	uint32_t contest_over = 0;

	bonus_show_go();
	bonus_2_all_players(&ignored8, &ignored8_2, &contest_over);
	if (contest_over)
	{
		vector_queue_sound(SONG_BONUS_END);
		ram.bonus_2_state = BONUS_2_RESULTS;
		ram.bonus_2_timer = 0x28u;
		bonus_2_show_portraits();
		return;
	}
	if (bonus_timer_tick())
	{
		vector_queue_sound(SONG_BONUS_END);
		ram.bonus_2_state = BONUS_2_RESULTS;
		ram.bonus_2_timer = 0x28u;
		bonus_2_show_portraits();
		return;
	}
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8;
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2's end: shows the results; when they are done, the players take their end pose. */
void bonus_2_results(void)
{
	uint8_t ignored8 = 0, ignored8_2 = 0;
	uint32_t results_done = 0;

	if (ram.bonus_2_timer != 0u)
		ram.bonus_2_timer--;
	bonus_2_all_players(&ignored8, &ignored8_2, &results_done);
	if (bonus_results())
	{
		ram.bonus_2_state = BONUS_2_END;
		ram.bonus_2_timer = 0xAu;
		OBJECT_NUMBER(0)->parameter = 6u;
		OBJECT_NUMBER(2)->parameter = 6u;
		OBJECT_NUMBER(4)->parameter = 6u;
		OBJECT_NUMBER(6)->parameter = 6u;
	}
	bonus_2_show_portraits();
}

/* Bonus 2's last state: after a wait, gives the winner its health and goes on to the step's next part. */
void bonus_2_end(void)
{
	uint32_t level_full = 0;
	uint8_t step_offset = 0, step_countdown = 0;

	bonus_2_all_players(&step_offset, &step_countdown, &level_full);
	if (--ram.bonus_2_timer != 0u)
	{
		bonus_2_show_portraits();
		return;
	}
	bonus_reward_winners();
	ram.step_phase++;
	ram.step_subphase = step_offset;
	ram.step_countdown = step_countdown;
	bonus_2_show_portraits();
}

/* Bonus 2: shows the players' portraits along the bottom. */
void bonus_2_show_portraits(void)
{
	ram.bonus_draw_x = 0x78u;
	ram.bonus_draw_y = 0xA8;
	ram.portrait_animation = 0x90u;
	bonus_show_player_portraits();
}

/* Bonus 2: runs each player's reactions with its presses (carry: one has filled its level). */
void bonus_2_all_players(uint8_t *p_last_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint8_t controls = 0, bit = 0;
	uint32_t level_full = *p_level_full;

	ram.bonus_2_player_number = 0u;
	controls = ELEMENT(ram.player_controls, 2);
	bit = 1u;
	bonus_2_player(ADDRESS(&ram.player_variables), OBJECT_NUMBER(0), controls, bit, &controls, &bit, &level_full);
	if (level_full == 0u)
	{
		ram.bonus_2_player_number = 1u;
		controls = ELEMENT(ram.player_controls, 6);
		bit = 2u;
		bonus_2_player(ADDRESS(&ram.homer_lives), OBJECT_NUMBER(2), controls, bit, &controls, &bit, &level_full);
		if (level_full == 0u)
		{
			ram.bonus_2_player_number = 2u;
			controls = ELEMENT(ram.player_controls, 10);
			bit = 4u;
			bonus_2_player(ADDRESS(&ram.bart_lives), OBJECT_NUMBER(4), controls, bit, &controls, &bit, &level_full);
			if (level_full == 0u)
			{
				ram.bonus_2_player_number = 3u;
				controls = ELEMENT(ram.player_controls, 14);
				bit = 8u;
				bonus_2_player(ADDRESS(&ram.lisa_lives), OBJECT_NUMBER(6), controls, bit, &controls, &bit, &level_full);
			}
		}
	}
	*p_last_controls = controls;
	*p_bit = bit;
	*p_level_full = level_full;
}

/* The second bonus, one player: takes its presses (an absent player presses at random), plays the sign's
   sound on its marked frame and runs its reaction. */
void bonus_2_player(uint16_t player_vars, struct object *player, uint8_t controls, uint8_t bit, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;

	ram.bonus_2_meter_offset = 0;
	player->target_dy = (player->target_dy & 0xFF00u) | controls;
	ram.bonus_2_player_bit = bit;
	ram.bonus_2_player_variables = player_vars;
	if ((uint8_t)AFTER(player, 14)->target_dy != 3u)
	{
		player->target_dy &= 0xFF00u;
		if ((((player->kind - 0xAu) ^ ram.random_number) & 0xFu) < 2)
			player->target_dy = (player->target_dy & 0xFF00u) | 0x10u;
	}
	if ((AFTER(player, 22)->animation_flags & ANIMATION_MARK) != 0u)
	{
		controls = 0x49u;
		bit = 0u;
		vector_queue_sound(SOUND_BONUS_2_SHAKE);
	}
	switch (player->bonus_2.reaction & 0x7Fu)
	{
	case BONUS_2_WAIT_START:
		bonus_2_wait_start(player, &controls, &level_full);
		break;
	case BONUS_2_LEVEL:
		bonus_2_level(player, &controls, &bit, &level_full);
		break;
	case BONUS_2_NOT_FULL:
	case BONUS_2_NOT_FULL_2:
	case BONUS_2_NOT_FULL_3:
	case BONUS_2_NOT_FULL_4:
		bonus_2_not_full(&controls, &level_full);
		break;
	case BONUS_2_END_POSE:
		bonus_2_end_pose(player, &controls, &bit, &level_full);
		break;
	case BONUS_2_FULL:
		bonus_2_full(player, &controls, &level_full);
		break;
	case BONUS_2_SHAKE:
		bonus_2_shake(player, &controls, &bit, &level_full);
		break;
	case BONUS_2_SQUASH:
		bonus_2_squash(player, &controls, &bit, &level_full);
		break;
	case BONUS_2_METER_JUMPS:
		bonus_2_meter_jumps(player, &controls, &bit, &level_full);
		break;
	case BONUS_2_BOUNCE:
		bonus_2_bounce(player, &controls, &bit, &level_full);
		break;
	}
	*p_controls = controls;
	*p_bit = bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player waits for the yelling to start. */
void bonus_2_wait_start(struct object *player, uint8_t *p_controls, uint32_t *p_level_full)
{
	if (ram.bonus_2_state == BONUS_2_YELL)
		player->bonus_2.reaction = BONUS_2_LEVEL;
	*p_controls = 0u;
	*p_level_full = 0u;
}

/* Bonus 2: a player's end pose. */
void bonus_2_end_pose(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0;

	player->bonus_2.reaction++;
	player->bonus_2.level = (player->bonus_2.level & 0xFFu) | 0x5C00u;
	if (AFTER(player, 14)->bonus_2.result_place != 1u)
		bonus_2_level(player, p_controls, p_bit, &level_full);
	else
	{
		player->animation = ANIMATION_RESTART | 0xAu;
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation + 2u;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	*p_level_full = level_full;
}

/* Bonus 2: a player whose level is full: its meter shows it. */
void bonus_2_full(struct object *player, uint8_t *p_controls, uint32_t *p_level_full)
{
	uint8_t controls = 0;
	uint32_t level_full = 0;

	if ((uint8_t)(ram.random_number + player->kind) != 0u)
		bonus_2_not_full(&controls, &level_full);
	else
	{
		AFTER(player, 1)->animation = ANIMATION_RESTART | 0xBu;
		bonus_2_not_full(&controls, &level_full);
	}
	*p_controls = controls;
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player shakes from side to side. */
void bonus_2_shake(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0;

	if (--player->bonus_2.reaction_time == 0u)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	else
	{
		player->x = bonus_2_portrait_x() + bonus_2_shake_x_offsets[player->bonus_2.reaction_time >> 1];
		player->animation |= ANIMATION_RESTART;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player squashes and stretches. */
void bonus_2_squash(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0;
	uint8_t zoom_index = 0;

	if (--player->bonus_2.reaction_time == 0u)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	else if ((int8_t)(player->bonus_2.level >> 8) <= 0x30)
		bonus_2_level(player, p_controls, p_bit, &level_full);
	else
	{
		player->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		AFTER(player, 1)->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		zoom_index = player->bonus_2.reaction_time >> 1;
		player->zoom_y = bonus_2_squash_zooms_y[zoom_index];
		player->zoom_x = bonus_2_squash_zooms_x[zoom_index];
		AFTER(player, 1)->zoom_x = player->zoom_x;
		AFTER(player, 1)->zoom_y = player->zoom_y;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the level meter moves aside. */
void bonus_2_meter_jumps(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0;
	uint8_t jump_step = 0;

	if (--player->bonus_2.reaction_time == 0u)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	else if ((int8_t)(player->bonus_2.level >> 8) <= 0x48)
		bonus_2_level(player, p_controls, p_bit, &level_full);
	else
	{
		jump_step = player->bonus_2.reaction_time >> 1;
		ram.bonus_2_meter_offset = bonus_2_level_object_x_moves[jump_step + ram.bonus_2_player_number * 8];
		if (jump_step != 7u)
			bonus_2_level(player, p_controls, p_bit, &level_full);
		else
		{
			player->animation = ANIMATION_RESTART | 9u;
			bonus_2_level(player, p_controls, p_bit, &level_full);
		}
	}
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player bounces up and down. */
void bonus_2_bounce(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0;

	if (--player->bonus_2.reaction_time == 0u)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	else if ((int8_t)(player->bonus_2.level >> 8) <= 0x18)
		bonus_2_level(player, p_controls, p_bit, &level_full);
	else
	{
		player->y = 0xC0u + (int8_t)(((player->bonus_2.reaction_time & 2u) << 2) - 4u);
		player->animation |= ANIMATION_RESTART;
		bonus_2_level(player, p_controls, p_bit, &level_full);
	}
	*p_level_full = level_full;
}

/* Bonus 2: a player's level: shows it on the meter; it falls each frame, a press raises it and sometimes
   starts a reaction, and a long silence drops it; carry when full. */
void bonus_2_level(struct object *player, uint8_t *p_controls, uint8_t *p_bit, uint32_t *p_level_full)
{
	uint32_t level_full = 0, random_rolled_once = 0, random_rolled_twice = 0;
	uint8_t level_quarter = 0, random_bits = 0, reaction = 0, wake_up_state = 0, controls = 0, bit = 0;

	bonus_2_place_meter(player);
	level_quarter = player->bonus_2.level >> 10;
	AFTER(player, 1)->animation = (level_quarter >> 2) - 0x6Fu;
	if (level_quarter <= 0x14u)
	{
		wake_up_state = ram.bonus_2_state;
		if (wake_up_state == BONUS_2_INTRO_TRY || wake_up_state == BONUS_2_YELL)
		{
			player->bonus_2.level -= 8u;
			if ((player->bonus_2.level & 0x8000u) != 0u)
				player->bonus_2.level = 0u;
			if ((player->target_dy & 0x30u) == 0u)
			{
				if (player->bonus_2.quiet_frames == 0xFu)
				{
					player->bonus_2.level -= 0xB0u;
					if ((player->bonus_2.level & 0x8000u) != 0u)
					{
						player->bonus_2.level = 0u;
						player->bonus_2.quiet_frames = 0u;
					}
					bonus_2_not_full(&controls, &level_full);
					bit = player->bonus_2.level;
				}
				else
				{
					player->bonus_2.quiet_frames++;
					bonus_2_not_full(&controls, &level_full);
					bit = player->bonus_2.level;
				}
			}
			else
			{
				player->bonus_2.level += 0x180u;
				level_quarter = player->bonus_2.level;
				player->bonus_2.quiet_frames = 0u;
				reaction = player->bonus_2.reaction;
				level_full = reaction < BONUS_2_NOT_FULL_2;
				if ((int8_t)reaction < BONUS_2_NOT_FULL_2)
				{
					level_quarter &= 3u;
					if (level_quarter == 0u)
					{
						random_bits = ram.random_number;
						random_rolled_once = (random_bits << 1) | level_full;
						level_full = random_bits >> 7;
						random_bits = random_rolled_once;
						random_rolled_twice = (random_bits << 1) | level_full;
						level_full = random_bits >> 7;
						level_quarter = 0x10u;
						player->bonus_2.reaction = (((random_rolled_twice << 1) | level_full) & 3u) + 8u;
						player->bonus_2.reaction_time = 0x10u;
						player->animation = ANIMATION_RESTART | 8u;
						AFTER(player, 22)->animation = AFTER(player, 22)->bonus_2.sign_kept_animation + 1u;
						player->y = 0xC0;
					}
				}
				bit = level_quarter;
				bonus_2_not_full(&controls, &level_full);
			}
		}
		else
		{
			bit = level_quarter;
			bonus_2_not_full(&controls, &level_full);
		}
	}
	else
	{
		reaction = player->bonus_2.reaction;
		if ((int8_t)reaction < BONUS_2_SHAKE)
		{
			level_quarter = 7u;
			player->bonus_2.reaction = BONUS_2_FULL;
		}
		level_full = 1u;
		controls = ~reaction;
		bit = level_quarter;
	}
	*p_controls = controls;
	*p_bit = bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player's state that only says its level is not full. */
void bonus_2_not_full(uint8_t *p_controls, uint32_t *p_level_full)
{
	*p_controls = 0u;
	*p_level_full = 0u;
}

/* Bonus 2: the x of the current player's portrait (the middle while it shows how it goes). */
uint16_t bonus_2_portrait_x(void)
{
	if (ram.bonus_2_state != BONUS_2_INTRO_TRY)
		return bonus_2_player_x[ram.bonus_2_player_number];
	return 0xA8u;
}

/* Bonus 2: places a player's level meter beside its portrait. */
uint16_t bonus_2_place_meter(struct object *player)
{
	AFTER(player, 1)->x = player->x + bonus_2_level_object_offsets[player->kind].dx + ram.bonus_2_meter_offset;
	AFTER(player, 1)->y = player->y - 2u;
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
	OBJECT_NUMBER(31)->x = ram.bonus_draw_x - 0x28u;
	OBJECT_NUMBER(31)->y = 0xA0;
	OBJECT_NUMBER(31)->z = ram.bonus_draw_y;
	OBJECT_NUMBER(31)->kind = KIND_SCREEN_PIECES;
	OBJECT_NUMBER(31)->animation = ANIMATION_RESTART | 0xFu;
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
