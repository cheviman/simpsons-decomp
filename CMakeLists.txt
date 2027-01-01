# Name:        CMakeLists.txt
# Description: build of The Simpsons: the game, in a window and headless
# Version:     0.1.0
# Created:     05-11-2026
# Modified:    01-01-2027
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(simpsons C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SIMPSONS_BIN_DIR), whatever the generator or configuration
set(SIMPSONS_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SIMPSONS_BIN_DIR})
endforeach()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# A strict build, for the plays (tools/check_plays.py): it stops where the C follows a NULL, reads past the end of a table, reads a number at
# an address that is not for its size, divides by 0, shifts too far or overflows a signed number. GCC and Clang
option(SIMPSONS_STRICT "Stop at what C does not define" OFF)
if(SIMPSONS_STRICT)
	add_compile_options(-fsanitize=alignment,bounds,null,shift,integer-divide-by-zero,signed-integer-overflow,bool
		-fsanitize-trap=all -fno-sanitize-recover=all)
endif()

# zlib's inflate (the assets' PNG files)
add_library(simpsons_inflate STATIC runtime/src/inflate.c)
target_include_directories(simpsons_inflate PUBLIC runtime/src)

# The game's tiles and sprites' cells, by the sheets of the assets (runtime/src/pictures.c, game/pictures.h)
add_library(simpsons_pictures STATIC runtime/src/pictures.c)
target_include_directories(simpsons_pictures PUBLIC runtime/include)

# The game's assets (runtime/src/assets.c, png.c, music.c; game/assets.h), each file as it is, and its settings and high scores
# (settings.c, game/settings.h), whose factory values are one of them
add_library(simpsons_assets STATIC runtime/src/assets.c runtime/src/asset_text.c runtime/src/data_lists.c
	runtime/src/settings.c runtime/src/png.c)
target_include_directories(simpsons_assets PUBLIC runtime/include)
target_link_libraries(simpsons_assets PUBLIC simpsons_pictures simpsons_inflate)

# The game's screen (runtime/src/screen.c, game/screen.h, docs/screen.md): its three layers of tiles, its sprites and its
# colours into a picture
add_library(simpsons_screen STATIC runtime/src/screen.c)
target_link_libraries(simpsons_screen PUBLIC simpsons_pictures)

# The plays' scripts (simpsons/script.h)
add_library(simpsons_script STATIC runtime/src/script.c)
target_include_directories(simpsons_script PUBLIC runtime/include)

# The game's sound (game/native_sound.h, docs/native_sound.md): its songs and its effects (src/sound,
# tools/decompile_sound.py), over a layer (sound/layer.h) that plays what they ask for: a synthesizer of four operators and a
# sampler of the assets' samples, in integers. sound_program.c loads its data, native_sound.c runs its passes and mixes its
# voices, and game_sound.c plays what the game asks for, frame by frame
file(GLOB SIMPSONS_SOUND_PROGRAM CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/sound/*.c)
add_library(simpsons_native_sound STATIC runtime/src/native_sound.c runtime/src/sound_program.c
	runtime/src/music.c runtime/src/sound_synth.c runtime/src/sound_sampler.c runtime/src/game_sound.c ${SIMPSONS_SOUND_PROGRAM})
target_include_directories(simpsons_native_sound PUBLIC runtime/include runtime/src PRIVATE src/sound)
target_link_libraries(simpsons_native_sound PUBLIC simpsons_assets)
if(MSVC)
	target_compile_options(simpsons_native_sound PRIVATE /wd4102 /wd4244)
else()
	target_compile_options(simpsons_native_sound PRIVATE -fno-strict-aliasing)
endif()

# What the sound tells its voices in each song and each effect (tools/check_sounds.py): the sound's C once more, its calls of
# the layer under another name (heard_...), which tools/sound_calls.c writes down and makes
add_executable(simpsons_sound_calls EXCLUDE_FROM_ALL tools/sound_calls.c)
add_library(simpsons_heard_sound OBJECT EXCLUDE_FROM_ALL ${SIMPSONS_SOUND_PROGRAM})
target_include_directories(simpsons_heard_sound PRIVATE runtime/include)
foreach(call IN ITEMS synth_instrument synth_level synth_pitch synth_key_on synth_key_off synth_fast_release synth_connection
		synth_lfo_frequency synth_lfo_waveform synth_vibrato_depth synth_tremolo_depth synth_lfo_sensitivity sampler_reset
		sample_choose sample_volume sample_pitch sample_pan sample_start sample_stop)
	target_compile_definitions(simpsons_heard_sound PRIVATE ${call}=heard_${call})
endforeach()
target_include_directories(simpsons_sound_calls PRIVATE src/sound)
target_link_libraries(simpsons_sound_calls PRIVATE simpsons_heard_sound simpsons_native_sound)

# The game: its program (src/; SIMPSONS_DECOMPILED_DIR picks another copy) on its runtime: its screen, its controls
# (cabinet.c), its frames (game_program.c), its data by name, from the assets (program_data.c), the rules it is played by (rules.c),
# and game.c, what the ports run (game/game.h). simpsons_game_headless runs it with no screen or sound, for the plays of tests/
# (tools/check_plays.py); simpsons, in a window
set(SIMPSONS_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB_RECURSE SIMPSONS_DECOMPILED CONFIGURE_DEPENDS ${SIMPSONS_DECOMPILED_DIR}/*.c)
list(FILTER SIMPSONS_DECOMPILED EXCLUDE REGEX "/sound/[^/]*\\.c$")    # (the sound program's: simpsons_native_sound)
if(SIMPSONS_DECOMPILED)
	add_library(simpsons_game_decompiled STATIC runtime/src/game.c runtime/src/game_program.c runtime/src/cabinet.c
		runtime/src/program_data.c runtime/src/play_record.c
		runtime/src/rules.c ${SIMPSONS_DECOMPILED})
	target_include_directories(simpsons_game_decompiled PUBLIC runtime/include PRIVATE runtime/src ${SIMPSONS_DECOMPILED_DIR})
	target_link_libraries(simpsons_game_decompiled PUBLIC simpsons_screen simpsons_native_sound
		simpsons_assets)
	if(MSVC)
		target_compile_options(simpsons_game_decompiled PRIVATE /bigobj /wd4244 /wd4146 /wd4102)
	else()
		target_compile_options(simpsons_game_decompiled PRIVATE -fno-strict-aliasing)
	endif()
	add_executable(simpsons_game_headless ports/headless/main.c)
	target_link_libraries(simpsons_game_headless PRIVATE simpsons_game_decompiled simpsons_script)
else()
	message(FATAL_ERROR "No C of the game in ${SIMPSONS_DECOMPILED_DIR}")
endif()

# The game in a window (ports/sdl2); SDL2 from the system, or on Windows the development package unpacked in
# build/downloads/sdl2, its library beside the executable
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
	target_link_libraries(simpsons PRIVATE simpsons_game_decompiled simpsons_script ${SIMPSONS_SDL2})
	if(WIN32)
		add_custom_command(TARGET simpsons POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:simpsons>)
	endif()
else()
	message(STATUS "No SDL2: the window port (simpsons) is not built")
endif()
