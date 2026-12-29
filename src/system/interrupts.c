/**
 *    Name:        system/interrupts.c
 *    Description: the IRQ's handler (the K052109's, at VBLANK: the inputs, the coin counters, the jobs) and the FIRQ's (the sprite DMA's)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The IRQ's routine, at each frame: counts the coins and pulses the coin counters, enters the test mode
   when its switch is pressed, sends the Z80 one queued sound command, then reads the controls, sets the
   tile layers' scrolls, runs the palette jobs and the routine of the game's state (test mode, attract or
   game) and updates the sprites for the DMA. */
void irq_handler(void)
{
	uint32_t coin_dropped = 0;
	uint8_t coin_bit = 0, control = 0, output = 0, scroll_fraction_kept = 0, scroll_fraction_left = 0, sprite_control = 0;
	uint16_t controls = 0, controls_port = 0, port = 0, queue_place = 0, request = 0, slot = 0;
	uint8_t saved_board_control = 0;
	uint8_t coin_port = 0, mode_before_firq = 0, test_inputs = 0, sound_irq_read = 0, watchdog_read = 0;
	uint16_t sound_command = 0, layer_a_x = 0, layer_a_chip_x = 0, layer_a_x_swapped = 0, layer_b_x = 0, layer_b_chip_x = 0, layer_b_x_swapped = 0, kept_layer_a_x = 0, kept_layer_a_y = 0, kept_layer_b_x = 0, kept_layer_b_y = 0, camera_x_low = 0, camera_y_low = 0, cemetery_scroll_low = 0;
	struct queued_sound *sound_slot_place = NULL;

	disable_irq();
	io_write8(tile_chip_irq_control, 0xFBu);
	enable_irq();
	take_interrupts();
	io_write8(tile_chip_irq_control, 0xFFu);
	saved_board_control = ram.board_control;
	ram.coins_inserted = 0u;
	ram.coin_inputs_before = ram.coin_inputs_last;
	ram.coin_inputs_last = ram.coin_inputs;
	coin_port = io_read8(coin_switch_port);
	ram.coin_inputs = ~coin_port;
	mode_before_firq = ram.game_mode;
	firq_point();
	take_interrupts();
	if (mode_before_firq != 0u)
	{
		if (ram.slot_1_counter_time == 0u)
		{
			if (ram.slot_1_counter_pulses != 0u)
			{
				ram.slot_1_counter_pulses--;
				output = ram.board_output | 1u;
				ram.board_output = output;
				io_write8(board_output_register, output);
				ram.slot_1_counter_time = 8u;
			}
		}
		else
		{
			ram.slot_1_counter_time--;
			if (ram.slot_1_counter_time != 4u)
			{
				output = ram.board_output & ~1u;
				ram.board_output = output;
				io_write8(board_output_register, output);
			}
		}
		if (ram.four_coin_slots == 0u)
		{
			if (ram.slot_2_counter_time == 0u)
			{
				if (ram.slot_2_counter_pulses != 0u)
				{
					ram.slot_2_counter_pulses--;
					output = ram.board_output | 2u;
					ram.board_output = output;
					io_write8(board_output_register, output);
					ram.slot_2_counter_time = 8u;
				}
			}
			else
			{
				ram.slot_2_counter_time--;
				if (ram.slot_2_counter_time != 4u)
				{
					output = ram.board_output & ~2u;
					ram.board_output = output;
					io_write8(board_output_register, output);
				}
			}
		}
		coin_bit = 1u;
		coin_dropped = coin_inserted(coin_bit);
		if (coin_dropped)
		{
			slot = ADDRESS(&ram.slot_credits);
			add_coin(COIN_SLOT(slot));
		}
		coin_bit = 2u;
		coin_dropped = coin_inserted(coin_bit);
		if (coin_dropped)
		{
			slot = ADDRESS(&ram.slot_2_credits);
			add_coin(COIN_SLOT(slot));
		}
		if (ram.four_coin_slots != 0u)
		{
			coin_bit = 4u;
			coin_dropped = coin_inserted(coin_bit);
			if (coin_dropped)
			{
				slot = ADDRESS(&ram.slot_3_credits);
				add_coin(COIN_SLOT(slot));
			}
			coin_bit = 8u;
			coin_dropped = coin_inserted(coin_bit);
			if (coin_dropped)
			{
				slot = ADDRESS(&ram.slot_4_credits);
				add_coin(COIN_SLOT(slot));
			}
		}
		test_inputs = io_read8(test_eeprom_port);
		if ((test_inputs & 1u) == 0u)
		{
			ram.palette_request_kind = 3u;
			request = 0u;
			palette_request(slot, request);
			ram.in_attract = 0u;
			ram.game_mode = 0u;
			ram.mode_step = 0u;
			ram.mode_phase = 0u;
			ram.game_step = 0u;
		}
	}
	queue_place = ram.sound_queue_read;
	if (queue_place != ram.sound_queue_write)
	{
		sound_slot_place = QUEUED_SOUND(queue_place);
		queue_place = ADDRESS(sound_slot_place) + 2u;
		sound_command = sound_slot_place->command;
		io_write16(sound_command_port, sound_command);
		sound_irq_read = io_read8(sound_irq_port);
		if (queue_place > ADDRESS(&ram.sound_queue) + 0x3Bu)
			queue_place = ADDRESS(&ram.sound_queue);
		ram.sound_queue_read = queue_place;
	}
	if (ram.irq_busy != 0u)
	{
		control = saved_board_control;
		ram.board_control = control;
		io_write8(board_control_register, control);
		return;
	}
	ram.frame_count++;
	ram.irq_busy = 1u;
	watchdog_read = io_read8(watchdog_port);
	run_palette_jobs();
	port = player_1_input_port;
	controls = ADDRESS(&ram.player_controls);
	read_controls(controls, port);
	port = player_2_input_port;
	controls = ADDRESS(&ram.player_controls) + 0x4u;
	read_controls(controls, port);
	port = player_3_input_port;
	controls = ADDRESS(&ram.player_controls) + 0x8u;
	read_controls(controls, port);
	controls_port = player_4_input_port;
	controls = ADDRESS(&ram.player_controls) + 0xCu;
	read_controls(controls, controls_port);
	layer_a_x = ram.layer_a_scroll_x;
	layer_a_chip_x = layer_a_x - 0x5Au;
	layer_a_x_swapped = ((layer_a_chip_x >> 8) & 1u) | 0x1000u;
	io_write16(tile_chip_layer_a_x, ((uint32_t)(uint8_t)layer_a_chip_x << 8) | (uint8_t)layer_a_x_swapped);
	io_write8(tile_chip_layer_a_y, (uint8_t)ram.layer_a_scroll_y - 0x10u);
	control = ram.board_control & ~3u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	layer_b_x = ram.layer_b_scroll_x;
	layer_b_chip_x = layer_b_x - 0x5Au;
	layer_b_x_swapped = ((layer_b_chip_x >> 8) & 1u) | 0x1000u;
	io_write16(tile_chip_layer_b_x, ((uint32_t)(uint8_t)layer_b_chip_x << 8) | (uint8_t)layer_b_x_swapped);
	io_write8(tile_chip_layer_b_y, (uint8_t)ram.layer_b_scroll_y - 0x10u);
	kept_layer_a_x = ram.layer_a_scroll_x;
	ram.layer_a_last_scroll_x = kept_layer_a_x;
	kept_layer_a_y = ram.layer_a_scroll_y;
	ram.layer_a_last_scroll_y = kept_layer_a_y;
	kept_layer_b_x = ram.layer_b_scroll_x;
	ram.layer_b_last_scroll_x = kept_layer_b_x;
	kept_layer_b_y = ram.layer_b_scroll_y;
	ram.layer_b_last_scroll_y = kept_layer_b_y;
	ram.last_stage_scroll_x = (ram.last_stage_scroll_x & 0xFFu) | (((uint8_t)(ram.camera_x >> 8u) & 0xFFu) << 8u);
	camera_x_low = (((uint32_t)(ram.camera_x & 0xFFu) << 8u) | ram.camera_x_fraction);
	ACROSS16(ram.last_stage_scroll_x, 1) = camera_x_low;
	ram.last_stage_scroll_y = (ram.last_stage_scroll_y & 0xFFu) | (((uint8_t)(ram.camera_y >> 8u) & 0xFFu) << 8u);
	camera_y_low = (((uint32_t)(ram.camera_y & 0xFFu) << 8u) | ram.camera_y_fraction);
	ACROSS16(ram.last_stage_scroll_y, 1) = camera_y_low;
	ram.last_cemetery_scroll_high = (uint8_t)(ram.cemetery_scroll >> 8u);
	cemetery_scroll_low = (((uint32_t)(ram.cemetery_scroll & 0xFFu) << 8u) | ram.cemetery_scroll_fraction);
	scroll_fraction_left = (uint8_t)cemetery_scroll_low;
	ram.last_cemetery_scroll_low = ((uint32_t)(cemetery_scroll_low >> 8) << 8) | scroll_fraction_left;
	do
	{
	} while (ram.dma_pending != 0u);
	ram.dma_pending = 1u;
	scroll_fraction_kept = scroll_fraction_left;
	switch ((int8_t)(uint8_t)((uint32_t)ram.game_mode << 1))
	{
	case 0:
		test_mode(scroll_fraction_kept);
		break;
	case 2:
		attract(controls_port);
		break;
	case 4:
		game_mode_frame(controls_port);
		break;
	}
	draw_scrolled_layer_edges();
	update_sprites();
	control = saved_board_control;
	ram.board_control = control;
	io_write8(board_control_register, control);
	enable_firq();
	take_interrupts();
	control = ram.board_control | 4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	sprite_control = ram.sprite_chip_control | 0x10u;
	ram.sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	ram.window_bank = 0x20u;
	set_lines(ram.window_bank);
	ram.irq_busy = 0u;
}

/* The test mode's routine at each frame, by game_scene: its start, then bank 2F's test mode. */
void test_mode(uint8_t scroll_fraction_left)
{
	switch ((int8_t)(uint8_t)((uint32_t)ram.mode_step << 1))
	{
	case 0:
		test_mode_start();
		return;
	case 2:
		test_mode_run(scroll_fraction_left);
		return;
	}
}

/* Starts the test mode: clears the tile layers, the scores and the game's variables, and the test mode's
   variables at 5900-59EF. */
void test_mode_start(void)
{
	uint16_t clear_from = 0, clear_to = 0, count = 0;

	clear_tile_layers();
	reset_for_game();
	clear_from = ADDRESS(&ram.test_mode_variables);
	clear_to = 0x5901u;
	ram.test_mode_variables = 0u;
	count = 0xEFu;
	while (count != 0u)
	{
		mem_write8(clear_to, mem_read8(clear_from));
		clear_from++;
		clear_to++;
		count--;
	}
	ram.mode_step++;
}

/* Runs a frame of bank 2F's test mode. */
void test_mode_run(uint8_t scroll_fraction_left)
{
	uint8_t saved_b = 0;

	saved_b = scroll_fraction_left;
	ram.window_bank = 0x2Fu;
	set_lines(ram.window_bank);
	scroll_fraction_left = saved_b;
	test_run_page(scroll_fraction_left);
}

/* The FIRQ's routine, once the sprite DMA is over: turns the FIRQ and the K053246's interrupt off and
   clears dma_pending, which lets the next frame's sprites be written. */
void firq_handler(void)
{
	uint8_t control = 0, sprite_control = 0;

	disable_firq();
	control = ram.board_control & ~4u;
	ram.board_control = control;
	io_write8(board_control_register, control);
	sprite_control = ram.sprite_chip_control & 0xEFu;
	ram.sprite_chip_control = sprite_control;
	io_write8(sprite_chip_control_register, sprite_control);
	ram.dma_pending = 0u;
}
