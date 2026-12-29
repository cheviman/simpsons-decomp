/**
 *    Name:        bonus/wake_up.c
 *    Description: bonus 2: wake up (the step after stage 6), yelling to fill a level
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Bonus 2's introduction: starts its music (sound 8700). */
void bonus_2_start_music(void)
{
	uint16_t command = 0;
	uint8_t state_number = 0;

	command = 0x8700u;
	vector_queue_sound(command);
	state_number = io_read8(bonus_2_state);
	io_write8(bonus_2_state, state_number + 1u);
}

/* Bonus 2's introduction: the title and the camera's pan, then the first player in the game is put in
   the middle to show how it goes. */
void bonus_2_intro_set_up(void)
{
	uint32_t no_player = 0, pan_done = 0;
	uint8_t player_number = 0;
	uint16_t amount = 0, bonus_number = 0, field_offset = 0, first_player = 0;
	struct object *object = NULL;
	uint8_t walk_distance_high = 0, walk_distance_low = 0;
	uint8_t state_number = 0;
	uint16_t first_player_x = 0;

	bonus_number = 0x100u;
	bonus_title(bonus_number);
	pan_done = bonus_pan();
	if (pan_done == 0u)
		return;
	bonus_keep_backdrop();
	bonus_first_player_in_game(&first_player, &no_player);
	player_number = (uint8_t)(first_player >> 8);
	if (no_player)
	{
		state_number = io_read8(bonus_2_state);
		io_write8(bonus_2_state, state_number + 1u);
		return;
	}
	ram.bonus_2_player_number = player_number;
	ram.bonus_2_player_bits = 0xFu;
	object = OBJECT_NUMBER(0);
	bonus_2_put_player(object);
	object->parameter = 1u;
	first_player_x = 0xA8u - OBJECT_NUMBER(0)->x;
	walk_distance_high = first_player_x >> 8;
	walk_distance_low = first_player_x;
	amount = ((uint32_t)walk_distance_high << 8) | walk_distance_low;
	field_offset = 0xCu;
	bonus_2_move_player(amount, ADDRESS(object), field_offset);
	amount = 0x28u;
	field_offset = 0x16u;
	bonus_2_move_player(amount, ADDRESS(object), field_offset);
	object->attributes = 0x30u;
	state_number = io_read8(bonus_2_state);
	io_write8(bonus_2_state, state_number + 1u);
}

/* Bonus 2: adds an amount to a field of a player's object and of its two partners. */
void bonus_2_move_player(uint16_t amount, uint16_t player, uint16_t field_offset)
{
	uint16_t meter_coordinate = 0, sign_coordinate = 0;

	ram.bonus_2_move_amount = amount;
	player += field_offset;
	mem_write16(player, mem_read16(player) + ram.bonus_2_move_amount);
	meter_coordinate = mem_read16(player + 0x60u);
	mem_write16(player + 0x60u, meter_coordinate + ram.bonus_2_move_amount);
	sign_coordinate = mem_read16(player + 0x840u);
	mem_write16(player + 0x840u, sign_coordinate + ram.bonus_2_move_amount);
}

/* Bonus 2's introduction: the shown player reacts to the first player's presses while the hints blink. */
void bonus_2_intro_try(void)
{
	uint32_t level_full = 0;
	uint16_t bonus_number = 0, controls_and_bit = 0, player_vars = 0;
	struct object *player = NULL;

	bonus_blink_hints();
	bonus_number = 0x100u;
	bonus_title(bonus_number);
	ram.bonus_2_player_number = 0u;
	player = OBJECT_NUMBER(0);
	player_vars = ADDRESS(&ram.player_variables);
	controls_and_bit = (uint32_t)ELEMENT(ram.player_controls, 2) << 8;
	bonus_2_player(player_vars, player, &controls_and_bit, &level_full);
}

/* Bonus 2's contest: puts the four players, shows READY and sets the timer to 10 seconds. */
void bonus_2_set_up(void)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0;
	struct object *player_object = NULL;

	player_object = OBJECT_NUMBER(0);
	ram.bonus_2_player_number = 0u;
	ram.bonus_2_player_bits = ram.players_playing;
	do
	{
		bonus_2_put_player(player_object);
		player_object = AFTER(player_object, 2);
		ram.bonus_2_player_number++;
	} while (ram.bonus_2_player_number != 4u);
	ram.marge_entry_status = 0u;
	ram.homer_entry_status = 0u;
	ram.bart_entry_status = 0u;
	ram.lisa_entry_status = 0u;
	bonus_2_all_players(&ignored16, &carry);
	io_write16(bonus_2_state, 0x464u);
	bonus_show_ready();
	ram.bonus_seconds = 0x10u;
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8u;
	bonus_2_draw_sign();
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2: puts a player's portrait, its level meter and the sign beside it (another one for an absent
   player). */
void bonus_2_put_player(struct object *player)
{
	uint8_t kind = 0, sign_animation = 0;
	uint16_t placed_x = 0;
	uint8_t player_bits_before = 0;

	player->flags = 0x80u;
	AFTER(player, 1)->flags = 0x80u;
	AFTER(player, 22)->flags = 0x80u;
	kind = ram.bonus_2_player_number + 0xAu;
	player->kind = kind;
	AFTER(player, 1)->kind = kind;
	player->animation = 0x88u;
	AFTER(player, 1)->animation = 0x91u;
	placed_x = bonus_2_portrait_x();
	player->x = placed_x;
	player->y = (player->y & 0xFF00u) | 0xC0u;
	ram.bonus_2_meter_offset = 0;
	placed_x = bonus_2_place_meter(player);
	AFTER(player, 22)->kind = 0xEu;
	AFTER(player, 22)->x = placed_x + bonus_2_side_object_x_offsets[(int8_t)ram.bonus_2_player_number];
	AFTER(player, 22)->y = (AFTER(player, 22)->y & 0xFF00u) | 0x90u;
	AFTER(player, 22)->z = (AFTER(player, 22)->z & 0xFF00u) | 0x30u;
	sign_animation = 0x88u;
	player_bits_before = ram.bonus_2_player_bits;
	ram.bonus_2_player_bits = player_bits_before >> 1;
	if ((player_bits_before & 1u) == 0u)
		sign_animation = 0xC5u;
	AFTER(player, 22)->animation = sign_animation;
	AFTER(player, 22)->bonus_2.sign_kept_animation = sign_animation;
}

/* Bonus 2's contest: waits 100 frames with the players reacting, then starts the music (8A00) and the
   yelling. */
void bonus_2_countdown(void)
{
	uint32_t carry = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t bonus_2_frames_left = 0;

	bonus_2_all_players(&ignored16, &carry);
	bonus_2_frames_left = io_read8(bonus_2_timer);
	io_write8(bonus_2_timer, bonus_2_frames_left - 1u);
	if (bonus_2_frames_left != 1u)
	{
		bonus_2_show_portraits();
		return;
	}
	command = 0x8A00u;
	vector_queue_sound(command);
	io_write8(bonus_2_state, 5u);
	bonus_2_show_portraits();
}

/* Bonus 2's contest: the players yell to fill their levels while the time runs; when a level is full or
   the time is up, the results' music. */
void bonus_2_yell(void)
{
	uint32_t contest_over = 0;
	uint16_t command = 0, ignored16 = 0;

	bonus_show_go();
	bonus_2_all_players(&ignored16, &contest_over);
	if (contest_over)
	{
		command = 0x8800u;
		vector_queue_sound(command);
		io_write16(bonus_2_state, 0x628u);
		bonus_2_show_portraits();
		return;
	}
	contest_over = bonus_timer_tick();
	if (contest_over)
	{
		command = 0x8800u;
		vector_queue_sound(command);
		io_write16(bonus_2_state, 0x628u);
		bonus_2_show_portraits();
		return;
	}
	ram.bonus_draw_x = 0xE0u;
	ram.bonus_draw_y = 0xB8u;
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2's end: shows the results; when they are done, the players take their end pose. */
void bonus_2_results(void)
{
	uint32_t results_done = 0;
	uint16_t ignored16 = 0;
	uint8_t bonus_2_frames_left = 0, frames_before = 0, tested_frames = 0;

	bonus_2_frames_left = io_read8(bonus_2_timer);
	if (bonus_2_frames_left != 0u)
	{
		frames_before = io_read8(bonus_2_timer);
		io_write8(bonus_2_timer, frames_before - 1u);
	}
	bonus_2_all_players(&ignored16, &results_done);
	results_done = bonus_results();
	if (results_done)
	{
		tested_frames = io_read8(bonus_2_timer);
		io_write16(bonus_2_state, 0x70Au);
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
	uint32_t carry = 0;
	uint16_t step_offset_and_b = 0;
	uint8_t bonus_2_frames_left = 0;

	bonus_2_all_players(&step_offset_and_b, &carry);
	bonus_2_frames_left = io_read8(bonus_2_timer);
	io_write8(bonus_2_timer, bonus_2_frames_left - 1u);
	if (bonus_2_frames_left != 1u)
	{
		bonus_2_show_portraits();
		return;
	}
	step_offset_and_b = bonus_reward_winners(step_offset_and_b);
	ram.step_phase++;
	ram.step_subphase = (uint8_t)(step_offset_and_b >> 8u);
	ram.step_countdown = (uint8_t)step_offset_and_b;
	bonus_2_show_portraits();
}

/* Bonus 2: shows the players' portraits along the bottom. */
void bonus_2_show_portraits(void)
{
	ram.bonus_draw_x = 0x78u;
	ram.bonus_draw_y = 0xA8u;
	ram.portrait_animation = 0x90u;
	bonus_show_player_portraits();
}

/* Bonus 2: runs each player's reactions with its presses (carry: one has filled its level). */
void bonus_2_all_players(uint16_t *p_last_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint8_t a = 0, b = 0;
	uint16_t controls_and_bit = 0, last_controls_and_bit = 0, player_vars = 0;
	struct object *player = NULL;

	ram.bonus_2_player_number = 0u;
	player = OBJECT_NUMBER(0);
	player_vars = ADDRESS(&ram.player_variables);
	controls_and_bit = ((uint32_t)ELEMENT(ram.player_controls, 2) << 8) | 1u;
	bonus_2_player(player_vars, player, &controls_and_bit, &level_full);
	a = (uint8_t)(controls_and_bit >> 8);
	b = (uint8_t)controls_and_bit;
	if (level_full == 0u)
	{
		ram.bonus_2_player_number = 1u;
		player = OBJECT_NUMBER(2);
		player_vars = ADDRESS(&ram.homer_lives);
		controls_and_bit = ((uint32_t)ELEMENT(ram.player_controls, 6) << 8) | 2u;
		bonus_2_player(player_vars, player, &controls_and_bit, &level_full);
		a = (uint8_t)(controls_and_bit >> 8);
		b = (uint8_t)controls_and_bit;
		if (level_full == 0u)
		{
			ram.bonus_2_player_number = 2u;
			player = OBJECT_NUMBER(4);
			player_vars = ADDRESS(&ram.bart_lives);
			controls_and_bit = ((uint32_t)ELEMENT(ram.player_controls, 10) << 8) | 4u;
			bonus_2_player(player_vars, player, &controls_and_bit, &level_full);
			a = (uint8_t)(controls_and_bit >> 8);
			b = (uint8_t)controls_and_bit;
			if (level_full == 0u)
			{
				ram.bonus_2_player_number = 3u;
				player = OBJECT_NUMBER(6);
				player_vars = ADDRESS(&ram.lisa_lives);
				controls_and_bit = ((uint32_t)ELEMENT(ram.player_controls, 14) << 8) | 8u;
				bonus_2_player(player_vars, player, &controls_and_bit, &level_full);
				a = (uint8_t)(controls_and_bit >> 8);
				b = (uint8_t)controls_and_bit;
			}
		}
	}
	last_controls_and_bit = ((uint32_t)a << 8) | b;
	*p_last_controls_and_bit = last_controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: one player: takes its presses (an absent player presses at random), plays the sign's sound on
   its marked frame and runs the player's state (field 30). */
void bonus_2_player(uint16_t player_vars, struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint16_t controls_and_bit = (uint16_t)*p_controls_and_bit;
	uint32_t level_full = *p_level_full;
	uint8_t box_look = 0, kind = 0, animation_flags = 0, reaction = 0;

	ram.bonus_2_meter_offset = 0;
	player->target_dy = (player->target_dy & 0xFF00u) | (controls_and_bit >> 8 & 0xFFu);
	ram.bonus_2_player_bit = (uint8_t)controls_and_bit;
	ram.bonus_2_player_variables = player_vars;
	box_look = (uint8_t)AFTER(player, 14)->target_dy;
	if (box_look != 3u)
	{
		player->target_dy &= 0xFF00u;
		kind = player->kind;
		if ((int8_t)(((kind - 0xAu) ^ ram.random_number) & 0xFu) < 2)
			player->target_dy = (player->target_dy & 0xFF00u) | 0x10u;
	}
	animation_flags = AFTER(player, 22)->animation_flags;
	if ((animation_flags & 2u) != 0u)
	{
		controls_and_bit = 0x4900u;
		vector_queue_sound(controls_and_bit);
	}
	reaction = player->bonus_2.reaction;
	switch ((int8_t)(uint8_t)((uint32_t)reaction << 1))
	{
	case 0:
		bonus_2_wait_start(player, &controls_and_bit, &level_full);
		break;
	case 2:
		bonus_2_level(player, &controls_and_bit, &level_full);
		break;
	case 4:
	case 6:
	case 8:
	case 10:
		bonus_2_not_full(&controls_and_bit, &level_full);
		break;
	case 12:
		bonus_2_end_pose(player, &controls_and_bit, &level_full);
		break;
	case 14:
		bonus_2_full(player, &controls_and_bit, &level_full);
		break;
	case 16:
		bonus_2_shake(player, &controls_and_bit, &level_full);
		break;
	case 18:
		bonus_2_squash(player, &controls_and_bit, &level_full);
		break;
	case 20:
		bonus_2_meter_jumps(player, &controls_and_bit, &level_full);
		break;
	case 22:
		bonus_2_bounce(player, &controls_and_bit, &level_full);
		break;
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player waits for the yelling to start. */
void bonus_2_wait_start(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0;
	uint8_t bonus_state = 0;

	bonus_state = io_read8(bonus_2_state);
	if (bonus_state == 5u)
		player->bonus_2.reaction = 1u;
	level_full = 0u;
	controls_and_bit = 0u;
	*p_controls_and_bit = (*p_controls_and_bit & 0xFFu) | controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player's end pose. */
void bonus_2_end_pose(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0;
	uint8_t reaction = 0, box_place = 0, sign_animation = 0;

	reaction = player->bonus_2.reaction;
	player->bonus_2.reaction = reaction + 1u;
	player->bonus_2.level = (player->bonus_2.level & 0xFFu) | 0x5C00u;
	box_place = AFTER(player, 14)->bonus_2.result_place;
	if (box_place != 1u)
		bonus_2_level(player, &controls_and_bit, &level_full);
	else
	{
		player->animation = 0x8Au;
		sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		AFTER(player, 22)->animation = sign_animation + 2u;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player whose level is full: its meter shows it. */
void bonus_2_full(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0;
	uint8_t kind = 0;

	kind = player->kind;
	if ((uint8_t)(ram.random_number + kind) != 0u)
		bonus_2_not_full(&controls_and_bit, &level_full);
	else
	{
		AFTER(player, 1)->animation = 0x8Bu;
		bonus_2_not_full(&controls_and_bit, &level_full);
	}
	*p_controls_and_bit = (*p_controls_and_bit & 0xFFu) | controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player shakes from side to side. */
void bonus_2_shake(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0, portrait_x = 0;
	uint8_t reaction_time = 0, sign_animation = 0, reaction_time_2 = 0, animation = 0;

	reaction_time = player->bonus_2.reaction_time;
	player->bonus_2.reaction_time = reaction_time - 1u;
	if (reaction_time == 1u)
	{
		player->bonus_2.reaction = 1u;
		portrait_x = bonus_2_portrait_x();
		player->x = portrait_x;
		sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		AFTER(player, 22)->animation = sign_animation;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	else
	{
		portrait_x = bonus_2_portrait_x();
		reaction_time_2 = player->bonus_2.reaction_time;
		player->x = portrait_x + bonus_2_shake_x_offsets[reaction_time_2 >> 1];
		animation = player->animation;
		player->animation = animation | 0x80u;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player squashes and stretches. */
void bonus_2_squash(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint8_t zoom_index = 0, zoom_x_value = 0, zoom_y_value = 0;
	uint16_t controls_and_bit = 0, portrait_x = 0;
	uint8_t reaction_time = 0, sign_animation = 0, current_level = 0, reaction_time_2 = 0;
	uint32_t zoom_x_halfword = 0, zoom_x_halfword_2 = 0;

	reaction_time = player->bonus_2.reaction_time;
	player->bonus_2.reaction_time = reaction_time - 1u;
	if (reaction_time == 1u)
	{
		player->bonus_2.reaction = 1u;
		portrait_x = bonus_2_portrait_x();
		player->x = portrait_x;
		sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		AFTER(player, 22)->animation = sign_animation;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	else
	{
		current_level = (uint8_t)(player->bonus_2.level >> 8u);
		if ((int8_t)current_level <= 0x30)
			bonus_2_level(player, &controls_and_bit, &level_full);
		else
		{
			player->flags = 0x90u;
			AFTER(player, 1)->flags = 0x90u;
			reaction_time_2 = player->bonus_2.reaction_time;
			zoom_index = reaction_time_2 >> 1;
			zoom_y_value = bonus_2_squash_zooms_y[zoom_index];
			zoom_x_value = bonus_2_squash_zooms_x[zoom_index];
			zoom_x_halfword = ((uint32_t)zoom_x_value << 8) | zoom_y_value;
			player->zoom_x = (uint8_t)(zoom_x_halfword >> 8u);
			player->zoom_y = (uint8_t)zoom_x_halfword;
			zoom_x_halfword_2 = ((uint32_t)zoom_x_value << 8) | zoom_y_value;
			AFTER(player, 1)->zoom_x = (uint8_t)(zoom_x_halfword_2 >> 8u);
			AFTER(player, 1)->zoom_y = (uint8_t)zoom_x_halfword_2;
			bonus_2_level(player, &controls_and_bit, &level_full);
		}
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the level meter moves aside. */
void bonus_2_meter_jumps(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint8_t jump_step = 0;
	uint16_t controls_and_bit = 0, portrait_x = 0;
	uint8_t reaction_time = 0, sign_animation = 0, current_level = 0, reaction_time_2 = 0;

	reaction_time = player->bonus_2.reaction_time;
	player->bonus_2.reaction_time = reaction_time - 1u;
	if (reaction_time == 1u)
	{
		player->bonus_2.reaction = 1u;
		portrait_x = bonus_2_portrait_x();
		player->x = portrait_x;
		sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		AFTER(player, 22)->animation = sign_animation;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	else
	{
		current_level = (uint8_t)(player->bonus_2.level >> 8u);
		if ((int8_t)current_level <= 0x48)
			bonus_2_level(player, &controls_and_bit, &level_full);
		else
		{
			reaction_time_2 = player->bonus_2.reaction_time;
			jump_step = reaction_time_2 >> 1;
			ram.bonus_2_meter_offset = TABLE8(bonus_2_level_object_x_moves, (uint16_t)(jump_step + (int8_t)((((uint32_t)ram.bonus_2_player_number << 1) << 1) << 1)));
			if (jump_step != 7u)
				bonus_2_level(player, &controls_and_bit, &level_full);
			else
			{
				player->animation = 0x89u;
				bonus_2_level(player, &controls_and_bit, &level_full);
			}
		}
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a reaction to yelling: the player bounces up and down. */
void bonus_2_bounce(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0, portrait_x = 0;
	uint8_t reaction_time = 0, sign_animation = 0, current_level = 0, reaction_time_2 = 0, animation = 0;

	reaction_time = player->bonus_2.reaction_time;
	player->bonus_2.reaction_time = reaction_time - 1u;
	if (reaction_time == 1u)
	{
		player->bonus_2.reaction = 1u;
		portrait_x = bonus_2_portrait_x();
		player->x = portrait_x;
		sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
		AFTER(player, 22)->animation = sign_animation;
		bonus_2_level(player, &controls_and_bit, &level_full);
	}
	else
	{
		current_level = (uint8_t)(player->bonus_2.level >> 8u);
		if ((int8_t)current_level <= 0x18)
			bonus_2_level(player, &controls_and_bit, &level_full);
		else
		{
			reaction_time_2 = player->bonus_2.reaction_time;
			player->y = 0xC0u + (int8_t)((((reaction_time_2 & 2u) << 1) << 1) - 4u);
			animation = player->animation;
			player->animation = animation | 0x80u;
			bonus_2_level(player, &controls_and_bit, &level_full);
		}
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player's level: shows it on the meter; it falls each frame, a press raises it and sometimes
   starts a reaction, and a long silence drops it; carry when full. */
void bonus_2_level(struct object *player, uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint8_t a = 0, b = 0;
	uint16_t controls_and_bit = 0;
	uint8_t level_high = 0, bonus_state = 0, pressed_controls = 0, quiet_frames = 0, quiet_frames_2 = 0, reaction = 0, level_low_bits = 0, sign_animation = 0, reaction_2 = 0;
	uint16_t level = 0, lowered_level = 0, level_2 = 0, dropped_level = 0, level_3 = 0, raised_level = 0;
	uint32_t random_rolled_once = 0, random_rolled_twice = 0, reaction_halfword = 0;

	bonus_2_place_meter(player);
	level_high = (uint8_t)(player->bonus_2.level >> 8u);
	a = (level_high >> 1) >> 1;
	b = a;
	AFTER(player, 1)->animation = ((a >> 1) >> 1) - 0x6Fu;
	if (b <= 0x14u)
	{
		bonus_state = io_read8(bonus_2_state);
		a = bonus_state;
		if (a == 2u || a == 5u)
		{
			level = player->bonus_2.level;
			lowered_level = level - 8u;
			a = (uint8_t)(lowered_level >> 8);
			b = (uint8_t)lowered_level;
			if ((int16_t)lowered_level < 0)
			{
				a = 0u;
				b = 0u;
			}
			player->bonus_2.level = ((uint32_t)a << 8) | b;
			pressed_controls = (uint8_t)player->target_dy;
			if ((pressed_controls & 0x30u) == 0u)
			{
				quiet_frames = player->bonus_2.quiet_frames;
				if (quiet_frames == 0xFu)
				{
					level_2 = player->bonus_2.level;
					dropped_level = level_2 - 0xB0u;
					a = (uint8_t)(dropped_level >> 8);
					b = (uint8_t)dropped_level;
					if ((int16_t)dropped_level < 0)
					{
						a = 0u;
						b = 0u;
						player->bonus_2.quiet_frames = 0u;
					}
					player->bonus_2.level = ((uint32_t)a << 8) | b;
					controls_and_bit = b;
					bonus_2_not_full(&controls_and_bit, &level_full);
				}
				else
				{
					quiet_frames_2 = player->bonus_2.quiet_frames;
					player->bonus_2.quiet_frames = quiet_frames_2 + 1u;
					controls_and_bit = b;
					bonus_2_not_full(&controls_and_bit, &level_full);
				}
			}
			else
			{
				level_3 = player->bonus_2.level;
				raised_level = level_3 + 0x180u;
				b = (uint8_t)raised_level;
				player->bonus_2.level = ((uint32_t)(raised_level >> 8) << 8) | b;
				player->bonus_2.quiet_frames = 0u;
				reaction = player->bonus_2.reaction;
				a = reaction;
				level_full = a < 3u;
				if ((int8_t)a < 3)
				{
					level_low_bits = b & 3u;
					b = level_low_bits;
					if (level_low_bits == 0u)
					{
						a = ram.random_number;
						random_rolled_once = ((uint32_t)a << 1) | level_full;
						level_full = a >> 7;
						a = (uint8_t)random_rolled_once;
						random_rolled_twice = ((uint32_t)a << 1) | level_full;
						level_full = a >> 7;
						b = 0x10u;
						reaction_halfword = ((uint32_t)(uint8_t)(((((uint32_t)(uint8_t)random_rolled_twice << 1) | level_full) & 3u) + 8u) << 8) | 0x10u;
						player->bonus_2.reaction = (uint8_t)(reaction_halfword >> 8u);
						player->bonus_2.reaction_time = (uint8_t)reaction_halfword;
						player->animation = 0x88u;
						sign_animation = AFTER(player, 22)->bonus_2.sign_kept_animation;
						AFTER(player, 22)->animation = sign_animation + 1u;
						player->y = 0xC0u;
					}
				}
				controls_and_bit = b;
				bonus_2_not_full(&controls_and_bit, &level_full);
			}
		}
		else
		{
			controls_and_bit = b;
			bonus_2_not_full(&controls_and_bit, &level_full);
		}
	}
	else
	{
		reaction_2 = player->bonus_2.reaction;
		a = reaction_2;
		if ((int8_t)a < 8)
		{
			b = 7u;
			player->bonus_2.reaction = 7u;
		}
		level_full = 1u;
		controls_and_bit = ((uint32_t)(uint8_t)~a << 8) | b;
	}
	*p_controls_and_bit = controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: a player's state that only says its level is not full. */
void bonus_2_not_full(uint16_t *p_controls_and_bit, uint32_t *p_level_full)
{
	uint32_t level_full = *p_level_full;
	uint16_t controls_and_bit = 0;

	level_full = 0u;
	controls_and_bit = 0u;
	*p_controls_and_bit = (*p_controls_and_bit & 0xFFu) | controls_and_bit;
	*p_level_full = level_full;
}

/* Bonus 2: the x of the current player's portrait (the middle while it shows how it goes). */
uint16_t bonus_2_portrait_x(void)
{
	uint16_t portrait_x = 0;
	uint8_t player_x_high = 0, player_x_low = 0;
	uint8_t bonus_state = 0;
	uint16_t table_x = 0;

	bonus_state = io_read8(bonus_2_state);
	if (bonus_state != 2u)
	{
		table_x = bonus_2_player_x[(int8_t)((uint8_t)((uint32_t)ram.bonus_2_player_number << 1)) / 2];
		player_x_high = table_x >> 8;
		player_x_low = table_x;
		portrait_x = ((uint32_t)player_x_high << 8) | player_x_low;
		return portrait_x;
	}
	portrait_x = 0xA8u;
	return portrait_x;
}

/* Bonus 2: places a player's level meter beside its portrait. */
uint16_t bonus_2_place_meter(struct object *player)
{
	uint16_t meter_x = 0;
	uint8_t kind = 0;
	uint16_t dx = 0, player_x_place = 0, player_y_place = 0, z = 0;

	kind = player->kind;
	dx = (((uint32_t)(uint8_t)bonus_2_level_object_offsets[(int8_t)((uint32_t)kind << 1) / 2].dx << 8u) | (uint8_t)bonus_2_level_object_offsets[(int8_t)((uint32_t)kind << 1) / 2].dz);
	player_x_place = player->x;
	meter_x = player_x_place + (int8_t)(dx >> 8) + ram.bonus_2_meter_offset;
	AFTER(player, 1)->x = meter_x;
	player_y_place = player->y;
	AFTER(player, 1)->y = player_y_place - 2u;
	z = player->z;
	AFTER(player, 1)->z = z + (int8_t)dx;
	return meter_x;
}

/* Does nothing: the sign that would go with bonus 2 (unused_bonus_2_put_sign, right after it) is not
   put. */
void bonus_2_draw_sign(void)
{
}

/* Unused: would put a kind 0E sign (animation 8F) at the given place. */
void unused_bonus_2_put_sign(void)
{
	OBJECT_NUMBER(31)->flags = 0x80u;
	OBJECT_NUMBER(31)->x = ram.bonus_draw_x - 0x28u;
	OBJECT_NUMBER(31)->y = 0xA0u;
	OBJECT_NUMBER(31)->z = ram.bonus_draw_y;
	OBJECT_NUMBER(31)->kind = 0xEu;
	OBJECT_NUMBER(31)->animation = 0x8Fu;
}

/* Unused: a bare return. */
void unused_bonus_rts(void)
{
}

/* Unreached: would take the sign of unused_bonus_2_put_sign off. */
void unreached_bonus_clear_sign(void)
{
	OBJECT_NUMBER(31)->flags = 0u;
}
