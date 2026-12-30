/**
 *    Name:        system/boot.c
 *    Description: the start: the screen set up, the RAM and ROM checks, the main loop that runs the jobs
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* The start: sets the screen up, tests and clears the memory, runs the EEPROM test when the test switch
   is held, then the RAM ROM CHECK, loads the first palettes, sets the queues, the high score table and
   the settings, starts the frames and runs the main loop: bank 20's background work and the jobs the
   queue holds, one at a time. */
void boot(void)
{
	uint32_t work_ram_good = 0;
	uint8_t eeprom_bad = 0, job_argument = 0, job_kind = 0, letters_left = 0, palette_count = 0, pattern = 0, screen_flip = 0, table_bytes_left = 0;
	uint16_t bytes_left = 0, cell_2 = 0, default_entries = 0, eeprom_answer = 0, high_score_place = 0, ignored16 = 0, ignored16_2 = 0, letters = 0, place = 0, queue_place = 0, test_place = 0;
	struct queued_job *job_place = NULL;
	uint16_t checked_place = 0, job_word = 0;

	set_cabinet_outputs(0x30u);
	set_tile_pages(0x10u, 0x32u);
	scroll_layer_a_by_lines(0u);
	send_sound_command(0u);
	flip_layers(0u);
	place_sprites_x(0u);
	place_sprites_y(0u);
	set_layer_depths(4u, 0x28u, 0x18u);
	show_screen();
	pattern = 0u;
	do
	{
		test_place = ADDRESS(&ram.ram_test_start);
		bytes_left = 0x300u;
		do
		{
			put_byte(test_place, pattern);
			test_place++;
			bytes_left--;
		} while (bytes_left != 0u);
		test_place = ADDRESS(&ram.ram_test_start);
		bytes_left = 0x300u;
		do
		{
			checked_place = test_place;
			test_place = checked_place + 1u;
			if (pattern != byte_at(checked_place))
			{
				letters_left = 0x1Bu;
				letters = ram_check_bad_texts_ADDRESS;
				place = 0x2313u;
				do
				{
					put_tile_colour(place, 0u);
					put_tile(place, SCREEN_TEXT_BYTE(letters) - 0x30u);
					place++;
					letters++;
					letters_left--;
				} while (letters_left != 0u);
				reset_sound();
				boot();
				return;
			}
			bytes_left--;
		} while (bytes_left != 0u);
		pattern += 0x55u;
	} while (pattern != 0x54u);
	test_place = ADDRESS(&ram.ram_test_start);
	bytes_left = 0x300u;
	do
	{
		put_byte(test_place, 0u);
		test_place++;
		bytes_left--;
	} while (bytes_left != 0u);
	work_ram_good = check_work_ram();
	if (work_ram_good == 0u)
	{
		letters_left = 0x1Bu;
		letters = ram_check_bad_texts_ADDRESS;
		place = 0x2313u;
		do
		{
			put_tile_colour(place, 0u);
			put_tile(place, SCREEN_TEXT_BYTE(letters) - 0x30u);
			place++;
			letters++;
			letters_left--;
		} while (letters_left != 0u);
		reset_sound();
		boot();
		return;
	}
	fill_bytes(ADDRESS(&ram.floor_map), 0u, 0x2000u);
	fill_bytes(ADDRESS(&ram.bonus_2_state_and_timer), 0u, 0x1C0u);
	fill_bytes(ADDRESS(&ram.name_entry_state), 0u, 0x1C0u);
	fill_bytes(palette_jobs, 0u, 0x400u);
	fill_bytes(0x2000u, 0u, 0x2000u);
	clear_palette(0u, 0x1000u);
	leftover_y = 0xFFFu;
	flip_sprites(0u);
	ram.sprites_pending = 1u;
	while (ram.sprites_pending != 0u)
		next_frame();
	if (test_switch_held())
	{
		set_check_colours();
		clear_tile_layers();
		print_game_text(6u);
		ram.window_bank = 0x2Fu;
		select_data_bank(ram.window_bank);
		eeprom_answer = eeprom_test();
		eeprom_bad = (uint8_t)(eeprom_answer >> 8);
		if (eeprom_bad != 0u)
		{
			print_game_text(8u);
			for (;;)
				next_frame();
		}
		print_game_text(7u);
		print_game_text(9u);
		ram.window_bank = 0x2Fu;
		select_data_bank(ram.window_bank);
		eeprom_reset_settings();
		print_game_text(0xAu);
		while (test_switch_held())
			next_frame();
	}
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	cell_2 = eeprom_read_byte(0x6Fu);
	screen_flip = (uint8_t)cell_2;
	if (screen_flip != 0u)
		flip_layers(1u);
	else
		flip_layers(0u);
	ram_rom_check();
	scroll_layer_a(0u, 0u);
	scroll_layer_b(0u, 0u);
	load_palettes(0u, boot_table_ADDRESS, 0xFu);
	palette_count = 3u;
	load_palettes(0x400u, 0x6F00u, palette_count);
	load_palettes(0x800u, 0x6000u, palette_count);
	load_palettes(0xA00u, 0x6860u, palette_count);
	clear_tile_layers();
	clear_tile_layers();
	ram.sprites_pending = 1u;
	draw_boot_pattern();
	queue_place = ADDRESS(&ram.job_queue);
	ram.job_queue_write = ADDRESS(&ram.job_queue);
	ram.job_queue_read = ADDRESS(&ram.job_queue);
	do
	{
		QUEUED_JOB(queue_place)->job = 0xFFFFu;
		queue_place += 2u;
	} while (queue_place != ADDRESS(&ram.high_scores));
	queue_place = ADDRESS(&ram.sound_queue);
	ram.sound_queue_write = ADDRESS(&ram.sound_queue);
	ram.sound_queue_read = ADDRESS(&ram.sound_queue);
	do
	{
		QUEUED_SOUND(queue_place)->command = 0xFFFFu;
		queue_place += 2u;
	} while (queue_place != ADDRESS(&ram.job_queue_write));
	high_score_place = ADDRESS(&ram.high_scores);
	default_entries = default_high_scores_ADDRESS;
	table_bytes_left = 0x50u;
	do
	{
		BYTE_VARIABLE(high_score_place)->value = DEFAULT_HIGH_SCORE_BYTE(default_entries);
		high_score_place++;
		default_entries++;
		table_bytes_left--;
	} while (table_bytes_left != 0u);
	clear_objects(&ignored16_2, &ignored16);
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	eeprom_load_settings();
	apply_settings();
	ram.game_mode = 1u;
	set_cabinet_outputs(ram.cabinet_outputs);
	ram.frame_busy = 0u;
	ram.sprites_pending = 1u;
	start_frames();
	for (;;)
	{
		ram.window_bank = 0x20u;
		select_data_bank(ram.window_bank);
		gauges_draw();
		job_place = QUEUED_JOB(ram.job_queue_read);
		job_word = job_place->job;
		job_kind = (uint8_t)(job_word >> 8);
		job_argument = (uint8_t)job_word;
		if ((int16_t)job_word < 0)
		{
			next_frame();
			continue;
		}
		job_place->job = 0xFFFFu;
		job_place = AFTER(job_place, 1);
		if (ADDRESS(job_place) >= ADDRESS(&ram.job_queue) + 0x3Bu)
			job_place = QUEUED_JOB(ADDRESS(&ram.job_queue));
		ram.job_queue_read = ADDRESS(job_place);
		job_kind <<= 1;
		switch ((int8_t)job_kind)
		{
		case 0:
			job_clear_screen(job_argument);
			break;
		case 2:
			job_print_game_text(job_argument);
			break;
		case 4:
			job_set_text_colour(job_argument);
			break;
		case 6:
			job_add_marge_score(job_argument);
			break;
		case 8:
			job_add_homer_score(job_argument);
			break;
		case 10:
			job_add_bart_score(job_argument);
			break;
		case 12:
			job_add_lisa_score(job_argument);
			break;
		case 14:
		case 16:
		case 18:
		case 20:
		case 22:
		case 24:
		case 26:
		case 28:
		case 30:
			job_none();
			break;
		}
	}
}

/* Unused: the SWI and NMI vectors' routine; it returns at once and nothing raises them. */
void ignore_interrupt(void)
{
}

/* Takes the settings the test mode keeps at 59F1 into the game's variables: the coinage, the coin slots'
   mode, the lives, the difficulty, the sound in the attract, the screen flipped or not (the layers and
   the sprites set for it), the bit of the cabinet's outputs for the sound and the first credit's extra
   coins. */
void apply_settings(void)
{
	uint8_t coinage = 0, coinage_coins = 0, output = 0;
	uint8_t coinage_byte = 0;

	coinage = coinages[(int8_t)ram.coin_setting];
	coinage_byte = coinage;
	coinage &= 0xFu;
	ram.slot_1_credits_per_coins = coinage;
	ram.slot_2_credits_per_coins = coinage;
	coinage_coins = coinage_byte >> 4;
	ram.slot_1_coins_per_credit = coinage_coins;
	ram.slot_2_coins_per_credit = coinage_coins;
	if (ram.coin_slots_setting == 0u)
	{
		ram.separate_coin_slots = 1u;
		ram.four_coin_slots = 1u;
	}
	else
	{
		ram.separate_coin_slots = 0u;
		ram.four_coin_slots = 0u;
	}
	ram.lives_per_credit = ram.lives_option + 1u;
	ram.difficulty_setting = ram.difficulty_option;
	ram.attract_sound = ram.attract_sound_option;
	if (ram.screen_flip_option != 0u)
	{
		flip_layers(1u);
		flip_sprites(1u);
		ram.flip_screen = 1u;
		place_sprites_x(0x255u);
		ram.sprite_scroll_x = 0x255u;
		place_sprites_y(0x71u);
		ram.sprite_scroll_y = 0x71u;
	}
	else
	{
		flip_layers(0u);
		flip_sprites(0u);
		ram.flip_screen = 0u;
		place_sprites_x(0x15u);
		ram.sprite_scroll_x = 0x15u;
		place_sprites_y(0x261u);
		ram.sprite_scroll_y = 0x261u;
	}
	ram.sprite_scroll_x_pad = 0u;
	ram.sprite_scroll_y_pad = 0u;
	output = 0x30u;
	if (ram.sound_output_option != 0u)
		output |= 4u;
	ram.cabinet_outputs = output;
	ram.first_credit_extra_coins = ram.first_credit_coins_option;
}

/* Fills the text layer's middle, 36 tiles by 32 rows, with a pattern of tiles 2E 2F over 2C 2D. */
void draw_boot_pattern(void)
{
	uint8_t pairs_left = 0, rows_left = 0;
	uint16_t place = 0;

	place = 0x200Eu;
	rows_left = 0x10u;
	do
	{
		pairs_left = 0x12u;
		do
		{
			put_two_tiles(place, 0x2F2Eu);
			place += 2u;
			pairs_left--;
		} while (pairs_left != 0u);
		place += 0x1Cu;
		pairs_left = 0x12u;
		do
		{
			put_two_tiles(place, 0x2D2Cu);
			place += 2u;
			pairs_left--;
		} while (pairs_left != 0u);
		place += 0x1Cu;
		rows_left--;
	} while (rows_left != 0u);
}

/* Tests the memory 4000-5CFF word by word; Z when it is good. */
uint32_t check_work_ram(void)
{
	uint32_t work_ram_good = 0;
	uint16_t test_result = 0;

	test_result = test_ram_words(0xE80u, ADDRESS(&ram.floor_map));
	work_ram_good = (uint8_t)test_result == 0u;
	return work_ram_good;
}

/* The RAM ROM CHECK screen: tests the sprites', the tiles' and the palette's memory and the EEPROM, adds
   up the program's four ROMs and checks them against their sums, asks the sound program to check its ROM
   and RAM, prints OK or BAD by each one and each sum, waits a while and restarts the game when anything
   was bad. */
void ram_rom_check(void)
{
	uint8_t answer_bits = 0, check_result = 0;
	uint16_t answer = 0, bad = 0, check_word = 0, ignored16 = 0, ignored16_3 = 0, start = 0;
	uint8_t summed_bank = 0;
	uint8_t wait_loops_was = 0;
	uint16_t sum_13c = 0, sum_15c = 0, sum_16c = 0, sum_17c = 0;

	ram.check_failed = 0u;
	ram.check_11f = 0u;
	check_word = test_ram_words(0x1000u, 0x2000u);
	check_result = (uint8_t)check_word;
	ram.check_1j = check_result;
	check_word = test_ram_words(0xC00u, 0x2000u);
	check_result = (uint8_t)check_word;
	ram.check_16g = check_result;
	check_word = test_ram_words(0xE0u, ADDRESS(&ram.bonus_2_state_and_timer));
	check_result = (uint8_t)check_word;
	ram.check_16g |= check_result;
	check_word = test_ram_words(0xC00u, 0u);
	check_result = (uint8_t)check_word;
	ram.check_16f = check_result;
	check_word = test_ram_words(0xE0u, ADDRESS(&ram.name_entry_state));
	check_result = (uint8_t)check_word;
	ram.check_16f |= check_result;
	start = palette_jobs;
	check_word = test_ram_words(0x200u, start);
	check_result = (uint8_t)check_word;
	ram.check_16f |= check_result;
	check_word = test_ram_bytes(0x800u, 1u);
	check_result = (uint8_t)check_word;
	ram.check_9g = check_result;
	check_word = test_ram_bytes(0x800u, 0u);
	check_result = (uint8_t)check_word;
	ram.check_8g = check_result;
	ram.window_bank = 0x2Fu;
	select_data_bank(ram.window_bank);
	check_word = eeprom_verify();
	check_result = (uint8_t)check_word;
	ram.check_12c = check_result;
	clear_tile_layers();
	print_game_text(0xBu);
	bad = ram.check_11f;
	print_check_result(0x2122u, (uint8_t)bad);
	bad = ram.check_1j;
	print_check_result(0x21A2u, (uint8_t)bad);
	bad = ram.check_16g;
	print_check_result(0x2222u, (uint8_t)bad);
	bad = ram.check_16f;
	print_check_result(0x22A2u, (uint8_t)bad);
	bad = ram.check_9g;
	print_check_result(0x2322u, (uint8_t)bad);
	bad = ram.check_8g;
	print_check_result(0x23A2u, (uint8_t)bad);
	bad = ram.check_12c;
	print_check_result(0x2422u, (uint8_t)bad);
	set_check_colours();
	ram.rom_sum = 0u;
	summed_bank = 0x20u;
	do
	{
		ram.window_bank = summed_bank;
		select_data_bank(ram.window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x30u);
	sum_13c = ram.rom_sum;
	if (sum_13c != rom_13c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x24A2u, (uint8_t)bad);
	print_rom_sum(0x24A6u, (uint8_t)bad);
	ram.rom_sum = 0u;
	add_fixed_bytes(fixed_program_start_ADDRESS, fixed_program_start_ADDRESS);
	do
	{
		ram.window_bank = summed_bank;
		select_data_bank(ram.window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x3Cu);
	sum_15c = ram.rom_sum;
	if (sum_15c != rom_15c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x2522u, (uint8_t)bad);
	print_rom_sum(0x2526u, (uint8_t)bad);
	ram.rom_sum = 0u;
	summed_bank = 0u;
	do
	{
		ram.window_bank = summed_bank;
		select_data_bank(ram.window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x10u);
	sum_16c = ram.rom_sum;
	if (sum_16c != rom_16c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x25A2u, (uint8_t)bad);
	print_rom_sum(0x25A6u, (uint8_t)bad);
	ram.rom_sum = 0u;
	do
	{
		ram.window_bank = summed_bank;
		select_data_bank(ram.window_bank);
		add_bank_bytes();
		summed_bank++;
	} while (summed_bank != 0x20u);
	sum_17c = ram.rom_sum;
	if (sum_17c != rom_17c_sum[0])
		check_result = 3u;
	else
		check_result = 0u;
	bad = check_result;
	bad = print_check_result(0x2622u, (uint8_t)bad);
	print_rom_sum(0x2626u, (uint8_t)bad);
	ask_sound_cpu_check(&ignored16, &answer);
	answer_bits = (uint8_t)(answer >> 8);
	if ((int8_t)answer_bits >= 0)
	{
		check_word = read_sound_rom_sum();
		ram.rom_sum = check_word;
		ask_sound_cpu_check(&ignored16, &answer);
		answer_bits = (uint8_t)(answer >> 8);
		check_result = 0u;
		if ((answer_bits & 2u) != 0u)
			check_result = 3u;
		bad = check_result;
		bad = print_check_result(0x26A2u, (uint8_t)bad);
		print_rom_sum(0x26A6u, (uint8_t)bad);
		ask_sound_cpu_check(&ignored16, &answer);
		answer_bits = (uint8_t)(answer >> 8);
		check_result = 0u;
		if ((answer_bits & 1u) != 0u)
			check_result = 3u;
		bad = check_result;
		print_check_result(0x2722u, (uint8_t)bad);
	}
	else
	{
		print_check_result(0x26A2u, (uint8_t)3u);
		print_check_result(0x2722u, (uint8_t)3u);
		ram.check_failed = 1u;
	}
	ram.check_wait_loops = 0x10u;
	do
	{
		wait_loops_was = ram.check_wait_loops;
		ram.check_wait_loops = wait_loops_was - 1u;
	} while (wait_loops_was != 1u);
	if (ram.check_failed != 0u)
	{
		boot();
		return;
	}
	clear_text_layer(&ignored16, &ignored16_3);
}

/* Sets the texts' colours for the RAM checks' screens: white (FFFF) at 0400, and red (001F) at 0420 for
   BAD. */
void set_check_colours(void)
{
	uint16_t colour_place = 0;
	uint8_t colours_to_set = 0;

	colour_place = 0x400u;
	colours_to_set = 0xFu;
	do
	{
		set_palette_colour(colour_place, 0xFFFFu);
		colour_place += 2u;
		colours_to_set--;
	} while (colours_to_set != 0u);
	set_palette_colour(colour_place, 0u);
	colour_place = 0x420u;
	colours_to_set = 0x10u;
	do
	{
		set_palette_colour(colour_place, 0x1Fu);
		colour_place += 2u;
		colours_to_set--;
	} while (colours_to_set != 0u);
}

/* Prints the sum the check added up (48FA) as four hex digits at X, in red when B is not 0. */
void print_rom_sum(uint16_t place, uint8_t bad)
{
	uint8_t colour = 0;
	uint16_t value = 0;

	colour = (uint8_t)bad;
	ram.hex_colour = 0u;
	if (colour != 0u)
		colour = 0x40u;
	ram.hex_colour = colour;
	value = ram.rom_sum;
	print_hex_word(place, value);
}

/* Adds the bytes of the bank in the window (6000-7FFF) to the check's sum. */
void add_bank_bytes(void)
{
	add_rom_bytes(0x6000u, 0x2000u);
}

/* Starts the check's sum and adds U bytes from X (the fixed program, 8000-FFFF). */
void add_fixed_bytes(uint16_t start, uint16_t count)
{
	ram.rom_sum = 0u;
	add_rom_bytes(start, count);
}

/* Prints OK, or BAD in red when B is not 0 (and marks the check as failed), at the tile U. */
uint16_t print_check_result(uint16_t place, uint8_t bad)
{
	uint8_t colour = 0, tile = 0;
	uint16_t letters = 0, tile_and_result = 0;
	uint8_t letters_left_was = 0;

	ram.check_failed |= bad;
	colour = bad;
	letters = check_result_texts_ADDRESS;
	if (colour != 0u)
	{
		letters += colour;
		colour = 0x40u;
	}
	ram.result_letters_left = 3u;
	do
	{
		put_tile_colour(place, colour);
		tile = SCREEN_TEXT_BYTE(letters) - 0x30u;
		letters++;
		put_tile(place, tile);
		place++;
		letters_left_was = ram.result_letters_left;
		ram.result_letters_left = letters_left_was - 1u;
	} while (letters_left_was != 1u);
	tile_and_result = (tile << 8) | bad;
	return tile_and_result;
}

/* Asks the sound program for its checks (command F181) and returns its answer in D, or 8F00 when it does
   not answer. */
void ask_sound_cpu_check(uint16_t *p_wait_left, uint16_t *p_answer)
{
	uint16_t wait_left = 0;
	uint8_t echoed = 0;
	uint16_t sound_reply = 0;

	send_sound_command(0xF181u);
	wait_left = 0x2000u;
	for (;;)
	{
		wait_left--;
		if (wait_left == 0u)
		{
			*p_answer = 0x8F00u;
			break;
		}
		echoed = sound_echo();
		if ((uint8_t)0x81u == echoed)
		{
			sound_reply = sound_answer();
			*p_answer = sound_reply;
			break;
		}
	}
	*p_wait_left = wait_left;
}

/* Asks the sound program for the sum of its ROM (commands F383 and F282) and returns it in D. */
uint16_t read_sound_rom_sum(void)
{
	uint8_t sum_high = 0, sum_low = 0;
	uint16_t sound_exchange = 0, sum = 0;

	sound_exchange = send_sound_command_and_wait(0xF383u);
	sum_high = (uint8_t)(sound_exchange >> 8);
	sound_exchange = send_sound_command_and_wait(0xF282u);
	sum_low = (uint8_t)(sound_exchange >> 8);
	sum = (sum_high << 8) | sum_low;
	return sum;
}

/* Sends the sound program the command FF00, without waiting. */
void reset_sound(void)
{
	send_sound_command(0xFF00u);
}

/* Sends the sound program the command in D and waits until it echoes the command's low byte; returns its
   answer in D. */
uint16_t send_sound_command_and_wait(uint16_t command)
{
	uint8_t echoed = 0;
	uint16_t sound_reply = 0;

	send_sound_command(command);
	do
	{
		echoed = sound_echo();
	} while ((uint8_t)command != echoed);
	sound_reply = sound_answer();
	return sound_reply;
}
