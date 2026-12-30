/**
 *    Name:        objects/stage_props.c
 *    Description: Krustyland's doors and booths, props, the cemetery's pieces
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (arcade, Konami 1991): the game's 053248 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up Moe's spawner object. */
void moe_spawner_start(struct object *object)
{
	vector_object_setup(object, moe_spawner_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->state++;
	moe_spawner_wait();
}

/* Does nothing once the object has been put in. */
void moe_spawner_wait(void)
{
}

/* Once the camera reaches 400 pixels, puts in its object beside it. */
void moe_spawner_put_in_object(struct object *object)
{
	struct object *child = NULL;
	uint32_t slot_found = 0;

	if (ram.camera_x < 0x190u)
		return;
	vector_spawn_child(object, &child, &slot_found, moe_spawner_object_child);
	object->state++;
}

/* Sets up the burger eater. */
void burger_eater_start(struct object *object)
{
	vector_object_setup(object, burger_eater_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
}

/* Does nothing until something moves the object to its next step. */
void burger_eater_wait(void)
{
}

/* Drops a piece of food and shows its next animation. */
void burger_eater_drop_food(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *food = NULL;

	object->flags = OBJECT_SHOWN;
	vector_spawn_child(object, &food, &slot_found, burger_eater_drop_food_child);
	if (slot_found == 0u)
	{
		burger_eater_done();
		return;
	}
	object->animation = ANIMATION_RESTART | 2u;
	object->state++;
	burger_eater_done();
}

/* Does nothing after the food is dropped. */
void burger_eater_done(void)
{
}

/* Sets up the drink vendor, good for three hits. */
void drink_vendor_start(struct object *object)
{
	vector_object_setup(object, drink_vendor_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->drink_vendor.let_outs_left = 3u;
	object->state++;
}

/* Waits until a player hits it, then shows its hit animation. */
void drink_vendor_wait_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 2u;
		object->state++;
	}
}

/* When the hit animation ends, lets out an object; after the third one the vendor stays still. */
void drink_vendor_let_out(struct object *object)
{
	struct object *child = NULL;
	uint32_t slot_found = 0;

	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->drink_vendor.child_out = 0u;
	vector_spawn_child(object, &child, &slot_found, drink_vendor_let_out_child);
	if (slot_found)
	{
		object->parent = ADDRESS(child);
		object->drink_vendor.child_out++;
	}
	object->timer = 0x40u;
	object->animation = ANIMATION_RESTART | 1u;
	if (--object->drink_vendor.let_outs_left != 0u)
	{
		object->state++;
		return;
	}
	object->animation = ANIMATION_RESTART;
	object->state = DRINK_VENDOR_DONE;
}

/* Waits until the object it let out reaches its second step. */
void drink_vendor_wait_child(struct object *object)
{
	struct object *child = NULL;

	if (object->drink_vendor.child_out == 0u)
	{
		object->state++;
		return;
	}
	child = OBJECT(object->parent);
	if (child->state == 2u)
	{
		object->state++;
		object->drink_vendor.child_out = 0u;
	}
}

/* Rests 64 frames, then waits for the next hit. */
void drink_vendor_rest(struct object *object)
{
	if (--object->timer != 0u)
	{
		drink_vendor_done();
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = DRINK_VENDOR_WAIT_HIT;
	drink_vendor_done();
}

/* Does nothing (the step after its last hit). */
void drink_vendor_done(void)
{
}

/* Sets up a Krustyland door: its wait, its list of releases and the object it lets out. */
void krustyland_door_start(struct object *object)
{
	const struct krustyland_door *krustyland_door = NULL;

	vector_object_setup(object, krustyland_door_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	krustyland_door = &krustyland_doors[object->parameter];
	object->timer = krustyland_door->wait;
	object->krustyland_door.trigger_x = krustyland_door->trigger_x << 4;
	object->krustyland_door.release = krustyland_door->releases;
	object->krustyland_door.released_object = ((DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release - 0x2u)->players << 8) | DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release - 0x2u)->wait);
	object->krustyland_door.list_ended = 0u;
	object->state++;
}

/* Waits until the camera reaches 1,248 pixels. */
void krustyland_door_wait_camera(struct object *object)
{
	if (ram.camera_x >= 0x4E0u)
		object->state++;
}

/* After its wait, with at most 4 enemies about, opens with a sound and lets out its object if enough
   players play. */
void krustyland_door_open(struct object *object)
{
	struct object *released_child = NULL;
	uint32_t slot_found = 0;
	uint8_t players_needed = 0;

	if (--object->timer != 0u)
		return;
	if (ram.enemies_present > 4u)
	{
		object->timer = 1u;
		return;
	}
	vector_queue_sound(SOUND_BIG_DOOR);
	object->animation = ANIMATION_RESTART | 0x23u;
	players_needed = DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release)->players;
	if ((players_needed & 0x80u) != 0u)
	{
		object->krustyland_door.list_ended++;
		object->state++;
		return;
	}
	object->timer = DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release)->wait;
	object->krustyland_door.release += 2u;
	if (players_needed < ram.player_count)
		vector_spawn_child(object, &released_child, &slot_found, DATA_OF(FAT_GOONS_DATA, struct child_object, object->krustyland_door.released_object));
	object->state++;
}

/* When the door has opened, waits 96 frames; after its last release it goes away. */
void krustyland_door_opened(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state++;
		object->krustyland_door.open_time = 0x60u;
		if (object->krustyland_door.list_ended != 0u)
			object->flags = OBJECT_FREE;
	}
}

/* After the wait, closes the door. */
void krustyland_door_close(struct object *object)
{
	if (--object->krustyland_door.open_time == 0u)
	{
		object->animation = ANIMATION_RESTART | 0x24u;
		object->state++;
	}
}

/* When the door has closed, waits for the next release. */
void krustyland_door_closed(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state = KRUSTYLAND_DOOR_OPEN;
}

/* Sets up the caged gorilla with its bear beside it; with no free slot for the bear it just stays idle. */
void caged_gorilla_leaper_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *parent = NULL;

	vector_object_setup(object, caged_gorilla_leaper_setup);
	object->flags = OBJECT_SHOWN;
	object->shadow_player = OF_NO_PLAYER;
	object->attributes = OBJECT_PRIORITY_1;
	vector_spawn_child(object, &parent, &slot_found, caged_gorilla_leaper_child);
	if (slot_found == 0u)
	{
		object->state = CAGED_GORILLA_LEAPER_IDLE;
		caged_gorilla_leaper_idle();
		return;
	}
	object->parent = ADDRESS(parent);
	object->state++;
}

/* Does nothing (when there was no slot for its bear). */
void caged_gorilla_leaper_idle(void)
{
}

/* When its bear starts off, leaps away with a sound. */
void caged_gorilla_leaper_jump(struct object *object)
{
	struct object *partner_bear = NULL;

	partner_bear = OBJECT(object->parent);
	if (partner_bear->state != 3u)
		return;
	vector_queue_sound(SOUND_GORILLA_LEAPS);
	object->floor_z = 0;
	object->x_speed = 0x80;
	object->y_speed = -0x100;
	object->z_speed = 0x600;
	object->timer = 0x10u;
	object->state++;
}

/* Falls; on landing plays a sound and stops. */
void caged_gorilla_leaper_fall(struct object *object)
{
	if (vector_apply_gravity(object) == 0u)
	{
		if (--object->timer == 0u)
			object->animation = ANIMATION_RESTART | 4u;
		return;
	}
	vector_queue_sound(SOUND_GORILLA_LANDS);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->timer = 0x20u;
	object->state++;
}

/* Hurts the enemies it lands on for a frame. */
void caged_gorilla_leaper_crash(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attack = HIT_KNOCK_BACK;
	object->state++;
	check_hits_with_enemies(object);
}

/* Waits 32 frames after landing. */
void caged_gorilla_leaper_wait(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->timer = 0x10u;
		object->state++;
	}
}

/* Blinks for 16 frames and goes away. */
void caged_gorilla_leaper_vanish(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0u)
		object->flags = OBJECT_FREE;
}

/* Sets a prop up by its spawn's state: its kind, animation, attributes and the x it goes away at. */
void prop_start(struct object *object)
{
	const struct prop *prop = NULL;

	vector_object_setup(object, prop_setup);
	object->flags = OBJECT_SHOWN;
	prop = &props[object->parameter];
	object->kind = prop->kind;
	object->animation = prop->animation;
	object->attributes = prop->attributes;
	object->prop.leave_x = prop->leave_x << 4;
	object->state++;
}

/* Takes the prop away once the scroll brings it left of its x. */
void prop_leave(struct object *object)
{
	if (object->x < object->prop.leave_x)
		object->flags = OBJECT_FREE;
}

/* Sets up a poster of stage 8. */
void poster_start(struct object *object)
{
	vector_object_setup(object, poster_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
	poster_idle();
}

/* Does nothing. */
void poster_idle(void)
{
}

/* Sets up a poster of stage 7; the first one puts in its pair ahead of it. */
void poster_pair_start(struct object *object)
{
	uint32_t slot_found = 0;
	struct object *pair = NULL;

	vector_object_setup(object, poster_pair_setup);
	object->flags = OBJECT_SHOWN;
	object->state++;
	if (object->parameter != 0u)
	{
		object->attributes = OBJECT_PRIORITY_1;
		object->animation = ANIMATION_RESTART | 4u;
		object->z = 0;
		return;
	}
	object->attributes = OBJECT_PRIORITY_2;
	vector_spawn_child(object, &pair, &slot_found, poster_pair_child);
}

/* Takes the object away near the screen's left edge. */
void poster_pair_leave(struct object *object)
{
	if (X_BETWEEN(object->x, PAST_LEFT(0x40), PAST_LEFT(0x20)))
		object->flags = OBJECT_FREE;
}

/* Sets up Bleeding Gums Murphy, good for three hits. */
void bleeding_gums_murphy_start(struct object *object)
{
	vector_object_setup(object, bleeding_gums_murphy_setup);
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->bleeding_gums_murphy.hits_left = 3u;
	object->state++;
	bleeding_gums_murphy_done();
}

/* Does nothing after its third hit. */
void bleeding_gums_murphy_done(void)
{
}

/* Waits until a player hits it, then shows its hit animation. */
void bleeding_gums_murphy_wait_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) != 0u)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1u;
		object->state++;
	}
}

/* When the hit animation ends, rests; after the third hit it stays as it is. */
void bleeding_gums_murphy_hit_end(struct object *object)
{
	if ((object->animation_flags & ANIMATION_ENDED) == 0u)
		return;
	object->timer = 0x80u;
	object->animation = ANIMATION_RESTART;
	if (--object->bleeding_gums_murphy.hits_left != 0u)
	{
		object->state++;
		return;
	}
	object->state = BLEEDING_GUMS_MURPHY_DONE;
}

/* Rests 128 frames, then waits for the next hit. */
void bleeding_gums_murphy_rest(struct object *object)
{
	if (--object->timer == 0u)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = BLEEDING_GUMS_MURPHY_WAIT_HIT;
	}
}

/* Sets up a flung piece of the dreamland boss's balls, its x and height speeds picked by its parameter. */
void dream_ball_fling_start(struct object *object)
{
	const struct dream_ball_fling *dream_ball_fling = NULL;

	vector_object_setup(object, dream_ball_fling_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->zoom_x = 0x60u;
	object->zoom_y = 0x60u;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	dream_ball_fling = &dream_ball_flings[object->parameter & 3u];
	object->x_speed = dream_ball_fling->x_speed;
	object->z_speed = dream_ball_fling->z_speed;
	object->timer = 0x40u;
	object->state++;
}

/* Shrinks the piece as it flies; after 64 frames it vanishes with a sound. */
void dream_ball_fling_shrink(struct object *object)
{
	uint8_t zoom = 0;

	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	zoom = object->zoom_x - 1u;
	if (zoom >= 0x10u)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	if (--object->timer != 0u)
		return;
	vector_queue_sound(SOUND_THUD);
	object->flags = OBJECT_FREE;
}

/* Sets a cemetery piece up at x 154, with the height and animation its parameter picks. */
void cemetery_piece_start(struct object *object)
{
	const struct cemetery_piece *cemetery_piece = NULL;

	vector_object_setup(object, cemetery_piece_setup);
	object->x = 0x9Au;
	cemetery_piece = &cemetery_pieces[object->parameter];
	object->z = cemetery_piece->z;
	object->animation = cemetery_piece->animation;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
	cemetery_piece_bob(object);
}

/* Moves the piece up and down with the cemetery's vertical scroll speed. */
void cemetery_piece_bob(struct object *object)
{
	object->z_speed = ram.cemetery_scroll_speed;
}
