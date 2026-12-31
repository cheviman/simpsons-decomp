# Name:        CMakeLists.txt
# Description: build of The Simpsons: the game (from its assets, in a window or headless) and its development tools
# Version:     0.1.0
# Created:     05-11-2026
# Modified:    30-12-2026
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(simpsons C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SIMPSONS_BIN_DIR), whatever the generator or configuration
set(SIMPSONS_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SIMPSONS_BIN_DIR})
endforeach()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# The game's executables nest their calls as the program's do (a jump to another function is a call that returns,
# and the translated code's locals are many): their main thread gets a stack of 64 MB, which on Windows the
# executable sets at link time: /STACK for MSVC and clang-cl, through the compiler's driver for Clang aimed at MSVC's
# runtime, --stack for MinGW's GCC and Clang (ld, lld). On Linux and macOS the main thread's stack is the system's,
# not the executable's: the limit the game is started under (`ulimit -s`, 8 MB by default on most systems; macOS's
# linker can also write one into the executable, -stack_size), and nothing here asks for one. The game has been run
# with 64 MB only.
function(simpsons_game_stack target)
	if(MSVC)
		target_link_options(${target} PRIVATE /STACK:67108864)
	elseif(WIN32 AND CMAKE_C_SIMULATE_ID STREQUAL "MSVC")
		target_link_options(${target} PRIVATE LINKER:/STACK:67108864)
	elseif(WIN32)
		target_link_options(${target} PRIVATE LINKER:--stack,67108864)
	endif()
endfunction()

# ---- what the game and the tools share ----

# The regions of the ROM set (game/data.h) and the program's data by their places (simpsons/data_places.h), for the
# reference and the tools: the game links with none
add_library(simpsons_data STATIC EXCLUDE_FROM_ALL runtime/src/game_data.c runtime/src/data_places.c)
target_include_directories(simpsons_data PUBLIC runtime/include)

# zlib's inflate (the ROM set's .zip, the assets' PNG files)
add_library(simpsons_inflate STATIC runtime/src/inflate.c)
target_include_directories(simpsons_inflate PUBLIC runtime/src)

# The game's tiles and sprites' cells, by the sheets of the assets (runtime/src/pictures.c, game/pictures.h)
add_library(simpsons_pictures STATIC runtime/src/pictures.c)
target_include_directories(simpsons_pictures PUBLIC runtime/include)

# The game's assets (runtime/src/assets.c, png.c, game/assets.h), each file as it is; and, for the tools, the ROM set's
# bytes back from the files tools/extract_assets.py writes (kref --assets-check)
add_library(simpsons_assets STATIC runtime/src/assets.c runtime/src/png.c runtime/src/music.c)
target_include_directories(simpsons_assets PUBLIC runtime/include)
target_link_libraries(simpsons_assets PUBLIC simpsons_pictures simpsons_inflate)

# The game's screen (runtime/src/screen.c, game/screen.h, docs/native_video.md): its three layers of tiles, its sprites and
# its colours into a picture, the arcade's pixel for pixel (kref --video-check)
add_library(simpsons_screen STATIC runtime/src/screen.c)
target_link_libraries(simpsons_screen PUBLIC simpsons_pictures)

# The hash of the state a frame leaves (game/state.h): the game's and the reference's are made by the same function
add_library(simpsons_state STATIC runtime/src/state.c)
target_include_directories(simpsons_state PUBLIC runtime/include)

# The controls' scripts (simpsons/script.h), over the controls and the memory of whoever runs one
add_library(simpsons_script STATIC runtime/src/script.c)
target_include_directories(simpsons_script PUBLIC runtime/include)

# The game's sound (game/native_sound.h, docs/native_sound.md): the arcade's sound program, decompiled (src/sound,
# tools/decompile_sound.py), over a layer of the game's own (sound/layer.h) that plays what it asks for: a synthesizer of
# four operators and a sampler of the assets' samples, in integers. sound_program.c is what the program stands on,
# sound_schedule.c when its passes come, and game_sound.c takes the game's requests to it. No sound chip and no Z80: those
# are the reference tools', below (tools/check_native_sound.py compares the two with no compiler). self_test.c is what the
# game has its own of (runtime/sound_replaced.txt): it is there to be read
file(GLOB SIMPSONS_SOUND_PROGRAM CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/sound/*.c)
list(FILTER SIMPSONS_SOUND_PROGRAM EXCLUDE REGEX "/self_test\\.c$")
add_library(simpsons_native_sound STATIC runtime/src/native_sound.c runtime/src/sound_program.c
	runtime/src/sound_schedule.c runtime/src/sound_synth.c runtime/src/sound_sampler.c runtime/src/game_sound.c
	${SIMPSONS_SOUND_PROGRAM})
target_include_directories(simpsons_native_sound PUBLIC runtime/include runtime/src PRIVATE src/sound)
target_link_libraries(simpsons_native_sound PUBLIC simpsons_assets)
if(MSVC)
	target_compile_options(simpsons_native_sound PRIVATE /wd4102 /wd4244)
else()
	target_compile_options(simpsons_native_sound PRIVATE -fno-strict-aliasing)
endif()

# ---- the board's model: for the tools that run the original program, never for the game ----

# The board as the original program sees it (memory map, banks, interrupts, the EEPROM), and its video's state said in the
# game's screen's terms (board_video.c). Built only for what links it: kref, the translation scaffold
add_library(simpsons_board_model STATIC EXCLUDE_FROM_ALL runtime/src/machine.c runtime/src/board_video.c)
target_link_libraries(simpsons_board_model PUBLIC simpsons_screen simpsons_state simpsons_data)

# The reader of the player's ROM set
add_library(simpsons_rom_set STATIC EXCLUDE_FROM_ALL runtime/src/rom_set.c)
target_link_libraries(simpsons_rom_set PUBLIC simpsons_data simpsons_inflate)

find_package(Python3 COMPONENTS Interpreter)

# The reference tools: the original program on MAME's cores (tools/core/konami/reference): Konami's CPU, its
# disassembler's oracle and kref on the board model; the video and the sound board follow
option(SIMPSONS_REFERENCE_TOOLS "Build the MAME-based reference tools" ON)
if(SIMPSONS_REFERENCE_TOOLS)
	if(NOT Python3_FOUND)
		message(FATAL_ERROR "The reference tools need Python 3 (MAME's Konami CPU core is written by m6809make.py)")
	endif()
	# The arcade's sound board emulated, for these tools only (the game has simpsons_native_sound): the chips
	# (runtime/src/ym2151.c, k053260.c: the samples MAME's make, kref --sound-check) with the board's memory as the Z80
	# sees it (sound.c), and the Z80 sound program with the chips' registers and the Z80's time in it, on its timing
	# model and those chips (sound_cpu.c, sound_board.c, simpsons/sound_board.h): the samples and the RAM MAME's board
	# makes under the same timing model (kref --sound-timing --sound-board-check, tools/check_sound_board.py). It is the
	# same program as the game's src/sound, written from the player's ROM set by the same generator:
	#   python tools/decompile_sound.py --timed --out build/sound_timed
	add_library(simpsons_sound_chips STATIC runtime/src/ym2151.c runtime/src/k053260.c runtime/src/sound.c)
	target_link_libraries(simpsons_sound_chips PUBLIC simpsons_board_model)
	set(SIMPSONS_SOUND_TIMED_DIR ${CMAKE_SOURCE_DIR}/build/sound_timed CACHE PATH
		"The sound program with the chips' registers and the Z80's time (tools/decompile_sound.py --timed)")
	file(GLOB SIMPSONS_SOUND_TIMED CONFIGURE_DEPENDS ${SIMPSONS_SOUND_TIMED_DIR}/*.c)
	if(SIMPSONS_SOUND_TIMED)
		add_library(simpsons_sound STATIC runtime/src/sound_cpu.c runtime/src/sound_board.c ${SIMPSONS_SOUND_TIMED})
		target_include_directories(simpsons_sound PUBLIC runtime/include PRIVATE runtime/src ${SIMPSONS_SOUND_TIMED_DIR})
		target_link_libraries(simpsons_sound PUBLIC simpsons_sound_chips simpsons_board_model)
		if(MSVC)
			target_compile_options(simpsons_sound PRIVATE /wd4102 /wd4244)
		endif()
		set(K_GAME_SOUND simpsons_sound)
	else()
		message(STATUS "No C of the sound program in ${SIMPSONS_SOUND_TIMED_DIR} "
			"(tools/decompile_sound.py --timed --out ${SIMPSONS_SOUND_TIMED_DIR}): no sound board in kref")
	endif()
	set(K_CPU 053248)
	set(K_GAME_RUNTIME simpsons_rom_set simpsons_script simpsons_sound_chips simpsons_board_model simpsons_assets)
	include(${CMAKE_SOURCE_DIR}/tools/core/konami/reference/reference.cmake)
	# the reference's sound board runs our own chips beside MAME's (kref --sound-check), wherever it goes
	target_link_libraries(ksound_053260_reference PUBLIC simpsons_sound_chips)
	# the translated program's helpers on all their inputs (tools/core/konami/reference/compare_konami_ops.py)
	add_executable(konami_ops_check tools/core/konami/reference/konami_ops_check.c runtime/src/konami_ops.c)
	target_include_directories(konami_ops_check PRIVATE runtime/include)
endif()

# The game: the decompiled program (src/, tools/decompile.py; SIMPSONS_DECOMPILED_DIR picks another copy) on its runtime:
# its memory (memory.c), its screen, its controls and its settings (cabinet.c), its frames (game_program.c), its data by
# name, from the assets (program_data.c), and the game's own in place of the few functions that only served the arcade's board
# (native_calls.c); and runtime/src/game.c, what the ports run (game/game.h). It opens no ROM, and it links with no model
# of the board: none of runtime/include/simpsons but the ports' controls' scripts. simpsons_game_headless runs it with no
# screen or sound (check_scenarios.py compares it with kref), simpsons in a window
set(SIMPSONS_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB_RECURSE SIMPSONS_DECOMPILED CONFIGURE_DEPENDS ${SIMPSONS_DECOMPILED_DIR}/*.c)
list(FILTER SIMPSONS_DECOMPILED EXCLUDE REGEX "/sound/[^/]*\\.c$")    # (the sound program's: simpsons_native_sound)
list(FILTER SIMPSONS_DECOMPILED EXCLUDE REGEX "/board/[^/]*\\.c$")    # (what only served the board, kept to be read: native_calls.c has the game's)
if(SIMPSONS_DECOMPILED)
	add_library(simpsons_game_decompiled STATIC runtime/src/game.c runtime/src/game_program.c runtime/src/cabinet.c
		runtime/src/program_data.c runtime/src/past_data.c runtime/src/data_numbers.c runtime/src/memory.c runtime/src/projection.c runtime/src/native_calls.c runtime/src/konami_ops.c ${SIMPSONS_DECOMPILED})
	target_include_directories(simpsons_game_decompiled PUBLIC runtime/include PRIVATE runtime/src ${SIMPSONS_DECOMPILED_DIR})
	target_link_libraries(simpsons_game_decompiled PUBLIC simpsons_screen simpsons_state simpsons_native_sound
		simpsons_assets)
	if(MSVC)
		target_compile_options(simpsons_game_decompiled PRIVATE /bigobj /wd4244 /wd4146 /wd4102)
	else()
		target_compile_options(simpsons_game_decompiled PRIVATE -fno-strict-aliasing)
	endif()
	add_executable(simpsons_game_headless ports/headless/main.c)
	target_link_libraries(simpsons_game_headless PRIVATE simpsons_game_decompiled simpsons_script)
	# (the decompiled calls nest as the program's do; a jump to another function is a call that returns)
	simpsons_game_stack(simpsons_game_headless)
	set(SIMPSONS_WINDOW_PROGRAM simpsons_game_decompiled)
else()
	message(STATUS "No decompiled program in src/ (tools/decompile.py): no simpsons_game_headless")
endif()

# The translation scaffold: the 053248 program translated to C an instruction at a time (tools/recompile.py writes
# build/generated, from the player's ROM: never part of the repository) with the board's own code in place of its ROM
# test, on the board's model with frame timing, the game's own screen and sound, from its assets
# (runtime/src/scaffold_game.c: game/game.h over the board, for the same ports). simpsons_headless runs it with no screen
# or sound (check_scenarios.py --translated compares it with kref); simpsons, in a window, only where src/ has no game.
# Neither opens the ROM set (tools/rom_in_executables.py: they hold none of it)
file(GLOB SIMPSONS_GENERATED CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/build/generated/*.c)
if(SIMPSONS_GENERATED)
	add_library(simpsons_program STATIC runtime/src/konami_cpu.c runtime/src/konami_ops.c runtime/src/board_code.c
		${SIMPSONS_GENERATED})
	target_include_directories(simpsons_program PUBLIC runtime/include PRIVATE ${CMAKE_SOURCE_DIR}/build/generated)
	target_link_libraries(simpsons_program PUBLIC simpsons_board_model)
	add_library(simpsons_game STATIC runtime/src/scaffold_game.c runtime/src/scaffold_sound.c)
	target_link_libraries(simpsons_game PUBLIC simpsons_program simpsons_board_model simpsons_native_sound
		simpsons_assets)
	add_executable(simpsons_headless ports/headless/main.c)
	target_link_libraries(simpsons_headless PRIVATE simpsons_game simpsons_script)
	if(MSVC)
		target_compile_options(simpsons_program PRIVATE /bigobj /wd4102 /wd4244)
	endif()
	# (the translated calls nest as the program's do, and the code's locals are many)
	simpsons_game_stack(simpsons_headless)
	if(NOT SIMPSONS_WINDOW_PROGRAM)
		set(SIMPSONS_WINDOW_PROGRAM simpsons_game)
	endif()
else()
	message(STATUS "No generated program in build/generated (tools/recompile.py): no game")
endif()

# The game in a window (ports/sdl2): the decompiled program where src/ has it (SIMPSONS_WINDOW_PROGRAM), else the
# translation scaffold; SDL2 from the system, or on Windows the development package unpacked in
# build/downloads/sdl2, its library beside the executable
if(SIMPSONS_WINDOW_PROGRAM)
	set(SIMPSONS_SDL2_UNPACKED "")
	if(WIN32)
		file(GLOB SIMPSONS_SDL2_UNPACKED ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/cmake)
	endif()
	find_package(SDL2 CONFIG QUIET HINTS ${SIMPSONS_SDL2_UNPACKED})
	if(SDL2_FOUND)
		set(SIMPSONS_SDL2 SDL2::SDL2)
		if(TARGET SDL2::SDL2main)    # (first: it calls SDL2, and GNU's linker reads the libraries in their order)
			list(PREPEND SIMPSONS_SDL2 SDL2::SDL2main)
		endif()
		add_executable(simpsons WIN32 ports/sdl2/main.c)
		target_link_libraries(simpsons PRIVATE ${SIMPSONS_WINDOW_PROGRAM} simpsons_script ${SIMPSONS_SDL2})
		simpsons_game_stack(simpsons)
		if(WIN32)
			add_custom_command(TARGET simpsons POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:simpsons>)
		endif()
	else()
		message(STATUS "No SDL2: the window port (simpsons) is not built")
	endif()
endif()
