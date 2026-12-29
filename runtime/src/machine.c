/**
 *    Name:        machine.c
 *    Description: The Simpsons' board (Konami GX072) as the 053248 program sees it: memory map, banks, inputs,
 *                 interrupts, the EEPROM, the video chips' memories and registers
 *    Version:     0.1.0
 *    Created:     05-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME 0.289: konami/simpsons.cpp (main_map, eeprom_w, coin_counter_w, sound_interrupt_r,
 *    k052109_r/w, k053247_r/w, video_bank_select, object_dma, periodic_irq, dma_start, dma_end, banking_callback,
 *    tile_callback, machine_reset), konami/k052109.cpp (read, write, vblank_callback, device_reset),
 *    konami/k053246_k053247_k055673.cpp (k053246_r/w, k053246_set_objcha_line, k053246_is_irq_enabled,
 *    device_reset), konami/k053251.cpp (write), sound/k053260.cpp (main_read, main_write) and
 *    machine/eepromser.cpp and eeprom.cpp (the ER5911's serial interface and its timing). MAME's terms are in
 *    tools/core/konami/reference/mame/LICENSE.
 */
#include "simpsons/machine.h"

#include "game/data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

simpsons_machine simpsons_board;

/* The copies of the board's bytes the program holds pointers to (below) */
static void settle(void);
static void shadow_refresh(uint32_t from, uint32_t to);
static void shadow_forget(void);

static uint64_t now(void)
{
	return simpsons_board.now ? simpsons_board.now() : simpsons_board.cycles;
}

/* ---------------------------------------------------------------------------------------------------------
   The ER5911, 128 cells of 8 bits: after CS goes up, a start bit, 2 bits of command and 9 of address on DI,
   each taken as CLK goes up; a read gives the cell's bits on DO, a write takes 8 bits more. A write keeps it
   busy (READY low) for 1750 us
   --------------------------------------------------------------------------------------------------------- */

enum
{
	EEPROM_IN_RESET, EEPROM_WAIT_FOR_START_BIT, EEPROM_WAIT_FOR_COMMAND, EEPROM_READING_DATA,
	EEPROM_WAIT_FOR_DATA, EEPROM_WAIT_FOR_COMPLETION
};
enum
{
	EEPROM_INVALID, EEPROM_READ, EEPROM_WRITE, EEPROM_LOCK, EEPROM_UNLOCK, EEPROM_ERASE_ALL
};
enum { CS_RISING, CS_FALLING, CLK_RISING, CLK_FALLING };

#define EEPROM_COMMAND_ADDRESS_BITS  9
#define EEPROM_DATA_BITS             8
/* MAME's times, 1750 us for a write and 8000 us to erase it all, end at the first cycle at or past them: a
   cycle of the 053248 is 333333333332 attoseconds there, so 5250 cycles fall short of 1750 us */
#define EEPROM_WRITE_BUSY            (SIMPSONS_EEPROM_WRITE_CYCLES + 1u)
#define EEPROM_ERASE_ALL_BUSY        24001u

static bool eeprom_ready(void)
{
	return now() >= simpsons_board.eeprom.busy_until;
}

static void eeprom_execute_command(simpsons_eeprom *eeprom)
{
	/* the ER5911's commands: 01 and 11 write (it has no erase), 10 reads, 00 takes two more bits */
	eeprom->command = EEPROM_INVALID;
	eeprom->address = eeprom->command_address & ((1u << EEPROM_COMMAND_ADDRESS_BITS) - 1u);
	switch (eeprom->command_address >> EEPROM_COMMAND_ADDRESS_BITS)
	{
	case 0:
		switch (eeprom->address >> (EEPROM_COMMAND_ADDRESS_BITS - 2))
		{
		case 0: eeprom->command = EEPROM_LOCK; break;
		case 2: eeprom->command = EEPROM_ERASE_ALL; break;
		case 3: eeprom->command = EEPROM_UNLOCK; break;
		default: break;
		}
		eeprom->address = 0;
		break;
	case 2:
		eeprom->command = EEPROM_READ;
		break;
	default:
		eeprom->command = EEPROM_WRITE;
		break;
	}
	eeprom->bits = 0;
	switch (eeprom->command)
	{
	case EEPROM_READ:
		/* the dummy 0 before the first clock */
		eeprom->shift = 0;
		eeprom->state = EEPROM_READING_DATA;
		break;
	case EEPROM_WRITE:
		eeprom->shift = 0;
		eeprom->state = EEPROM_WAIT_FOR_DATA;
		break;
	case EEPROM_LOCK:
		eeprom->locked = true;
		eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_UNLOCK:
		eeprom->locked = false;
		eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_ERASE_ALL:
		if (eeprom->locked)
		{
			eeprom->state = EEPROM_IN_RESET;
			break;
		}
		memset(eeprom->data, 0xFF, sizeof(eeprom->data));
		eeprom->busy_until = now() + EEPROM_ERASE_ALL_BUSY;
		eeprom->state = EEPROM_WAIT_FOR_COMPLETION;
		break;
	default:
		/* (MAME stops the machine here: the ER5911 has no such command) */
		eeprom->state = EEPROM_IN_RESET;
		break;
	}
}

static void eeprom_event(int event)
{
	simpsons_eeprom *eeprom = &simpsons_board.eeprom;

	switch (eeprom->state)
	{
	case EEPROM_IN_RESET:
		if (event == CS_RISING)
			eeprom->state = EEPROM_WAIT_FOR_START_BIT;
		break;
	case EEPROM_WAIT_FOR_START_BIT:
		/* (a clock at the very moment CS goes up is not one) */
		if (event == CLK_RISING && eeprom->di && eeprom_ready() && now() > eeprom->cs_rose_at)
		{
			eeprom->command_address = eeprom->bits = 0;
			eeprom->state = EEPROM_WAIT_FOR_COMMAND;
		}
		else if (event == CS_FALLING)
			eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_WAIT_FOR_COMMAND:
		if (event == CLK_RISING)
		{
			eeprom->command_address = (eeprom->command_address << 1) | eeprom->di;
			if (++eeprom->bits == 2u + EEPROM_COMMAND_ADDRESS_BITS)
				eeprom_execute_command(eeprom);
		}
		else if (event == CS_FALLING)
			eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_READING_DATA:
		if (event == CLK_RISING)
		{
			/* the cell's bits from bit 31, then ones (one cell a command: no streaming) */
			if (eeprom->bits++ == 0)
				eeprom->shift = (uint32_t)eeprom->data[eeprom->address & (SIMPSONS_EEPROM_SIZE - 1u)] << 24;
			else
				eeprom->shift = (eeprom->shift << 1) | 1u;
		}
		else if (event == CS_FALLING)
			eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_WAIT_FOR_DATA:
		if (event == CLK_RISING)
		{
			eeprom->shift = (eeprom->shift << 1) | eeprom->di;
			if (++eeprom->bits == EEPROM_DATA_BITS)
			{
				if (eeprom->locked)
					eeprom->state = EEPROM_IN_RESET;
				else
				{
					/* (an address past the 128 cells wraps: MAME writes past its array there) */
					eeprom->data[eeprom->address & (SIMPSONS_EEPROM_SIZE - 1u)] = (uint8_t)eeprom->shift;
					eeprom->busy_until = now() + EEPROM_WRITE_BUSY;
					eeprom->state = EEPROM_WAIT_FOR_COMPLETION;
				}
			}
		}
		else if (event == CS_FALLING)
			eeprom->state = EEPROM_IN_RESET;
		break;
	case EEPROM_WAIT_FOR_COMPLETION:
		if (event == CS_FALLING)
			eeprom->state = EEPROM_IN_RESET;
		break;
	default:
		break;
	}
}

/* 1FC2's EEPROM lines, as MAME's EEPROMOUT port gives them: CS (bit 3), then CLK (bit 4), then DI (bit 7); a
   line that does not change does nothing */
static void eeprom_lines(uint8_t data)
{
	simpsons_eeprom *eeprom = &simpsons_board.eeprom;
	const bool cs = (data & 0x08) != 0, clk = (data & 0x10) != 0;

	if (cs != eeprom->cs)
	{
		eeprom->cs = cs;
		if (cs)
			eeprom->cs_rose_at = now();
		eeprom_event(cs ? CS_RISING : CS_FALLING);
	}
	if (clk != eeprom->clk)
	{
		eeprom->clk = clk;
		eeprom_event(clk ? CLK_RISING : CLK_FALLING);
	}
	eeprom->di = (data & 0x80) != 0;
}

/* 1F81: the test switch, DO (high but while a read shifts a 0 out) and READY, the other bits high */
static uint8_t test_port(void)
{
	const simpsons_eeprom *eeprom = &simpsons_board.eeprom;
	const bool data_out = eeprom->state != EEPROM_READING_DATA || (eeprom->shift & 0x80000000u) != 0;

	return (uint8_t)((simpsons_board.test & (uint8_t)~(SIMPSONS_TEST_EEPROM_DO | SIMPSONS_TEST_EEPROM_READY))
		| (data_out ? SIMPSONS_TEST_EEPROM_DO : 0) | (eeprom_ready() ? SIMPSONS_TEST_EEPROM_READY : 0));
}

/* ---------------------------------------------------------------------------------------------------------
   K052109
   --------------------------------------------------------------------------------------------------------- */

/* A byte of the K052109's RAM: the game's variables' (the spare RAM) are with the work RAM's */
static uint8_t *tile_ram_byte(uint32_t offset)
{
	if (offset - SIMPSONS_SPARE_RAM < SIMPSONS_SPARE_RAM_SIZE)
		return simpsons_work_ram_byte((uint16_t)offset);
	return &simpsons_board.tile_ram[offset];
}

void simpsons_tile_ram_copy(uint8_t *copy)
{
	for (uint32_t offset = 0; offset < SIMPSONS_TILE_RAM_SIZE; offset++)
		copy[offset] = *tile_ram_byte(offset);
}

static uint8_t k052109_read(uint32_t offset)
{
	if (!simpsons_board.read_char_rom)
		return *tile_ram_byte(offset);
	{
		/* the tile ROM through the RAM's window: 32 bytes a tile, the tile from the offset and the ROM subbank
		   register as the layers' tile callback takes them (code, color bits 0-5, bank) */
		const uint32_t color = simpsons_board.rom_subbank;
		const uint32_t bank = (uint32_t)(simpsons_board.char_rom_bank[(color & 0x0Cu) >> 2] >> 2)
			| (uint32_t)(simpsons_board.char_rom_bank_2[(color & 0x0Cu) >> 2] >> 2);
		const uint32_t code = ((offset & 0x1FFFu) >> 5) | ((color & 0x3Fu) << 8) | (bank << 14);

		return game_tiles[((code << 5) + (offset & 0x1Fu)) & (GAME_TILES_SIZE - 1u)];
	}
}

static void k052109_write(uint32_t offset, uint8_t data)
{
	*tile_ram_byte(offset) = data;
	if ((offset & 0x1FFFu) < 0x1800u)
		return;
	/* the registers that latch (the scroll and the others stay in the RAM, where the video reads them) */
	switch (offset)
	{
	case 0x1C00u:
		simpsons_board.address_map = data;
		break;
	case 0x1C80u:
		simpsons_board.scroll_control = data;
		break;
	case 0x1D00u:
		/* bit 2 enables the IRQ at VBLANK; clearing it takes the IRQ back */
		if (~data & simpsons_board.irq_control & 0x04u)
			simpsons_board.irq = false;
		simpsons_board.irq_control = data;
		break;
	case 0x1D80u:
		simpsons_board.char_rom_bank[0] = data & 0x0F;
		simpsons_board.char_rom_bank[1] = (data >> 4) & 0x0F;
		break;
	case 0x1E00u:
	case 0x3E00u:
		simpsons_board.rom_subbank = data;
		break;
	case 0x1E80u:
		simpsons_board.tile_flip = data & 0x07;
		break;
	case 0x1F00u:
		simpsons_board.char_rom_bank[2] = data & 0x0F;
		simpsons_board.char_rom_bank[3] = (data >> 4) & 0x0F;
		break;
	case 0x3D80u:
		simpsons_board.char_rom_bank_2[0] = data & 0x0F;
		simpsons_board.char_rom_bank_2[1] = (data >> 4) & 0x0F;
		break;
	case 0x3F00u:
		simpsons_board.char_rom_bank_2[2] = data & 0x0F;
		simpsons_board.char_rom_bank_2[3] = (data >> 4) & 0x0F;
		break;
	default:
		break;
	}
}

/* ---------------------------------------------------------------------------------------------------------
   The board
   --------------------------------------------------------------------------------------------------------- */

void simpsons_reset(void)
{
	uint32_t offset;
	int player;

	memset(&simpsons_board, 0, sizeof(simpsons_board));
	shadow_forget();
	/* the K052109's reset writes 0 to its registers 1C00-1F00 (all zero already) */
	for (offset = 0x1C00u; offset <= 0x1F00u; offset += 0x80u)
		k052109_write(offset, 0);
	memcpy(simpsons_board.eeprom.data, game_eeprom, SIMPSONS_EEPROM_SIZE);
	simpsons_board.eeprom.locked = true;
	simpsons_board.coins = 0xFF;
	simpsons_board.test = SIMPSONS_TEST_IDLE;
	for (player = 0; player < 4; player++)
		simpsons_board.players[player] = 0xFF;
}

void simpsons_set_lines(uint8_t data)
{
	const uint8_t bank = data & 0x3F;

	if (!simpsons_shadow_pending || bank == simpsons_board.bank)
	{
		simpsons_board.bank = bank;
		return;
	}
	/* (what the program wrote goes back before the window changes, and the copies of it show the new bank) */
	settle();
	simpsons_board.bank = bank;
	shadow_refresh(0x6000u, 0x8000u);
}

int32_t simpsons_program_offset(uint16_t address)
{
	if (address >= 0x8000u)
		return (int32_t)(GAME_PROGRAM_SIZE - 0x8000u + (address - 0x8000u));
	if (address >= 0x6000u)
		return (int32_t)((uint32_t)simpsons_board.bank * 0x2000u + (address - 0x6000u));
	return -1;
}

/* 1FC8-1FC9: the sprite ROM, at the address registers 6, 7 and 4 give, while OBJCHA is on */
static uint8_t sprite_rom_read(uint16_t address)
{
	const uint8_t *registers = simpsons_board.sprite_registers;

	if (!simpsons_board.read_sprite_rom)
		return 0;
	return game_sprites[(((uint32_t)registers[6] << 17) | ((uint32_t)registers[7] << 9) | ((uint32_t)registers[4] << 1)
		| ((address & 1u) ^ 1u)) & (GAME_SPRITES_SIZE - 1u)];
}

/* A read of the program that the assets do not give (code): the game stops, saying where */
static void program_not_given(int32_t place, uint16_t address)
{
	fprintf(stderr, "The game read %06X (%04X, bank %02X) in frame %llu: code, which its assets do not give\n",
		(unsigned)place, address, simpsons_board.bank, (unsigned long long)simpsons_board.frame);
	exit(4);
}

/* ---- a structure reached through a pointer outside the work RAM ---- */
/* The decompiled program holds C pointers to records (game/support.h); where one's address is not in the work RAM the
   053248 still goes there, through the bus (a palette job in the RAM at 3000-3FFF, a sprite's entry; a null pointer:
   the K052109's RAM at 0000). The pointer is into a copy of the whole address space, laid out as the work RAM is
   (shadow_bytes), so it and the address are a matter of arithmetic: the same address always gives the same pointer,
   records that overlap share their bytes, there is no set of copies to run out of, and a value that is turned into a
   pointer only to be handed on gives its address back.

   The bytes of the copy that a record was made over are live (shadow_runs) until the frame's end: the program waits
   for its frames only in the boot and in its main loop, which keep no record's pointer across the wait, and naming an
   address again takes its bytes again. Their values come from the board without the effects of reading it (bus_peek:
   a port reads 0, and so does the program's code, which the assets do not give; making a pointer never stops the
   game). What the program changed in them (shadow_bytes against shadow_found) goes back through the bus before the
   board is reached again (the next read or write, the frame's end); what the bus writes shows in them, and so does a
   change of what an address maps to (the video bank, the K052109's window on the tile ROM, the program bank). A
   record that overlaps the work RAM (it starts or ends out of it) has its bytes taken from the work RAM again at each
   of those points: a write through the work RAM itself does not show in it before one, and is lost if the program
   wrote the same byte through that record first (no record of the game is known to be there) */

#define SHADOW_MAX    0x100u
#define SHADOW_SPAN   (0x10000u + SHADOW_MAX)    /* the addresses, and on past FFFF for a record that wraps there */
/* The stretches of live bytes apart from each other (those that touch are one), far more than a frame's records
   make: past that the two nearest become one, the bytes between them live too, which changes nothing but the time */
#define SHADOW_RUNS   256u
#define IO_PORTS_FIRST 0x1F80u    /* the ports, whose reads do things (1FC4 interrupts the Z80, 1FCA the watchdog) */
#define IO_PORTS_END   0x2000u

/* A position is an address, or one past FFFF of the same byte; its place in the copy runs the way the work RAM's
   does. shadow_found has what the board had where shadow_bytes was last in step with it */
static SIMPSONS_ALIGN4 uint8_t shadow_bytes[SHADOW_SPAN];
static uint8_t shadow_found[SHADOW_SPAN];
static struct
{
	uint32_t first, end;    /* positions, the runs in order */
} shadow_runs[SHADOW_RUNS + 1u];    /* (one more, until the nearest two are joined) */
static uint32_t shadow_run_count;
static bool settling;
bool simpsons_shadow_pending;    /* some bytes are live */

static void bus_write(uint16_t address, uint8_t data);

/* Where the positions 'first' up to 'end' are in the copy */
static inline uint32_t shadow_index(uint32_t first, uint32_t end)
{
#if SIMPSONS_BIG_ENDIAN
	(void)end;
	return first;
#else
	(void)first;
	return SHADOW_SPAN - end;
#endif
}

/* What a read of 'address' would give, with none of a read's effects: the ports, and the code the assets do not
   give, read 0 */
static uint8_t bus_peek(uint16_t address)
{
	if (address >= 0x6000u)
	{
		const int32_t place = simpsons_program_offset(address);
		const uint8_t *byte;

		if (!simpsons_board.program_at)
			return game_program[place];
		byte = simpsons_board.program_at((uint32_t)place);
		return byte ? *byte : 0u;
	}
	if (address >= 0x4000u)
		return *simpsons_work_ram_byte(address);
	if (address >= 0x2000u)
	{
		if (simpsons_board.video_bank & 0x02u)
			return address < 0x3000u ? simpsons_board.sprite_ram[address - 0x2000u]
				: simpsons_board.extra_ram[address - 0x3000u];
		return k052109_read(address);
	}
	if (address < 0x1000u && (simpsons_board.video_bank & 0x01u))
		return simpsons_board.palette[address];
	if (address >= IO_PORTS_FIRST)
		return 0;
	return k052109_read(address);
}

/* The copy's byte at a position, from the board */
static void shadow_load(uint32_t position)
{
	const uint32_t index = shadow_index(position, position + 1u);

	shadow_bytes[index] = shadow_found[index] = bus_peek((uint16_t)position);
}

/* A byte the bus wrote: the copy takes what the board has there now */
static void shadow_written(uint16_t address)
{
	shadow_load(address);
	if (address < SHADOW_MAX)
	{
		/* (its other place, unless the program has a write of its own waiting there) */
		const uint32_t index = shadow_index(0x10000u + address, 0x10001u + address);

		if (shadow_bytes[index] == shadow_found[index])
			shadow_load(0x10000u + address);
	}
}

/* The live bytes at the addresses 'from' up to 'to', from the board again (with nothing waiting to go back) */
static void shadow_refresh(uint32_t from, uint32_t to)
{
	for (uint32_t run = 0; run < shadow_run_count; run++)
		/* (at their own positions, and at those past FFFF) */
		for (uint32_t page = 0; page <= 0x10000u; page += 0x10000u)
		{
			const uint32_t first = shadow_runs[run].first > page + from ? shadow_runs[run].first : page + from;
			const uint32_t end = shadow_runs[run].end < page + to ? shadow_runs[run].end : page + to;

			for (uint32_t position = first; position < end; position++)
				shadow_load(position);
		}
}

/* What the bus's registers make 0000-3FFF show: the palette's and the sprite RAM's views, the tile ROM's window */
static uint64_t window_state(void)
{
	const simpsons_machine *board = &simpsons_board;
	uint64_t state = (uint64_t)board->video_bank | (uint64_t)board->read_char_rom << 2
		| (uint64_t)board->rom_subbank << 3;

	for (int bank = 0; bank < 4; bank++)
		state |= (uint64_t)board->char_rom_bank[bank] << (11 + 4 * bank)
			| (uint64_t)board->char_rom_bank_2[bank] << (27 + 4 * bank);
	return state;
}

/* What the program changed in the live bytes, back through the bus, in the order of the addresses */
static void settle(void)
{
	uint64_t windows;

	if (!simpsons_shadow_pending || settling)
		return;
	settling = true;
	windows = window_state();
	for (uint32_t run = 0; run < shadow_run_count; run++)
	{
		const uint32_t first = shadow_runs[run].first, end = shadow_runs[run].end;
		const uint32_t start = shadow_index(first, end);

		if (!memcmp(&shadow_bytes[start], &shadow_found[start], end - first))
			continue;
		for (uint32_t position = first; position < end; position++)
		{
			const uint32_t index = shadow_index(position, position + 1u);
			const uint16_t address = (uint16_t)position;
			const uint8_t data = shadow_bytes[index];

			if (data == shadow_found[index])
				continue;
			if (address >= IO_PORTS_FIRST && address < IO_PORTS_END)
			{
				fprintf(stderr, "The program wrote %02X through a pointer to the board's port %04X in frame %llu\n",
					data, address, (unsigned long long)simpsons_board.frame);
				exit(4);
			}
			shadow_found[index] = data;
			bus_write(address, data);
			shadow_written(address);
		}
	}
	/* (the work RAM and the spare RAM under a record that overlaps one change without the bus) */
	for (uint32_t run = 0; run < shadow_run_count; run++)
	{
		const uint32_t first = shadow_runs[run].first, end = shadow_runs[run].end;

		for (uint32_t position = first < SIMPSONS_WORK_RAM ? SIMPSONS_WORK_RAM : first;
				position < end && position < SIMPSONS_WORK_RAM + SIMPSONS_WORK_RAM_SIZE; position++)
			shadow_load(position);
		for (uint32_t position = first < SIMPSONS_SPARE_RAM ? SIMPSONS_SPARE_RAM : first;
				position < end && position < SIMPSONS_SPARE_RAM + SIMPSONS_SPARE_RAM_SIZE; position++)
			shadow_load(position);
	}
	if (window_state() != windows)
		shadow_refresh(0x0000u, 0x4000u);
	settling = false;
}

/* One run less: the two with the fewest bytes between them become one, those bytes taken from the board */
static void shadow_join_nearest(void)
{
	uint32_t nearest = 0;

	for (uint32_t run = 1; run + 1u < shadow_run_count; run++)
		if (shadow_runs[run + 1u].first - shadow_runs[run].end
				< shadow_runs[nearest + 1u].first - shadow_runs[nearest].end)
			nearest = run;
	for (uint32_t position = shadow_runs[nearest].end; position < shadow_runs[nearest + 1u].first; position++)
		shadow_load(position);
	shadow_runs[nearest].end = shadow_runs[nearest + 1u].end;
	shadow_run_count--;
	memmove(&shadow_runs[nearest + 1u], &shadow_runs[nearest + 2u],
		(shadow_run_count - nearest - 1u) * sizeof(shadow_runs[0]));
}

/* The positions 'first' up to 'end' are live from here on: one run with those they overlap or touch (with nothing
   waiting to go back) */
static void shadow_track(uint32_t first, uint32_t end)
{
	uint32_t at = 0, past;

	while (at < shadow_run_count && shadow_runs[at].end < first)
		at++;
	for (past = at; past < shadow_run_count && shadow_runs[past].first <= end; past++)
	{
		if (shadow_runs[past].first < first)
			first = shadow_runs[past].first;
		if (shadow_runs[past].end > end)
			end = shadow_runs[past].end;
	}
	memmove(&shadow_runs[at + 1u], &shadow_runs[past], (shadow_run_count - past) * sizeof(shadow_runs[0]));
	shadow_run_count = shadow_run_count + 1u - (past - at);
	shadow_runs[at].first = first;
	shadow_runs[at].end = end;
	if (shadow_run_count > SHADOW_RUNS)
		shadow_join_nearest();
}

/* No pointer is left: the board's reset */
static void shadow_forget(void)
{
	memset(shadow_bytes, 0, sizeof(shadow_bytes));
	memset(shadow_found, 0, sizeof(shadow_found));
	shadow_run_count = 0;
	simpsons_shadow_pending = false;
}

/* The frame's end: what the program wrote goes back, and no byte is live until a record is made again (the pointers
   stay good: their places in the copy do not move) */
void simpsons_settle_shadow(void)
{
	settle();
	shadow_run_count = 0;
	simpsons_shadow_pending = false;
}

void *simpsons_shadow_at(uint16_t address, uint32_t size)
{
	const uint32_t end = address + size;

	if (size > SHADOW_MAX)
	{
		fprintf(stderr, "The program reached a structure of %u bytes at %04X in frame %llu, out of the work RAM\n",
			(unsigned)size, address, (unsigned long long)simpsons_board.frame);
		exit(4);
	}
	settle();
	shadow_track(address, end);
	for (uint32_t position = address; position < end; position++)
		shadow_load(position);
	simpsons_shadow_pending = true;
	return &shadow_bytes[shadow_index(address, end)];
}

uint16_t simpsons_shadow_address_of(const void *pointer, uint32_t size)
{
	const uintptr_t at = (uintptr_t)pointer - (uintptr_t)&shadow_bytes[0];

	if (!pointer)
		return 0;
	if (size <= SHADOW_SPAN && at <= (uintptr_t)(SHADOW_SPAN - size))
#if SIMPSONS_BIG_ENDIAN
		return (uint16_t)at;
#else
		return (uint16_t)(SHADOW_SPAN - size - (uint32_t)at);
#endif
	fprintf(stderr, "The program took the address of %u bytes that are not the board's, in frame %llu\n",
		(unsigned)size, (unsigned long long)simpsons_board.frame);
	exit(4);
}

uint8_t simpsons_read(uint16_t address)
{
	if (simpsons_shadow_pending)
		settle();
	if (address >= 0x6000u)
	{
		const int32_t place = simpsons_program_offset(address);
		const uint8_t *byte;

		if (!simpsons_board.program_at)
			return game_program[place];
		if ((byte = simpsons_board.program_at((uint32_t)place)) == NULL)
			program_not_given(place, address);
		return *byte;
	}
	if (address >= 0x4000u)
		return *simpsons_work_ram_byte(address);
	if (address >= 0x2000u)
	{
		if (simpsons_board.video_bank & 0x02u)
			return address < 0x3000u ? simpsons_board.sprite_ram[address - 0x2000u]
				: simpsons_board.extra_ram[address - 0x3000u];
		return k052109_read(address);
	}
	if (address < 0x1000u && (simpsons_board.video_bank & 0x01u))
		return simpsons_board.palette[address];
	switch (address)
	{
	case 0x1F80u: return simpsons_board.coins;
	case 0x1F81u:
		if (simpsons_board.frame_timing)
			simpsons_board.cycles += SIMPSONS_POLL_CYCLES;
		return test_port();
	case 0x1F90u: case 0x1F91u: case 0x1F92u: case 0x1F93u: return simpsons_board.players[address - 0x1F90u];
	case 0x1FC4u:
		/* the Z80's IRQ, held until it takes it */
		simpsons_board.sound_irqs++;
		if (simpsons_board.sound_sync)
			simpsons_board.sound_sync();
		if (simpsons_board.sound_irq)
			simpsons_board.sound_irq();
		return 0;
	case 0x1FC6u: case 0x1FC7u:
		if (simpsons_board.frame_timing)
			simpsons_board.cycles += SIMPSONS_SOUND_POLL_CYCLES;
		if (simpsons_board.sound_sync)
			simpsons_board.sound_sync();
		return simpsons_board.sound_ports[2u + (address & 1u)];
	case 0x1FC8u: case 0x1FC9u: return sprite_rom_read(address);
	case 0x1FCAu:
		simpsons_board.watchdog_resets++;
		return 0;
	default:
		return k052109_read(address);
	}
}

/* 1FC0: the coin counters, the tile ROM's window (bit 3), the sprite ROM's (bit 5 low) */
static void control_write(uint8_t data)
{
	int counter;

	for (counter = 0; counter < 2; counter++)
		if ((data >> counter) & 1u && !((simpsons_board.control >> counter) & 1u))
			simpsons_board.coin_counters[counter]++;
	simpsons_board.read_char_rom = (data & 0x08u) != 0;
	simpsons_board.read_sprite_rom = (data & 0x20u) == 0;
	simpsons_board.control = data;
}

/* 1FC2: the EEPROM's lines, the palette's and the sprite RAM's views (bits 0-1), the FIRQ's enable (bit 2);
   FF does nothing */
static void eeprom_write(uint8_t data)
{
	if (data == 0xFFu)
		return;
	simpsons_board.eeprom_out = data;
	eeprom_lines(data);
	simpsons_board.video_bank = data & 0x03u;
	simpsons_board.firq_enabled = (data & 0x04u) != 0;
	if (!simpsons_board.firq_enabled)
		simpsons_board.firq = false;
}

void simpsons_write(uint16_t address, uint8_t data)
{
	if (simpsons_shadow_pending)
	{
		uint64_t windows;

		settle();
		windows = window_state();
		bus_write(address, data);
		shadow_written(address);
		if (window_state() != windows)
			shadow_refresh(0x0000u, 0x4000u);
		return;
	}
	bus_write(address, data);
}

static void bus_write(uint16_t address, uint8_t data)
{
	if (simpsons_board.write_watch)
		simpsons_board.write_watch(address, data);
	if (address >= 0x6000u)
	{
		simpsons_board.unmapped_writes++;
		return;
	}
	if (address >= 0x4000u)
	{
		*simpsons_work_ram_byte(address) = data;
		return;
	}
	if (address >= 0x2000u)
	{
		if (!(simpsons_board.video_bank & 0x02u))
			k052109_write(address, data);
		else if (address < 0x3000u)
			simpsons_board.sprite_ram[address - 0x2000u] = data;
		else
			simpsons_board.extra_ram[address - 0x3000u] = data;
		return;
	}
	if (address < 0x1000u && (simpsons_board.video_bank & 0x01u))
	{
		simpsons_board.palette[address] = data;
		return;
	}
	if (address >= 0x1FA0u && address <= 0x1FA7u)
	{
		simpsons_board.sprite_registers[address - 0x1FA0u] = data;
		return;
	}
	if (address >= 0x1FB0u && address <= 0x1FBFu)
	{
		simpsons_board.priority[address & 0x0Fu] = data & 0x3Fu;
		return;
	}
	switch (address)
	{
	case 0x1FC0u:
		control_write(data);
		return;
	case 0x1FC2u:
		/* (frame timing: the EEPROM's lines take time, which the ER5911's start bit needs after CS goes up) */
		if (simpsons_board.frame_timing)
			simpsons_board.cycles += SIMPSONS_POLL_CYCLES;
		eeprom_write(data);
		return;
	case 0x1FC6u: case 0x1FC7u:
		if (simpsons_board.sound_sync)
			simpsons_board.sound_sync();
		simpsons_board.sound_ports[address & 1u] = data;
		return;
	default:
		k052109_write(address, data);
		return;
	}
}

/* The sprite DMA: each of the 256 sprites the program shows (the first word's bit 15, a priority other than 0)
   to the K053247's RAM, one after another; then the first word of the rest cleared */
static void object_dma(void)
{
	const uint8_t *source = simpsons_board.sprite_ram;
	uint8_t *target = simpsons_board.object_ram;
	int sprite, inactive = 256;

	for (sprite = 0; sprite < 256; sprite++, source += 16)
		if ((source[0] & 0x80u) && source[1])
		{
			memcpy(target, source, 16);
			target += 16;
			inactive--;
		}
	for (; inactive; inactive--, target += 16)
		target[0] = target[1] = 0;
}

void simpsons_vblank_start(void)
{
	simpsons_board.frame++;
	if (simpsons_board.irq_control & 0x04u)
		simpsons_board.irq = true;
	if (simpsons_board.sprite_registers[5] & 0x10u)
	{
		object_dma();
		simpsons_board.dma_start_at = simpsons_board.cycles + SIMPSONS_DMA_START_CYCLES;
		simpsons_board.dma_end_at = simpsons_board.cycles + SIMPSONS_DMA_END_CYCLES;
	}
}

void simpsons_dma_start(void)
{
	simpsons_board.dma_start_at = 0;
	if (simpsons_board.firq_enabled)
		simpsons_board.firq = true;
}

void simpsons_dma_end(void)
{
	simpsons_board.dma_end_at = 0;
	simpsons_board.firq = false;
}

void simpsons_frame_vblank(bool irq_masked)
{
	const uint64_t vblank = simpsons_board.frame * SIMPSONS_FRAME_CYCLES
		+ (uint64_t)SIMPSONS_VBLANK_START * SIMPSONS_LINE_CYCLES;

	if (simpsons_board.cycles < vblank)
		simpsons_board.cycles = vblank;
	simpsons_board.firq = simpsons_board.firq_due = false;
	simpsons_vblank_start();
	if (simpsons_board.dma_start_at)
	{
		simpsons_board.dma_start_at = simpsons_board.dma_end_at = 0;
		if (simpsons_board.irq && !irq_masked)
			simpsons_board.firq_due = true;
		else
			simpsons_board.firq = simpsons_board.firq_enabled;
	}
}

void simpsons_firq_point(void)
{
	if (!simpsons_board.firq_due)
		return;
	simpsons_board.firq_due = false;
	simpsons_board.firq = simpsons_board.firq_enabled;
}

static uint64_t hash_bytes(const void *data, size_t size, uint64_t hash)
{
	const uint8_t *bytes = (const uint8_t *)data;
	size_t index;

	for (index = 0; index < size; index++)
		hash = (hash ^ bytes[index]) * 0x100000001b3ull;
	return hash;
}

uint64_t simpsons_state_hash(void)
{
	const simpsons_machine *board = &simpsons_board;
	const uint8_t registers[] = {
		board->char_rom_bank[0], board->char_rom_bank[1], board->char_rom_bank[2], board->char_rom_bank[3],
		board->char_rom_bank_2[0], board->char_rom_bank_2[1], board->char_rom_bank_2[2], board->char_rom_bank_2[3],
		board->rom_subbank, board->irq_control, board->scroll_control, board->address_map, board->tile_flip,
		board->read_char_rom, board->read_sprite_rom, board->bank, board->video_bank, board->firq_enabled,
		board->control, board->eeprom_out, board->sound_ports[0], board->sound_ports[1], board->sound_ports[2],
		board->sound_ports[3]
	};
	uint64_t hash = 0xcbf29ce484222325ull;
	uint32_t address;

	/* (the work RAM in the order of its addresses, its stack left out) */
	for (address = SIMPSONS_WORK_RAM; address < SIMPSONS_WORK_RAM + SIMPSONS_WORK_RAM_SIZE; address++)
		if (address < SIMPSONS_STACK_LOW || address >= SIMPSONS_STACK_TOP)
			hash = (hash ^ *simpsons_work_ram_byte((uint16_t)address)) * 0x100000001b3ull;
	hash = hash_bytes(board->extra_ram, sizeof(board->extra_ram), hash);
	hash = hash_bytes(board->palette, sizeof(board->palette), hash);
	for (address = 0; address < SIMPSONS_TILE_RAM_SIZE; address++)
		hash = (hash ^ *tile_ram_byte(address)) * 0x100000001b3ull;
	hash = hash_bytes(board->sprite_ram, sizeof(board->sprite_ram), hash);
	hash = hash_bytes(board->object_ram, sizeof(board->object_ram), hash);
	hash = hash_bytes(board->sprite_registers, sizeof(board->sprite_registers), hash);
	hash = hash_bytes(board->priority, sizeof(board->priority), hash);
	hash = hash_bytes(board->eeprom.data, sizeof(board->eeprom.data), hash);
	return hash_bytes(registers, sizeof(registers), hash);
}
