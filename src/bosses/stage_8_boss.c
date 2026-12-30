/**
 *    Name:        bosses/stage_8_boss.c
 *    Description: stage 8's first boss (4F80 type F6, kind 9C): its states and phases, the bombs it throws, its speech balloon
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 8's first boss: steps its random number, starts its next phase with 128 health when its health
   falls to 72, and runs its current state. */
void stage_8_boss_run(struct object *boss)
{
	uint8_t random_or_vitality = 0;

	random_or_vitality = stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&boss->stage_8_boss.random)));
	if (boss->stage_8_boss.phases_left != STAGE_8_BOSS_PHASE_3)
	{
		random_or_vitality = boss->vitality;
		if (random_or_vitality <= 0x48u)
		{
			boss->stage_8_boss.phases_left--;
			boss->vitality = 0x80u;
		}
	}
	switch (boss->stage_8_boss.phase & 0x7Fu)
	{
	case STAGE_8_BOSS_START:
		stage_8_boss_start(boss);
		return;
	case STAGE_8_BOSS_WAIT_TO_ENTER:
		stage_8_boss_wait_to_enter(boss);
		return;
	case STAGE_8_BOSS_TIMED_STATE:
	case STAGE_8_BOSS_TIMED_STATE_2:
	case STAGE_8_BOSS_TIMED_STATE_3:
	case STAGE_8_BOSS_TIMED_STATE_4:
	case STAGE_8_BOSS_TIMED_STATE_5:
		stage_8_boss_timed_state(boss);
		return;
	case STAGE_8_BOSS_SPEAK:
	case STAGE_8_BOSS_SPEAK_2:
		stage_8_boss_speak(boss);
		return;
	case STAGE_8_BOSS_START_MUSIC:
		stage_8_boss_start_music(boss);
		return;
	case STAGE_8_BOSS_OPENING_THROW:
		stage_8_boss_opening_throw(boss);
		return;
	case STAGE_8_BOSS_FIGHT:
		stage_8_boss_fight(boss);
		return;
	case STAGE_8_BOSS_IDLE:
		stage_8_boss_idle();
		return;
	case STAGE_8_BOSS_THROW:
	case STAGE_8_BOSS_THROW_2:
		stage_8_boss_throw(boss);
		return;
	case STAGE_8_BOSS_RUN_AROUND:
		stage_8_boss_run_around(boss);
		return;
	case STAGE_8_BOSS_WALK_AND_BOMB:
		stage_8_boss_walk_and_bomb(boss);
		return;
	case STAGE_8_BOSS_KEEP_AWAY:
		stage_8_boss_keep_away(boss);
		return;
	case STAGE_8_BOSS_JUMP:
		stage_8_boss_jump(boss);
		return;
	case STAGE_8_BOSS_ATTACK:
		stage_8_boss_attack(boss);
		return;
	case STAGE_8_BOSS_ATTACK_2:
		stage_8_boss_attack_2(boss);
		return;
	case STAGE_8_BOSS_LAUGH:
		stage_8_boss_laugh(boss);
		return;
	case STAGE_8_BOSS_DASH:
		stage_8_boss_dash(boss);
		return;
	case STAGE_8_BOSS_REEL:
		stage_8_boss_reel(boss);
		return;
	case STAGE_8_BOSS_FALL_DOWN:
		stage_8_boss_fall_down(boss);
		return;
	case STAGE_8_BOSS_DEFEAT_BLAST:
	case STAGE_8_BOSS_DEFEAT_BLAST_2:
		stage_8_boss_defeat_blast(boss);
		return;
	case STAGE_8_BOSS_DEFEAT_WAIT:
		stage_8_boss_defeat_wait(boss);
		return;
	case STAGE_8_BOSS_VANISH:
		stage_8_boss_vanish(boss, random_or_vitality);
		return;
	case STAGE_8_BOSS_ATTACK_WIND_UP:
		stage_8_boss_attack_wind_up(boss);
		return;
	}
}

/* The speech balloon the stage 8 boss puts above itself when it speaks: shows its animation for 96
   frames, another one turned over in one of the scenes, then goes. */
void boss_speech_balloon_run(struct object *balloon)
{
	if (balloon->flags != OBJECT_HIDDEN)
	{
		if (--balloon->boss_speech_balloon.frames_left == 0u)
			balloon->flags = OBJECT_FREE;
		return;
	}
	balloon->attributes = 0u;
	balloon->flags = OBJECT_SHOWN;
	balloon->animation = ANIMATION_RESTART | 4u;
	if (ram.scene == SCENE_CEMETERY)
	{
		balloon->animation = ANIMATION_RESTART | 2u;
		balloon->attributes = OBJECT_OWN_COLOUR;
	}
	balloon->kind = KIND_SPEECH_BALLOONS;
	balloon->boss_speech_balloon.frames_left = 0x60u;
	if (--balloon->boss_speech_balloon.frames_left == 0u)
		balloon->flags = OBJECT_FREE;
}

/* A bomb the stage 8 boss throws: runs its state (thrown, flying, blast, bouncing). */
void stage_8_boss_bomb_run(struct object *bomb)
{
	switch (bomb->stage_8_boss_bomb.phase & 0x7Fu)
	{
	case STAGE_8_BOSS_BOMB_THROW:
		stage_8_boss_bomb_throw(bomb);
		return;
	case STAGE_8_BOSS_BOMB_FLY:
		stage_8_boss_bomb_fly(bomb);
		return;
	case STAGE_8_BOSS_BOMB_BLAST:
		stage_8_boss_bomb_blast(bomb);
		return;
	case STAGE_8_BOSS_BOMB_BOUNCE:
		stage_8_boss_bomb_bounce(bomb);
		return;
	}
	unreachable();
}

/* Returns 1 when a player in the game is reeling or down, 0 otherwise. */
uint32_t stage_8_boss_player_down(void)
{
	uint8_t playing_bits = 0, bits_from_marge = 0, bits_from_homer = 0, bits_from_bart = 0;

	bits_from_marge = ram.players_playing;
	if ((bits_from_marge & 1u) == 0u || (OBJECT_NUMBER(0)->state & 0x80u) == 0u)
	{
		bits_from_homer = bits_from_marge >> 1;
		if ((bits_from_homer & 1u) == 0u || (OBJECT_NUMBER(2)->state & 0x80u) == 0u)
		{
			bits_from_bart = bits_from_homer >> 1;
			playing_bits = bits_from_bart >> 1;
			if (((bits_from_bart & 1u) == 0u || (OBJECT_NUMBER(4)->state & 0x80u) == 0u) && ((playing_bits & 1u) == 0u || (OBJECT_NUMBER(6)->state & 0x80u) == 0u))
				return 0u;
		}
	}
	return 1u;
}

/* Stops the bomb and sets its animation, state and timer. */
void stage_8_boss_bomb_set_state(struct object *bomb, uint16_t state_wait, uint8_t animation_number)
{
	bomb->animation = animation_number;
	bomb->x_speed = 0;
	bomb->y_speed = 0;
	bomb->target_dy = state_wait;
}

/* Marks the object in the air. */
void stage_8_boss_set_in_air(struct object *self)
{
	self->flags |= OBJECT_IN_AIR;
}

/* Marks the object on the floor. */
void stage_8_boss_set_on_floor(struct object *self)
{
	self->flags &= ~OBJECT_IN_AIR;
}

/* Stops the object's x or y speed at walls, takes the floor under it, and lets it fall: carry once it is
   on the floor. */
uint32_t stage_8_boss_move(struct object *boss)
{
	uint32_t no_floor = 0;
	uint8_t floor_value = 0;
	int16_t floor_height = 0, z_speed_2 = 0;

	vector_floor_ahead(boss, &floor_value, &no_floor);
	if ((floor_value & 0x80u) == 0u)
	{
		ram.priority_bits = floor_value & OBJECT_PRIORITY;
		boss->attributes = (boss->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
		floor_height = (floor_value & 0xFu) << 3;
		if (boss->z < floor_height)
		{
			boss->y_speed = 0;
			boss->x_speed = 0;
			floor_height = boss->floor_z;
		}
		else
			boss->floor_z = floor_height;
	}
	else
	{
		vector_floor_ahead_x(boss, &floor_value, &no_floor);
		if (no_floor == 0u)
		{
			boss->y_speed = 0;
			ram.priority_bits = floor_value & OBJECT_PRIORITY;
			boss->attributes = (boss->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
			floor_height = (floor_value & 0xFu) << 3;
			if (boss->z < floor_height)
			{
				boss->y_speed = 0;
				boss->x_speed = 0;
				floor_height = boss->floor_z;
			}
			else
				boss->floor_z = floor_height;
		}
		else
		{
			boss->x_speed = 0;
			vector_floor_ahead_y(boss, &floor_value, &no_floor);
			if (no_floor == 0u)
			{
				ram.priority_bits = floor_value & OBJECT_PRIORITY;
				boss->attributes = (boss->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
				floor_height = (floor_value & 0xFu) << 3;
				if (boss->z < floor_height)
				{
					boss->y_speed = 0;
					boss->x_speed = 0;
					floor_height = boss->floor_z;
				}
				else
					boss->floor_z = floor_height;
			}
			else
			{
				if (no_floor)
				{
					boss->y_speed = 0;
					boss->x_speed = 0;
					floor_height = boss->floor_z;
					if (floor_height < boss->z)
					{
						boss->z_speed -= 0x60u;
						return 0u;
					}
					boss->z = floor_height;
					z_speed_2 = boss->z_speed;
					if (z_speed_2 != 0u)
					{
						boss->z_speed = 0;
						stage_8_boss_set_on_floor(boss);
					}
					return 1u;
				}
				boss->y_speed = 0;
				ram.priority_bits = floor_value & OBJECT_PRIORITY;
				boss->attributes = (boss->attributes & ~OBJECT_PRIORITY) | ram.priority_bits;
				floor_height = (floor_value & 0xFu) << 3;
				if (boss->z < floor_height)
				{
					boss->y_speed = 0;
					boss->x_speed = 0;
					floor_height = boss->floor_z;
				}
				else
					boss->floor_z = floor_height;
			}
		}
	}
	if (floor_height < boss->z)
	{
		boss->z_speed -= 0x60u;
		return 0u;
	}
	boss->z = floor_height;
	z_speed_2 = boss->z_speed;
	if (z_speed_2 != 0u)
	{
		boss->z_speed = 0;
		stage_8_boss_set_on_floor(boss);
	}
	return 1u;
}

/* Gives a random player that is in play, and its slot. */
void stage_8_boss_pick_player(struct object **p_player, uint8_t *p_slot)
{
	uint32_t slot_empty = 0;

	*p_player = OBJECT_NUMBER((ram.random_number & 3u) * 2u);
	*p_slot = ADDRESS(*p_player);
	stage_8_boss_next_player(p_player, &slot_empty);
	if (slot_empty)
	{
		stage_8_boss_next_player(p_player, &slot_empty);
		if (slot_empty)
		{
			stage_8_boss_next_player(p_player, &slot_empty);
			if (slot_empty)
				stage_8_boss_next_player(p_player, &slot_empty);
		}
	}
}

/* The next player's object after U (from the first after the fourth); Z when it is not in play. */
void stage_8_boss_next_player(struct object **p_player, uint32_t *p_slot_empty)
{
	struct object *player = *p_player;

	player = AFTER(player, 2);
	if (player == OBJECT_NUMBER(8))
		player = OBJECT_NUMBER(0);
	*p_player = player;
	*p_slot_empty = player->flags == OBJECT_FREE;
}

/* Notes which player hit it, for the score. */
void stage_8_boss_credit_hitter(struct object *boss)
{
	struct object *object = NULL;

	object = OBJECT(boss->hit_by);
	boss->points = object->shadow_player & ~SHADOW;
}

/* Marks its score for the player who beat it. */
void stage_8_boss_give_score(struct object *boss)
{
	boss->points |= POINTS_DUE | 1u;
}

/* Looks for a player in the game close to the boss, within reach_x across and reach_y in depth; says
   whether there is one. */
void stage_8_boss_find_close_player(struct object *boss, uint32_t *p_player_close)
{
	uint8_t playing_bits = 0;
	uint32_t player_close = 0;
	struct object *player = NULL;

	player = OBJECT_NUMBER(0);
	playing_bits = ram.players_playing;
	stage_8_boss_player_is_close(boss, player, playing_bits, &playing_bits, &player_close);
	if (player_close == 0u)
	{
		player = OBJECT_NUMBER(2);
		stage_8_boss_player_is_close(boss, player, playing_bits, &playing_bits, &player_close);
		if (player_close == 0u)
		{
			player = OBJECT_NUMBER(4);
			stage_8_boss_player_is_close(boss, player, playing_bits, &playing_bits, &player_close);
			if (player_close == 0u)
			{
				player = OBJECT_NUMBER(6);
				stage_8_boss_player_is_close(boss, player, playing_bits, &playing_bits, &player_close);
			}
		}
	}
	*p_player_close = player_close;
}

/* Says whether the given player, if in the game by its bit in p_playing_bits, is within reach_x across
   and reach_y in depth of the boss. */
void stage_8_boss_player_is_close(struct object *boss, struct object *object, uint8_t playing_bits, uint8_t *p_playing_bits, uint32_t *p_player_close)
{
	uint32_t player_close = 0;
	int16_t distance = 0, x_distance = 0;

	if ((playing_bits & 1u) == 0u)
		player_close = 0u;
	else
	{
		distance = boss->x - object->x;
		x_distance = distance < 0 ? -distance : distance;
		if (ram.reach_x <= x_distance)
			player_close = 0u;
		else
		{
			distance = boss->y - object->y;
			distance = distance < 0 ? -distance : distance;
			player_close = ram.reach_y > distance;
		}
	}
	*p_playing_bits = playing_bits >> 1;
	*p_player_close = player_close;
}

/* The boss can not be hurt. */
uint32_t stage_8_boss_make_invulnerable(struct object *boss)
{
	boss->flags |= OBJECT_INVULNERABLE;
	return boss->flags == OBJECT_FREE;
}

/* The boss can be hurt again. */
void stage_8_boss_make_vulnerable(struct object *boss)
{
	boss->flags &= ~OBJECT_INVULNERABLE;
}

/* Takes a player's blow of strength 17 or more: sounds and marks its spark on the player; says not hit,
   or beaten when its health is at or below the limit for the players in the game, noting the hitter. */
void stage_8_boss_take_hit(struct object *boss, const uint8_t *limits, uint32_t *p_not_hit, uint32_t *p_beaten)
{
	struct object *striker = NULL;
	uint32_t not_hit = 0, beaten = 0;
	uint8_t health = 0, players = 0;
	int8_t hit = 0;

	if ((boss->flags & OBJECT_WAS_HIT) == 0u)
	{
		beaten = 0u;
		not_hit = 1u;
	}
	else
	{
		hit = boss->hit;
		if (hit < 0x11)
		{
			beaten = 0u;
			not_hit = 1u;
		}
		else
		{
			boss->damage = 0u;
			boss->attack = HIT_NONE;
			striker = OBJECT(boss->hit_by);
			if (ADDRESS(striker) >= ADDRESS(OBJECT_NUMBER(0)) && ADDRESS(striker) < ADDRESS(OBJECT_NUMBER(8)))
			{
				striker->player.blow_landed = hit;
				striker->player.object_hit = ADDRESS(boss);
			}
			boss->flags = OBJECT_SHOWN;
			health = boss->vitality;
			players = ram.player_count;
			if (health <= limits[players])
				health = boss->vitality;
			if (health <= limits[players])
			{
				boss->vitality = 0u;
				stage_8_boss_credit_hitter(boss);
				vector_queue_sound(SOUND_BOSS_HIT);
				beaten = 1u;
				not_hit = 0u;
			}
			else
			{
				vector_queue_sound(SOUND_BOSS_HIT);
				beaten = 0u;
				not_hit = 0u;
			}
		}
	}
	*p_not_hit = not_hit;
	*p_beaten = beaten;
}

/* Blinks, safe, until its timer runs out, then is gone with its score given (carry). */
uint32_t stage_8_boss_blink_out(struct object *boss)
{
	boss->flags = (boss->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--boss->stage_8_boss.state_timer != 0u)
		return 0u;
	boss->flags = OBJECT_FREE;
	stage_8_boss_give_score(boss);
	return 1u;
}

/* At its animation's hit frames hits with Y and can be hurt, else no hit; carry when the animation has
   ended. */
uint32_t stage_8_boss_hit_on_frame(struct object *boss)
{
	uint8_t attack = 0;
	uint8_t damage = 0;

	attack = HIT_KNOCK_UP;
	damage = 4u;
	if ((boss->animation_flags & ANIMATION_MARK) != 0u)
		stage_8_boss_make_vulnerable(boss);
	else
	{
		damage = 0u;
		attack = HIT_NONE;
	}
	boss->damage = damage;
	boss->attack = attack;
	return boss->animation_flags & ANIMATION_ENDED;
}

/* Sets the object's box from the 4 bytes Y points at. */
void stage_8_boss_set_box(struct object *self, const struct boss_box *box)
{
	self->box_width = box->width;
	self->box_depth = box->depth;
	self->box_height = box->height;
	self->box_dx = box->dx;
	self->box_dz = box->height;
}

/* Faces the way it moves, starting its animation again when it turns. */
void stage_8_boss_face_motion(struct object *boss)
{
	uint8_t facing = 0;

	facing = 0u;
	if (boss->x_speed < 0)
		facing = 0x40u;
	if (((facing ^ boss->attributes) & 0x40u) != 0u)
	{
		boss->attributes ^= OBJECT_FACES_LEFT;
		boss->animation |= ANIMATION_RESTART;
	}
}

/* Faces the nearest player. */
void stage_8_boss_face_nearest_player(struct object *boss)
{
	struct object *target_player = NULL;

	target_player = vector_choose_nearest_player(boss);
	boss->attributes &= ~OBJECT_FACES_LEFT;
	if ((int16_t)target_player->x < (int16_t)boss->x)
		boss->attributes |= OBJECT_FACES_LEFT;
}

/* Unused: sets its speeds from a direction and the speed a table gives for the rank. */
void unused_stage_8_boss_set_speed_by_rank(struct object *object, const uint8_t *speeds_by_rank, uint8_t direction)
{
	vector_set_speed_by_direction(object, direction, speeds_by_rank[ram.rank >> 1]);
}

/* Carry when it has no x or y speed. */
uint32_t stage_8_boss_is_still(struct object *boss)
{
	if (boss->x_speed != 0u || boss->y_speed != 0u)
		return 0u;
	return 1u;
}

/* Unused: shades the boss by its vitality, in steps a table gives for the players in the game. */
void unused_stage_8_boss_shade_by_players(struct object *object, const uint8_t *piece_health_by_players, uint8_t gauge_number)
{
	boss_shade_by_vitality(object, piece_health_by_players[ram.player_count], gauge_number);
}

/* Stops it and starts state B. */
void stage_8_boss_stop_and_start_state(struct object *boss, uint8_t new_phase)
{
	boss->x_speed = 0;
	boss->y_speed = 0;
	stage_8_boss_start_state(boss, new_phase);
}

/* Starts state B with its timer and animation from stage_8_boss_state_starts. */
void stage_8_boss_start_state(struct object *boss, uint8_t new_phase)
{
	const struct state_start *state_start_table = NULL;

	state_start_table = stage_8_boss_state_starts;
	boss->stage_8_boss.phase = new_phase;
	boss->stage_8_boss.state_timer = state_start_table[new_phase].wait;
	boss->animation = state_start_table[new_phase].animation;
}

/* Unused: sets its random number to a fixed value and puts it on the floor. */
void unused_stage_8_boss_mark_on_floor(struct object *boss)
{
	boss->stage_8_boss.random = 0x1234u;
	stage_8_boss_set_on_floor(boss);
}

/* Sets the boss up: its kind, 128 health with two more phases to go, at x 416, the bombs' random number
   taken from the game's. */
void stage_8_boss_start(struct object *boss)
{
	boss->kind = KIND_SMITHERS;
	boss->vitality = 0x80u;
	boss->stage_8_boss.health_mark = 0x80u;
	boss->stage_8_boss.phase = STAGE_8_BOSS_WAIT_TO_ENTER;
	boss->stage_8_boss.run_speed = 2u;
	ram.stage_8_boss_bomb_random = ram.random_state;
	boss->stage_8_boss.phases_left = 2u;
	boss->x = 0x1A0u;
}

/* Waits while the stage still scrolls, then shows itself and walks in from the right. */
void stage_8_boss_wait_to_enter(struct object *boss)
{
	if (ram.stage_scrolls_on == 0u)
	{
		boss->x_speed = -0x200;
		boss->flags = OBJECT_SHOWN;
		boss->attributes |= OBJECT_FACES_LEFT;
		stage_8_boss_start_state(boss, STAGE_8_BOSS_TIMED_STATE);
		return;
	}
}

/* A timed state (walking in, poses before and after the fight, its defeat): holds the scroll, moves, and
   at the end of its time goes to the next state. */
void stage_8_boss_timed_state(struct object *boss)
{
	ram.camera_x_held = 1u;
	ram.camera_y_held = 1u;
	stage_8_boss_move(boss);
	if (--boss->stage_8_boss.state_timer == 0u)
	{
		stage_8_boss_next_state(boss);
		return;
	}
}

/* Starts its next state, with a sound when it leaves the first state of its defeat. */
void stage_8_boss_next_state(struct object *boss)
{
	uint8_t new_phase = 0;

	if (boss->stage_8_boss.phase == STAGE_8_BOSS_TIMED_STATE_4)
		vector_queue_sound(SOUND_STAGE_8_BOSS_MOVES);
	new_phase = boss->stage_8_boss.phase + 1u;
	stage_8_boss_stop_and_start_state(boss, new_phase);
}

/* After its pose, asks for the scene's next music (the boss's) and goes on. */
void stage_8_boss_start_music(struct object *boss)
{
	uint8_t new_phase = 0;

	if (--boss->stage_8_boss.state_timer == 0u)
	{
		ram.boss_arrived = 1u;
		new_phase = boss->stage_8_boss.phase + 1u;
		stage_8_boss_stop_and_start_state(boss, new_phase);
		return;
	}
}

/* Speaks: puts its speech balloon above it, plays its voice and goes to the next state. */
void stage_8_boss_speak(struct object *boss)
{
	uint32_t child_placed = 0;
	struct object *ignored16 = NULL;

	if (--boss->stage_8_boss.state_timer == 0u && boss->stage_8_boss.phase != STAGE_8_BOSS_SPEAK_2)
	{
		stage_8_boss_next_state(boss);
		return;
	}
	spawn_list_2_child(boss, stage_8_boss_speak_child, &ignored16, &child_placed);
	vector_queue_sound(VOICE_STAGE_8_BOSS_SPEAKS);
	stage_8_boss_next_state(boss);
}

/* Unused: does nothing. */
void unused_stage_8_boss_no_op(void)
{
}

/* Its first throw: two bombs for each player in the game; when the animation ends it can be hit and the
   fight goes on. */
void stage_8_boss_opening_throw(struct object *boss)
{
	if ((boss->animation_flags & ANIMATION_MARK) != 0u)
		stage_8_boss_throw_bombs(boss, ram.player_count << 1);
	if ((boss->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	boss->damage = 0u;
	boss->attack = HIT_NONE;
	stage_8_boss_set_box(boss, stage_8_boss_box);
	boss->stage_8_boss.count_down = 0x56u;
	stage_8_boss_next_state(boss);
}

/* The fight: frees the scroll and runs its phase (first, second or third by its phases to go). */
void stage_8_boss_fight(struct object *boss)
{
	ram.camera_x_held = 0u;
	ram.camera_y_held = 0u;
	switch (boss->stage_8_boss.phases_left & 0x7Fu)
	{
	case STAGE_8_BOSS_PHASE_3:
		stage_8_boss_phase_3(boss);
		return;
	case STAGE_8_BOSS_PHASE_2:
		stage_8_boss_phase_2(boss);
		return;
	case STAGE_8_BOSS_PHASE_1:
		stage_8_boss_phase_1(boss);
		return;
	}
}

/* Its first phase: walks toward the nearest player or a random way, laughs now and then or when a player
   is down, and stops to throw bombs, again and again by chance. */
void stage_8_boss_phase_1(struct object *boss)
{
	int16_t speed = 0;

	if (boss->stage_8_boss.count_down == 0u)
	{
		stage_8_boss_choose_throw(boss);
		return;
	}
	if (--boss->stage_8_boss.count_down == 0u)
	{
		stage_8_boss_choose_throw(boss);
		return;
	}
	if (boss->x_speed == 0u)
	{
		boss->animation = ANIMATION_RESTART | 0x10u;
		stage_8_boss_choose_way(boss);
		return;
	}
	speed = stage_8_boss_speed(boss);
	if (speed <= 0xC0 || (ram.random_number & 0x3Fu) == 0u)
	{
		stage_8_boss_choose_way(boss);
		return;
	}
	stage_8_boss_walk_on(boss);
}

/* Walks a new way, to the nearest player or at random, faster with more players. */
void stage_8_boss_choose_way(struct object *boss)
{
	struct object *target_player = NULL;
	uint8_t angle = 0;

	angle = boss->stage_8_boss.random >> 8;
	if ((angle & 1u) == 0u)
	{
		angle &= ~3u;
		vector_set_speed_by_direction(boss, angle, stage_8_boss_walk_speeds_by_players[ram.player_count]);
		stage_8_boss_turn_to_motion(boss);
		boss->x_speed = boss->x_speed + boss->x_speed;
		stage_8_boss_walk_on(boss);
		return;
	}
	target_player = vector_choose_nearest_player(boss);
	angle = vector_direction_to(boss, target_player);
	vector_set_speed_by_direction(boss, angle, stage_8_boss_walk_speeds_by_players[ram.player_count]);
	stage_8_boss_turn_to_motion(boss);
	boss->x_speed = boss->x_speed + boss->x_speed;
	stage_8_boss_walk_on(boss);
}

/* Goes on walking: laughs when its time is up, or, every 120 frames, when a player is down. */
void stage_8_boss_walk_on(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer == 0u)
	{
		vector_queue_sound(SOUND_BOSS_LAUGHS);
		stage_8_boss_stop_and_start_state(boss, 0x13u);
		boss->stage_8_boss.phase_1_hits++;
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	if (++boss->stage_8_boss.laugh_frames <= 0x78u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	boss->stage_8_boss.laugh_frames = 0u;
	if (stage_8_boss_player_down() == 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	vector_queue_sound(SOUND_BOSS_LAUGHS);
	stage_8_boss_stop_and_start_state(boss, 0x13u);
	boss->stage_8_boss.phase_1_hits++;
	stage_8_boss_move_and_take_hits(boss);
}

/* Throws its bombs: running when it goes fast, 3 times in 4, else standing, turned to the nearest
   player. */
void stage_8_boss_choose_throw(struct object *boss)
{
	if (ram.random_number > 0xC0u)
	{
		stage_8_boss_stop_and_start_state(boss, 0xBu);
		stage_8_boss_face_nearest_player(boss);
		stage_8_boss_wait_to_throw(boss);
		return;
	}
	if (stage_8_boss_speed(boss) <= 0xC0)
	{
		stage_8_boss_stop_and_start_state(boss, 0xBu);
		stage_8_boss_face_nearest_player(boss);
		stage_8_boss_wait_to_throw(boss);
		return;
	}
	stage_8_boss_start_state(boss, STAGE_8_BOSS_THROW_2);
	stage_8_boss_wait_to_throw(boss);
}

/* After a throw is started: 86 frames until the next one, or it throws again at once by chance, four in
   a row at most. */
void stage_8_boss_wait_to_throw(struct object *boss)
{
	boss->stage_8_boss.count_down = 0x56u;
	if ((int8_t)ram.random_number <= stage_8_boss_stop_throwing_chances_by_players[ram.player_count])
	{
		stage_8_boss_check_close_player(boss);
		return;
	}
	if (++boss->stage_8_boss.count > 3u)
	{
		boss->stage_8_boss.count = 0u;
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	boss->stage_8_boss.count_down = 1u;
	stage_8_boss_move_and_take_hits(boss);
}

/* Throws its bombs (as many as stage_8_boss_bombs_by_players gives) at the throw frame, and goes back to
   fighting when the animation ends. */
void stage_8_boss_throw(struct object *boss)
{
	uint8_t animation_bits = 0;

	animation_bits = boss->animation_flags;
	if ((animation_bits & ANIMATION_MARK) == 0u)
	{
		if ((animation_bits & ANIMATION_ENDED) == 0u)
		{
			stage_8_boss_check_close_player(boss);
			return;
		}
		stage_8_boss_resume(boss);
		return;
	}
	ram.bombs_left = stage_8_boss_bombs_by_players[ram.player_count];
	stage_8_boss_throw_bombs(boss, ram.bombs_left);
	stage_8_boss_check_close_player(boss);
}

/* Starts its second phase: runs a random way at its run speed for 128 steps. */
void stage_8_boss_phase_2(struct object *boss)
{
	uint32_t no_floor = 0;
	uint8_t cell_ahead = 0, chosen_speed = 0;
	uint16_t cell_address = 0;

	stage_8_boss_start_state(boss, STAGE_8_BOSS_RUN_AROUND);
	boss->y_speed = 0;
	chosen_speed = stage_8_boss_run_speeds_by_players[ram.player_count];
	if ((ram.random_number & 0x80u) != 0u)
		chosen_speed = -chosen_speed;
	ram.floor_offset_x = boss->x_speed;
	ram.floor_offset_y = boss->y_speed;
	floor_cell_at(boss, &cell_address, &cell_ahead, &no_floor);
	boss->stage_8_boss.run_speed = chosen_speed;
	if ((cell_ahead & 0x80u) != 0u)
		boss->stage_8_boss.run_speed = -boss->stage_8_boss.run_speed;
	boss->x_speed = (boss->stage_8_boss.run_speed << 8) | (uint8_t)cell_address;
	boss->stage_8_boss.steps_left = 0x80u;
	stage_8_boss_run_around(boss);
}

/* Its run: turns back at walls, drops bombs as it goes, and after 128 steps walks at a random player
   dropping bombs. */
void stage_8_boss_run_around(struct object *boss)
{
	uint32_t no_floor = 0;
	uint8_t angle = 0, floor_value = 0, direction = 0;
	struct object *target_player = NULL;

	if (boss->stage_8_boss.count_down == 0u)
		stage_8_boss_make_vulnerable(boss);
	else
	{
		if (--boss->stage_8_boss.count_down == 0u)
			stage_8_boss_make_vulnerable(boss);
	}
	vector_floor_ahead(boss, &floor_value, &no_floor);
	if ((floor_value & 0x80u) != 0u)
	{
		boss->stage_8_boss.run_speed = -boss->stage_8_boss.run_speed;
		boss->x_speed = boss->stage_8_boss.run_speed << 8;
	}
	if ((boss->animation_flags & ANIMATION_MARK) != 0u)
	{
		if ((++boss->stage_8_boss.steps & 6u) != 0u)
		{
			ram.bombs_left = ram.player_count << 1;
			stage_8_boss_throw_bombs(boss, ram.bombs_left);
		}
	}
	stage_8_boss_turn_to_motion(boss);
	if (--boss->stage_8_boss.steps_left != 0u)
	{
		if (ram.random_number < stage_8_boss_run_skip_attack_chances_by_players[ram.player_count])
		{
			stage_8_boss_take_hits(boss);
			return;
		}
		stage_8_boss_check_close_player(boss);
		return;
	}
	stage_8_boss_pick_player(&target_player, &direction);
	angle = vector_direction_to_offset(boss, target_player, direction);
	vector_set_speed_by_direction(boss, angle, stage_8_boss_walk_speeds_by_players[ram.player_count]);
	stage_8_boss_start_state(boss, STAGE_8_BOSS_WALK_AND_BOMB);
	stage_8_boss_face_motion(boss);
	stage_8_boss_take_hits(boss);
}

/* Walks at its player dropping a bomb every 4 frames until its timer runs out, then fights on. */
void stage_8_boss_walk_and_bomb(struct object *boss)
{
	if ((boss->stage_8_boss.steps & 3u) == 0u && (ram.frame_count & 3u) == 0u)
		stage_8_boss_throw_bombs(boss, 1u);
	if (--boss->stage_8_boss.state_timer != 0u)
	{
		stage_8_boss_check_close_player(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* Starts its third phase: picks a random player to keep away from. */
void stage_8_boss_phase_3(struct object *boss)
{
	uint8_t ignored8 = 0;
	struct object *player = NULL;

	stage_8_boss_pick_player(&player, &ignored8);
	boss->stage_8_boss.marked_player = ADDRESS(player);
	stage_8_boss_start_state(boss, STAGE_8_BOSS_KEEP_AWAY);
	boss->x_speed = 1;
	boss->stage_8_boss.count++;
	boss->stage_8_boss.steps_left = 1u;
	stage_8_boss_set_on_floor(boss);
	stage_8_boss_keep_away(boss);
}

/* Its third phase: backs away from its player, jumps at a player when it stops or every sixth time, and
   dashes at one every 64 frames when its count runs out. */
void stage_8_boss_keep_away(struct object *boss)
{
	uint8_t angle = 0, ignored8 = 0;
	struct object *dash_player = NULL, *player = NULL, *retreat_from = NULL, *target_player = NULL;

	if ((ram.frame_count & 0x3Fu) == 0u)
	{
		if (--boss->stage_8_boss.steps_left == 0u)
		{
			stage_8_boss_pick_player(&dash_player, &ignored8);
			angle = vector_direction_to_offset(boss, dash_player, 0x14u);
			vector_set_speed_by_direction(boss, angle, stage_8_boss_dash_speeds_by_players[ram.player_count]);
			stage_8_boss_face_motion(boss);
			stage_8_boss_start_state(boss, STAGE_8_BOSS_DASH);
			boss->stage_8_boss.steps_left = 3u;
			stage_8_boss_move_and_take_hits(boss);
			return;
		}
		stage_8_boss_pick_player(&player, &ignored8);
		boss->stage_8_boss.marked_player = ADDRESS(player);
	}
	if (stage_8_boss_is_still(boss) || boss->stage_8_boss.count > 5u)
	{
		stage_8_boss_start_state(boss, STAGE_8_BOSS_JUMP);
		boss->z_speed = 0x900;
		boss->z = (boss->z & 0xFF00u) | (boss->z + 1u & 0xFFu);
		stage_8_boss_pick_player(&target_player, &ignored8);
		angle = vector_direction_to(boss, target_player);
		vector_set_speed_by_direction(boss, angle, stage_8_boss_jump_speeds_by_players[ram.player_count]);
		stage_8_boss_set_in_air(boss);
		stage_8_boss_face_motion(boss);
		boss->stage_8_boss.count_down = 0u;
		boss->stage_8_boss.count = 0u;
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	retreat_from = OBJECT(boss->stage_8_boss.marked_player);
	angle = vector_direction_to(boss, retreat_from);
	vector_set_speed_by_direction(boss, angle - 0x80u, stage_8_boss_retreat_speeds_by_players[ram.player_count]);
	stage_8_boss_face_motion(boss);
	stage_8_boss_move_and_take_hits(boss);
}

/* In its jump: drops bombs (every frame with 2 or more players), and fights on when it lands. */
void stage_8_boss_jump(struct object *boss)
{
	if (stage_8_boss_move(boss))
	{
		stage_8_boss_resume(boss);
		return;
	}
	boss->stage_8_boss.count_down++;
	if (ram.player_count <= stage_8_boss_jump_bomb_player_limits[boss->stage_8_boss.count_down])
	{
		stage_8_boss_take_hits(boss);
		return;
	}
	boss->stage_8_boss.count_down = 0u;
	stage_8_boss_throw_bombs(boss, 1u);
	stage_8_boss_take_hits(boss);
}

/* Its dash: goes on while it is fast and its timer lasts, then fights on. */
void stage_8_boss_dash(struct object *boss)
{
	stage_8_boss_set_in_air(boss);
	if (stage_8_boss_speed(boss) > 0xC0)
	{
		if (--boss->stage_8_boss.state_timer != 0u)
		{
			stage_8_boss_check_close_player(boss);
			return;
		}
	}
	stage_8_boss_resume(boss);
}

/* Goes back to fighting with its usual box. */
void stage_8_boss_resume(struct object *boss)
{
	stage_8_boss_stop_and_start_state(boss, 9u);
	stage_8_boss_set_box(boss, stage_8_boss_box);
	stage_8_boss_take_hits(boss);
}

/* A player is close: winds up, then turns to the nearest player and attacks, safe meanwhile. */
void stage_8_boss_attack_wind_up(struct object *boss)
{
	stage_8_boss_make_vulnerable(boss);
	if (--boss->stage_8_boss.state_timer != 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_set_box(boss, stage_8_boss_wind_up_box);
	stage_8_boss_face_nearest_player(boss);
	stage_8_boss_make_invulnerable(boss);
	stage_8_boss_stop_and_start_state(boss, 0x11u);
	stage_8_boss_move_and_take_hits(boss);
}

/* Its close attack, hitting at its frames, then goes on to the attack's second part. */
void stage_8_boss_attack(struct object *boss)
{
	if (stage_8_boss_hit_on_frame(boss) == 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_make_invulnerable(boss);
	stage_8_boss_stop_and_start_state(boss, 0x12u);
	stage_8_boss_move_and_take_hits(boss);
}

/* The close attack's second part, hitting at its frames, then fights on. */
void stage_8_boss_attack_2(struct object *boss)
{
	if (stage_8_boss_hit_on_frame(boss) == 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* Laughs until its timer runs out, then fights on. */
void stage_8_boss_laugh(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer != 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* The boss's idle state: does nothing. */
void stage_8_boss_idle(void)
{
}

/* With a player within 48 across and 16 in depth, starts its close attack (a short wind-up when it lost
   16 health since the last), then moves and takes hits. */
void stage_8_boss_check_close_player(struct object *boss)
{
	uint32_t player_close = 0;

	ram.reach_x = 0x30;
	ram.reach_y = 0x10;
	stage_8_boss_find_close_player(boss, &player_close);
	if (player_close == 0u)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_stop_and_start_state(boss, 0x1Du);
	if ((uint8_t)(boss->stage_8_boss.health_mark - boss->vitality) > 0x10u)
	{
		boss->stage_8_boss.health_mark = boss->vitality;
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	boss->stage_8_boss.state_timer = 0x14u;
	stage_8_boss_move_and_take_hits(boss);
}

/* Unused: stops it and starts its attack's wind-up, then moves it and takes its hits. */
void unused_stage_8_boss_start_state_1d(struct object *boss)
{
	stage_8_boss_stop_and_start_state(boss, 0x1Du);
	stage_8_boss_move_and_take_hits(boss);
}

/* Moves it, then takes the players' blows. */
void stage_8_boss_move_and_take_hits(struct object *boss)
{
	stage_8_boss_move(boss);
	stage_8_boss_take_hits(boss);
}

/* Takes a player's blow: flashes, turns to the hitter and reels, or falls if the blow is strong or it is
   in the air; beaten, it cries out and starts its defeat. */
void stage_8_boss_take_hits(struct object *boss)
{
	uint32_t not_hit = 0, beaten = 0;

	stage_8_boss_take_hit(boss, stage_8_boss_beaten_healths_by_players, &not_hit, &beaten);
	if (not_hit)
		return;
	if (beaten)
	{
		vector_queue_sound(SOUND_BOSS_LAUGHS);
		stage_8_boss_stop_and_start_state(boss, 0x17u);
		return;
	}
	if (boss->stage_8_boss.phases_left == STAGE_8_BOSS_PHASE_3)
	{
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		vector_palette_request(0x41u);
	}
	else
	{
		ram.palette_request_kind = PALETTE_REQUEST_EFFECT;
		vector_palette_request(0x40u);
	}
	if (((OBJECT(boss->hit_by)->attributes ^ boss->attributes) & 0x40u) == 0u)
		boss->attributes ^= OBJECT_FACES_LEFT;
	if ((int8_t)boss->hit >= HIT_SEND_FLYING)
	{
		stage_8_boss_stop_and_start_state(boss, 0x16u);
		return;
	}
	if (boss->z_speed > 0x400)
		boss->z_speed = 0x400;
	if (boss->z != 0u)
	{
		stage_8_boss_stop_and_start_state(boss, 0x16u);
		return;
	}
	stage_8_boss_stop_and_start_state(boss, 0x15u);
}

/* Reeling or getting up: when the animation ends fights on; in its second phase, after enough blows, it
   can not be hurt for a while. */
void stage_8_boss_reel(struct object *boss)
{
	uint8_t players = 0;

	stage_8_boss_move(boss);
	if ((boss->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (boss->stage_8_boss.phases_left != 1u)
	{
		stage_8_boss_resume(boss);
		return;
	}
	boss->stage_8_boss.count++;
	players = ram.player_count;
	if (boss->stage_8_boss.count <= tile_colour_at(TEXT_AT(0, 0) + stage_8_boss_hit_limits_address[0] + players))
	{
		stage_8_boss_resume(boss);
		return;
	}
	boss->stage_8_boss.count = 0u;
	boss->stage_8_boss.count_down = stage_8_boss_invulnerable_times_by_players[players];
	if (stage_8_boss_make_invulnerable(boss) == 0u)
	{
		stage_8_boss_resume(boss);
		return;
	}
}

/* Knocked down: when the animation ends, gets up. */
void stage_8_boss_fall_down(struct object *boss)
{
	stage_8_boss_move(boss);
	if ((boss->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	stage_8_boss_stop_and_start_state(boss, 0x1Eu);
}

/* Its defeat: holds the scroll; at the animation's frame a blast with a sound hits around it, and at the
   animation's end comes the next state. */
void stage_8_boss_defeat_blast(struct object *boss)
{
	uint8_t animation_bits = 0;

	ram.camera_x_held = 1u;
	ram.camera_y_held = 1u;
	boss->damage = 0u;
	boss->attack = HIT_NONE;
	boss->flags = OBJECT_SHOWN;
	animation_bits = boss->animation_flags;
	if ((animation_bits & ANIMATION_ENDED) != 0u)
	{
		stage_8_boss_next_state(boss);
		return;
	}
	if ((animation_bits & ANIMATION_MARK) == 0u)
		return;
	vector_queue_sound(SOUND_EXPLOSION);
	boss->damage = 0u;
	boss->attack = HIT_STUN_2;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Lies beaten, holding the scroll, until its timer runs out, then sends a sound and goes on. */
void stage_8_boss_defeat_wait(struct object *boss)
{
	ram.camera_x_held = 1u;
	ram.camera_y_held = 1u;
	stage_8_boss_move(boss);
	if (--boss->stage_8_boss.state_timer != 0u)
		return;
	vector_queue_sound(SOUND_FADE_OUT);
	stage_8_boss_next_state(boss);
}

/* Blinks out; then frees the scroll, marks the boss beaten and moves the stage step on, and the story
   before the robot follows. */
void stage_8_boss_vanish(struct object *boss, uint8_t countdown_value)
{
	if (stage_8_boss_blink_out(boss))
	{
		ram.camera_x_held = 0u;
		ram.camera_y_held = 0u;
		ram.boss_beaten = 1u;
		ram.step_phase++;
		ram.step_subphase = 1u;
		ram.step_countdown = countdown_value;
	}
}

/* Throws the bomb at a random player, spread and sped by the bombs' random number, high enough for the
   distance; a bomb dropped while the boss walks just bounces about. */
void stage_8_boss_bomb_throw(struct object *bomb)
{
	uint8_t angle = 0, ignored8 = 0;
	int16_t reach = 0, x_difference = 0, y_difference = 0;
	struct object *object = NULL, *target_player = NULL;
	uint16_t y_distance = 0;

	bomb->flags = OBJECT_SHOWN;
	bomb->kind = KIND_SMITHERS;
	bomb->animation = ANIMATION_RESTART | 9u;
	stage_8_boss_set_in_air(bomb);
	bomb->shadow_player = 2u;
	ram.bomb_spread = ((ram.stage_8_boss_bomb_random >> 8) & 7u) - 3u;
	stage_8_boss_pick_player(&target_player, &ignored8);
	if ((target_player->state & 0x80u) == 0u)
		angle = vector_direction_to(bomb, target_player);
	else
		angle = ram.random_number;
	vector_set_speed_by_direction(bomb, angle + ram.bomb_spread, (((ram.stage_8_boss_bomb_random >> 8) & 0x78u) >> 2) + 0x1Au);
	bomb->x_speed = bomb->x_speed + bomb->x_speed;
	object = OBJECT(bomb->stage_8_boss_bomb.thrower);
	if ((object->target_dy >> 8) == 0xEu)
	{
		bomb->stage_8_boss_bomb.phase = STAGE_8_BOSS_BOMB_BOUNCE;
		bomb->stage_8_boss_bomb.state_timer = 0xA0u;
		return;
	}
	x_difference = bomb->x - target_player->x;
	ram.bomb_distance = x_difference < 0 ? -x_difference : x_difference;
	y_difference = bomb->y - target_player->y;
	y_distance = y_difference < 0 ? -y_difference : y_difference;
	reach = y_distance + ram.bomb_distance + ram.bomb_distance;
	ram.bomb_distance = reach;
	reach += ram.bomb_distance;
	bomb->z_speed = reach;
	if (reach < 0x2C0)
	{
		if (bomb->z > 0x40u)
			vector_queue_sound(SOUND_FALL);
		bomb->stage_8_boss_bomb.phase++;
		stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&ram.stage_8_boss_bomb_random)));
		return;
	}
	vector_queue_sound(SOUND_FALL);
	bomb->stage_8_boss_bomb.phase++;
	stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&ram.stage_8_boss_bomb_random)));
}

/* A dropped bomb bouncing until its timer runs out, then it blows up. */
void stage_8_boss_bomb_bounce(struct object *bomb)
{
	if (--bomb->stage_8_boss_bomb.state_timer == 0u)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	stage_8_boss_bomb_fly(bomb);
}

/* A flying bomb: falls, stopped by walls; on the floor it blows up (at once when a player is down or the
   boss beaten), or bounces on when the boss is bombing on the run, and by chance in its second phase. */
void stage_8_boss_bomb_fly(struct object *bomb)
{
	uint8_t floor_cell = 0;
	uint32_t no_floor = 0;
	struct object *object = NULL;

	if (bomb->z >= 0)
	{
		bomb->z_speed -= 0x18u;
		vector_floor_ahead(bomb, &floor_cell, &no_floor);
		if (floor_cell == 0xFFu)
		{
			bomb->x_speed = 0;
			bomb->y_speed = 0;
		}
		return;
	}
	if (stage_8_boss_player_down())
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	object = OBJECT(bomb->stage_8_boss_bomb.thrower);
	if (object->vitality == 0u)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	if ((object->target_dy >> 8) == 0xEu)
	{
		bomb->x_speed = (int16_t)(bomb->x_speed * 2u + bomb->x_speed) >> 2;
		bomb->y_speed = (int16_t)(bomb->y_speed * 2u + bomb->y_speed) >> 2;
		bomb->z_speed = -(bomb->z_speed >> 1);
		bomb->z = 0;
		return;
	}
	if ((uint8_t)object->target_dx != 1u)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&ram.stage_8_boss_bomb_random)));
	if (ram.stage_8_boss_bomb_random >= 0)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	bomb->x_speed = (int16_t)(bomb->x_speed * 2u + bomb->x_speed) >> 2;
	bomb->y_speed = (int16_t)(bomb->y_speed * 2u + bomb->y_speed) >> 2;
	bomb->z_speed = -(bomb->z_speed >> 1);
	bomb->z = 0;
}

/* Blows the bomb up: stopped on the floor, with a sound and its blast animation, hitting inside the
   blast's box. */
void stage_8_boss_bomb_explode(struct object *bomb)
{
	bomb->x_speed = 0;
	bomb->y_speed = 0;
	bomb->z_speed = 0;
	bomb->z = 0;
	bomb->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	vector_queue_sound(SOUND_EXPLOSION);
	stage_8_boss_set_on_floor(bomb);
	stage_8_boss_bomb_set_state(bomb, 0x200u, ANIMATION_RESTART | 0xAu);
	bomb->damage = 4u;
	bomb->attack = HIT_STUN_2;
	stage_8_boss_set_box(bomb, stage_8_boss_bomb_blast_box);
}

/* The blast: harms only until its hit frame, gone when the animation ends. */
void stage_8_boss_bomb_blast(struct object *bomb)
{
	uint8_t animation_bits = 0;

	animation_bits = bomb->animation_flags;
	if ((animation_bits & ANIMATION_MARK) != 0u)
		bomb->flags = OBJECT_SHOWN;
	if (animation_bits & ANIMATION_ENDED)
	{
		bomb->flags = OBJECT_FREE;
		return;
	}
}

/* Puts in bomb_count bombs, the last one in the other list when the first is full; with the boss on the
   floor inside the play area, also puts in an object under it. */
void stage_8_boss_throw_bombs(struct object *boss, uint8_t bomb_count)
{
	uint32_t child_placed = 0;
	int16_t x_place = 0;
	struct object *child = NULL;

	ram.bombs_left = bomb_count;
	do
	{
		spawn_list_2_child(boss, stage_8_boss_throw_child_1, &child, &child_placed);
		if (child_placed == 0u)
		{
			vector_spawn_child(boss, &child, &child_placed, stage_8_boss_throw_child_2);
			return;
		}
	} while (--ram.bombs_left != 0u);
	if (boss->z == 0u)
	{
		x_place = boss->x;
		if (x_place > 0x30 && x_place < 0x1A0 && boss->y > 0x90)
			vector_spawn_child(boss, &child, &child_placed, stage_8_boss_throw_child_3);
	}
}

/* Steps the random number in seed, five times it plus a fixed amount, and returns it. */
uint8_t stage_8_boss_next_random(struct word_variable *seed)
{
	uint16_t previous = 0;

	previous = seed->value;
	seed->value = previous + seed->value + seed->value + seed->value + previous + 0x3711u;
	return seed->value;
}

/* Turns it to the way it moves, starting its animation again (as stage_8_boss_face_motion). */
void stage_8_boss_turn_to_motion(struct object *boss)
{
	uint8_t old_attributes = 0;

	if (boss->x_speed < 0)
	{
		old_attributes = boss->attributes;
		if ((old_attributes & OBJECT_FACES_LEFT) == 0u)
		{
			boss->attributes = old_attributes ^ OBJECT_FACES_LEFT;
			boss->animation |= ANIMATION_RESTART;
		}
		return;
	}
	old_attributes = boss->attributes;
	if ((old_attributes & OBJECT_FACES_LEFT) == 0u)
		return;
	if ((old_attributes & OBJECT_FACES_LEFT) != 0u)
	{
		boss->attributes = old_attributes ^ OBJECT_FACES_LEFT;
		boss->animation |= ANIMATION_RESTART;
		return;
	}
	old_attributes = boss->attributes;
	if ((old_attributes & OBJECT_FACES_LEFT) == 0u)
	{
		boss->attributes = old_attributes ^ OBJECT_FACES_LEFT;
		boss->animation |= ANIMATION_RESTART;
	}
}

/* Its speed: its x and y speeds' sizes added. */
int16_t stage_8_boss_speed(struct object *boss)
{
	int16_t speed = 0, x_speed = 0;
	uint16_t x_speed_size = 0;

	x_speed = boss->x_speed;
	x_speed_size = x_speed < 0 ? -x_speed : x_speed;
	speed = boss->y_speed;
	return (speed < 0 ? -speed : speed) + x_speed_size;
}
