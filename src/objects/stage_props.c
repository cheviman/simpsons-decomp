/**
 *    Name:        objects/stage_props.c
 *    Description: Krustyland's doors and booths, props, the cemetery's pieces
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    29-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the kind 9E object. */
uint16_t moe_spawner_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = moe_spawner_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x50u;
	state = object->state;
	object->state = state + 1u;
	moe_spawner_wait();
	return setup;
}

/* Does nothing once the object has been put in. */
void moe_spawner_wait(void)
{
}

/* Once the camera reaches 0190, puts in bank 18's list 1 type 22 object beside it. */
struct object *moe_spawner_put_in_object(struct object *object, struct object *child)
{
	uint32_t carry = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t state = 0;

	if (ram.camera_x < 0x190u)
		return child;
	leftover_y = moe_spawner_object_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &child, &ignored16_2, &carry);
	state = object->state;
	object->state = state + 1u;
	return child;
}

/* Sets up the kind AC object. */
uint16_t burger_eater_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = burger_eater_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x10u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Does nothing until something moves the object to its next step. */
void burger_eater_wait(void)
{
}

/* Drops a piece of food and shows its next animation. */
struct object *burger_eater_drop_food(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *food = NULL;
	uint8_t state = 0;

	object->flags = 0x80u;
	leftover_y = burger_eater_drop_food_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &food, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		burger_eater_done();
		return food;
	}
	object->animation = 0x82u;
	state = object->state;
	object->state = state + 1u;
	burger_eater_done();
	return food;
}

/* Does nothing after the food is dropped. */
void burger_eater_done(void)
{
}

/* Sets up the kind AB object, good for three hits. */
uint16_t drink_vendor_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = drink_vendor_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x10u;
	object->drink_vendor.let_outs_left = 3u;
	state = object->state;
	object->state = state + 1u;
	return setup;
}

/* Waits until a player hits it, then shows its hit animation. */
void drink_vendor_wait_hit(struct object *object)
{
	uint8_t state = 0;

	if ((object->flags & 0x20u) != 0u)
	{
		object->flags = 0x80u;
		object->animation = 0x82u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When the hit animation ends, lets out bank 16's list 1 type 01 object; after the third it stays still. */
struct object *drink_vendor_let_out(struct object *object, struct object *child)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	uint8_t animation_flags = 0, child_out = 0, let_outs_left = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return child;
	object->drink_vendor.child_out = 0u;
	leftover_y = drink_vendor_let_out_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &child, &ignored16_2, &slot_found);
	if (slot_found)
	{
		object->parent = ADDRESS(child);
		child_out = object->drink_vendor.child_out;
		object->drink_vendor.child_out = child_out + 1u;
	}
	object->timer = 0x40u;
	object->animation = 0x81u;
	let_outs_left = object->drink_vendor.let_outs_left;
	object->drink_vendor.let_outs_left = let_outs_left - 1u;
	if (let_outs_left != 1u)
	{
		state = object->state;
		object->state = state + 1u;
		return child;
	}
	object->animation = 0x80u;
	object->state = 5u;
	return child;
}

/* Waits until the object it let out reaches its second step. */
uint16_t drink_vendor_wait_child(struct object *object, uint16_t states)
{
	struct object *child = NULL;
	uint8_t child_out = 0, state = 0, state_2 = 0, state_3 = 0;
	struct object *parent = NULL;

	child_out = object->drink_vendor.child_out;
	if (child_out == 0u)
	{
		state = object->state;
		object->state = state + 1u;
		return states;
	}
	parent = OBJECT(object->parent);
	child = parent;
	state_2 = child->state;
	if (state_2 == 2u)
	{
		state_3 = object->state;
		object->state = state_3 + 1u;
		object->drink_vendor.child_out = 0u;
	}
	return ADDRESS(child);
}

/* Rests 64 frames, then waits for the next hit. */
void drink_vendor_rest(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
	{
		drink_vendor_done();
		return;
	}
	object->flags = 0xC0u;
	object->state = 1u;
	drink_vendor_done();
}

/* Does nothing (the step after its last hit). */
void drink_vendor_done(void)
{
}

/* Sets up a Krustyland door: its wait, its list of releases and the object it lets out. */
uint16_t krustyland_door_start(struct object *object)
{
	uint16_t door_release = 0, krustyland_door = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t wait = 0, trigger_at_x = 0, releases = 0, players = 0;

	setup = krustyland_door_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x20u;
	parameter = object->parameter;
	krustyland_door = krustyland_doors_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	wait = (((uint32_t)KRUSTYLAND_DOOR(krustyland_door)->wait << 8u) | KRUSTYLAND_DOOR(krustyland_door)->trigger_x);
	object->timer = wait >> 8;
	trigger_at_x = (wait & 0xFFu) << 4;
	object->krustyland_door.trigger_x = trigger_at_x;
	releases = KRUSTYLAND_DOOR(krustyland_door)->releases;
	door_release = releases;
	object->krustyland_door.release = door_release;
	players = (((uint32_t)DOOR_RELEASE(door_release - 0x2u)->players << 8u) | DOOR_RELEASE(door_release - 0x2u)->wait);
	object->krustyland_door.released_object = players;
	object->krustyland_door.list_ended = 0u;
	state = object->state;
	object->state = state + 1u;
	leftover_y = door_release;
	return krustyland_door;
}

/* Waits until the camera reaches 04E0. */
void krustyland_door_wait_camera(struct object *object)
{
	uint8_t state = 0;

	if (ram.camera_x >= 0x4E0u)
	{
		state = object->state;
		object->state = state + 1u;
	}
}

/* After its wait, with at most 4 enemies about, opens (sound 1400) and lets out its object if enough
   players play. */
struct object *krustyland_door_open(struct object *object, struct object *released_child)
{
	uint32_t carry = 0;
	uint8_t players_needed = 0, timer = 0;
	uint16_t command = 0, ignored16 = 0, release = 0;
	uint8_t timer_2 = 0, enemies = 0, list_ended = 0, state = 0, state_2 = 0;
	uint16_t release_2 = 0, players = 0, released_object = 0;

	timer_2 = object->timer;
	object->timer = timer_2 - 1u;
	if (timer_2 != 1u)
		return released_child;
	enemies = io_read8(enemies_present);
	if (enemies > 4u)
	{
		object->timer = 1u;
		return released_child;
	}
	command = 0x1400u;
	vector_queue_sound(command);
	object->animation = 0xA3u;
	release_2 = object->krustyland_door.release;
	release = release_2;
	leftover_y = release;
	players = (((uint32_t)DOOR_RELEASE(release)->players << 8u) | DOOR_RELEASE(release)->wait);
	timer = (uint8_t)players;
	players_needed = (uint8_t)(players >> 8);
	if ((int16_t)players < 0)
	{
		list_ended = object->krustyland_door.list_ended;
		object->krustyland_door.list_ended = list_ended + 1u;
		state = object->state;
		object->state = state + 1u;
		return released_child;
	}
	object->timer = timer;
	release += 2u;
	object->krustyland_door.release = release;
	if (players_needed < ram.player_count)
	{
		released_object = object->krustyland_door.released_object;
		leftover_y = released_object;
		vector_spawn_child(object, &release, &released_child, &ignored16, &carry);
	}
	state_2 = object->state;
	object->state = state_2 + 1u;
	leftover_y = release;
	return released_child;
}

/* When the door has opened, waits 96 frames; after its last release it goes away. */
void krustyland_door_opened(struct object *object)
{
	uint8_t animation_flags = 0, state = 0, list_ended = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
	{
		state = object->state;
		object->state = state + 1u;
		object->krustyland_door.open_time = 0x60u;
		list_ended = object->krustyland_door.list_ended;
		if (list_ended != 0u)
			object->flags = 0u;
	}
}

/* After the wait, closes the door (animation A4). */
void krustyland_door_close(struct object *object)
{
	uint8_t open_time = 0, state = 0;

	open_time = object->krustyland_door.open_time;
	object->krustyland_door.open_time = open_time - 1u;
	if (open_time == 1u)
	{
		object->animation = 0xA4u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When the door has closed, waits for the next release. */
void krustyland_door_closed(struct object *object)
{
	uint8_t animation_flags = 0;

	animation_flags = object->animation_flags;
	if (animation_flags & 1u)
		object->state = 2u;
}

/* Sets up the kind B2 object with the bear (bank 17's kind A2) beside it. */
struct object *caged_gorilla_leaper_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, setup = 0;
	struct object *parent = NULL;
	uint8_t state = 0;

	setup = caged_gorilla_leaper_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->shadow_player = 0x40u;
	object->attributes = 0x10u;
	leftover_y = caged_gorilla_leaper_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &parent, &ignored16_2, &slot_found);
	if (slot_found == 0u)
	{
		object->state = 6u;
		caged_gorilla_leaper_idle();
		return parent;
	}
	object->parent = ADDRESS(parent);
	state = object->state;
	object->state = state + 1u;
	return parent;
}

/* Does nothing (when there was no slot for its bear). */
void caged_gorilla_leaper_idle(void)
{
}

/* When its bear starts off, leaps away with sound 5C00. */
struct object *caged_gorilla_leaper_jump(struct object *object)
{
	uint16_t command = 0;
	struct object *object_2 = NULL;
	uint8_t state = 0, state_2 = 0;
	struct object *parent = NULL;

	parent = OBJECT(object->parent);
	object_2 = parent;
	state = object_2->state;
	if (state != 3u)
		return object_2;
	command = 0x5C00u;
	vector_queue_sound(command);
	object->floor_z = 0u;
	object->x_speed = 0x80;
	object->y_speed = -0x100;
	object->z_speed = 0x600;
	object->timer = 0x10u;
	state_2 = object->state;
	object->state = state_2 + 1u;
	return object_2;
}

/* Falls; on landing plays sound 5D00 and stops. */
void caged_gorilla_leaper_fall(struct object *object)
{
	uint32_t landed = 0;
	uint16_t command = 0, ignored16 = 0;
	uint8_t timer = 0, state = 0;

	vector_apply_gravity(object, &ignored16, &landed);
	if (landed == 0u)
	{
		timer = object->timer;
		object->timer = timer - 1u;
		if (timer == 1u)
			object->animation = 0x84u;
		return;
	}
	command = 0x5D00u;
	vector_queue_sound(command);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = 0xC0u;
	object->timer = 0x20u;
	state = object->state;
	object->state = state + 1u;
}

/* Hurts the enemies it lands on for a frame. */
void caged_gorilla_leaper_crash(struct object *object)
{
	uint8_t state = 0;

	object->flags = 0x80u;
	object->attack = 0x14u;
	state = object->state;
	object->state = state + 1u;
	check_hits_with_enemies(object);
}

/* Waits 32 frames after landing. */
void caged_gorilla_leaper_wait(struct object *object)
{
	uint8_t timer = 0, state = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->timer = 0x10u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* Blinks for 16 frames and goes away. */
void caged_gorilla_leaper_vanish(struct object *object)
{
	uint8_t timer = 0;

	object->flags ^= 0x84u;
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
		object->flags = 0u;
}

/* Sets a prop up by its spawn's state: its kind, animation, attributes and the x it goes away at. */
uint16_t prop_start(struct object *object)
{
	uint16_t prop = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t kind = 0, attributes = 0, leave_at_x = 0;

	setup = prop_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	parameter = object->parameter;
	prop = props_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	kind = (((uint32_t)PROP(prop)->kind << 8u) | PROP(prop)->animation);
	object->kind = (uint8_t)(kind >> 8u);
	object->animation = (uint8_t)kind;
	attributes = (((uint32_t)PROP(prop)->attributes << 8u) | PROP(prop)->leave_x);
	object->attributes = attributes >> 8;
	leave_at_x = (attributes & 0xFFu) << 4;
	object->prop.leave_x = leave_at_x;
	state = object->state;
	object->state = state + 1u;
	return prop;
}

/* Takes the prop away once the scroll brings it left of its x. */
void prop_leave(struct object *object)
{
	uint16_t screen_x = 0, leave_x = 0;

	screen_x = object->x;
	leave_x = object->prop.leave_x;
	if (screen_x < leave_x)
		object->flags = 0u;
}

/* Sets up the kind AA object of stage 8. */
uint16_t poster_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = poster_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->flags = 0x80u;
	object->attributes = 0x10u;
	state = object->state;
	object->state = state + 1u;
	poster_idle();
	return setup;
}

/* Does nothing. */
void poster_idle(void)
{
}

/* Sets up the kind AA object of stage 7; the first puts in its pair ahead of it. */
struct object *poster_pair_start(struct object *object)
{
	uint32_t slot_found = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0;
	struct object *u = NULL;
	uint8_t state = 0, parameter = 0;

	u = OBJECT(poster_pair_setup_ADDRESS);
	vector_object_setup(object, ADDRESS(u));
	object->flags = 0x80u;
	state = object->state;
	object->state = state + 1u;
	parameter = object->parameter;
	if (parameter != 0u)
	{
		object->attributes = 0x10u;
		object->animation = 0x84u;
		object->z = 0u;
		return u;
	}
	object->attributes = 0x20u;
	leftover_y = poster_pair_child_ADDRESS;
	vector_spawn_child(object, &ignored16, &u, &ignored16_2, &slot_found);
	return u;
}

/* Takes the object away near the screen's left edge. */
void poster_pair_leave(struct object *object)
{
	uint16_t screen_x = 0;

	screen_x = object->x;
	if (X_BETWEEN(screen_x, PAST_LEFT(0x40), PAST_LEFT(0x20)))
		object->flags = 0u;
}

/* Sets up the kind CB object, good for three hits. */
uint16_t bleeding_gums_murphy_start(struct object *object)
{
	uint16_t setup = 0;
	uint8_t state = 0;

	setup = bleeding_gums_murphy_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x60u;
	object->bleeding_gums_murphy.hits_left = 3u;
	state = object->state;
	object->state = state + 1u;
	bleeding_gums_murphy_done();
	return setup;
}

/* Does nothing after its third hit. */
void bleeding_gums_murphy_done(void)
{
}

/* Waits until a player hits it, then shows its hit animation. */
void bleeding_gums_murphy_wait_hit(struct object *object)
{
	uint8_t state = 0;

	if ((object->flags & 0x20u) != 0u)
	{
		object->flags = 0x80u;
		object->animation = 0x81u;
		state = object->state;
		object->state = state + 1u;
	}
}

/* When the hit animation ends, rests; after the third hit it stays as it is. */
void bleeding_gums_murphy_hit_end(struct object *object)
{
	uint8_t animation_flags = 0, hits_left = 0, state = 0;

	animation_flags = object->animation_flags;
	if ((animation_flags & 1u) == 0u)
		return;
	object->timer = 0x80u;
	object->animation = 0x80u;
	hits_left = object->bleeding_gums_murphy.hits_left;
	object->bleeding_gums_murphy.hits_left = hits_left - 1u;
	if (hits_left != 1u)
	{
		state = object->state;
		object->state = state + 1u;
		return;
	}
	object->state = 4u;
}

/* Rests 128 frames, then waits for the next hit. */
void bleeding_gums_murphy_rest(struct object *object)
{
	uint8_t timer = 0;

	timer = object->timer;
	object->timer = timer - 1u;
	if (timer == 1u)
	{
		object->flags = 0xC0u;
		object->state = 1u;
	}
}

/* Sets up the flung kind D1 piece: its x and height speeds by its spawn's state. */
uint16_t dream_ball_fling_start(struct object *object)
{
	uint16_t dream_ball_fling = 0, setup = 0;
	uint8_t parameter = 0, state = 0;
	uint16_t x_speed = 0, z_speed = 0;

	setup = dream_ball_fling_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->attributes = 0x10u;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	object->flags = 0x90u;
	parameter = object->parameter;
	dream_ball_fling = dream_ball_flings_ADDRESS + (uint8_t)(((parameter & 3u) << 1) << 1);
	x_speed = DREAM_BALL_FLING(dream_ball_fling)->x_speed;
	object->x_speed = x_speed;
	z_speed = DREAM_BALL_FLING(dream_ball_fling)->z_speed;
	object->z_speed = z_speed;
	object->timer = 0x40u;
	state = object->state;
	object->state = state + 1u;
	return dream_ball_fling;
}

/* Shrinks the piece as it flies; after 64 frames it vanishes with sound 2000. */
void dream_ball_fling_shrink(struct object *object)
{
	uint16_t command = 0, zoom_x = 0;
	uint8_t timer = 0;
	uint16_t zoom_x_2 = 0;

	object->flags = 0x90u;
	zoom_x_2 = (((uint32_t)object->zoom_x << 8u) | object->zoom_y);
	zoom_x = zoom_x_2 - 0x101u;
	if (zoom_x >= 0x1010u)
	{
		object->zoom_x = (uint8_t)(zoom_x >> 8u);
		object->zoom_y = (uint8_t)zoom_x;
	}
	timer = object->timer;
	object->timer = timer - 1u;
	if (timer != 1u)
		return;
	command = 0x2000u;
	vector_queue_sound(command);
	object->flags = 0u;
}

/* Sets a cemetery piece up at x 009A, with the height and animation its spawn's state picks. */
uint16_t cemetery_piece_start(struct object *object)
{
	uint16_t cemetery_piece = 0, setup = 0;
	uint8_t parameter = 0, animation = 0, state = 0;
	uint16_t z = 0;

	setup = cemetery_piece_setup_ADDRESS;
	vector_object_setup(object, setup);
	object->x = 0x9Au;
	parameter = object->parameter;
	cemetery_piece = cemetery_pieces_ADDRESS + (int8_t)(((uint32_t)parameter << 1) << 1);
	z = CEMETERY_PIECE(cemetery_piece)->z;
	object->z = z;
	animation = CEMETERY_PIECE(cemetery_piece)->animation;
	object->animation = animation;
	object->attributes = 0x20u;
	state = object->state;
	object->state = state + 1u;
	cemetery_piece_bob(object);
	return cemetery_piece;
}

/* Moves the piece up and down with the stage's vertical speed (48E2). */
void cemetery_piece_bob(struct object *object)
{
	object->z_speed = ram.cemetery_scroll_speed;
}
