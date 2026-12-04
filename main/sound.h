#pragma once
#include "world.h"
enum Track { OFF, S_A, S_desk, S_C, S_night, S_hello, S_pop, S_enter, S_back,
             S_open, S_page, S_prev, S_wish, S_dry, S_pet, S_sweep, S_ding, S_COUNT };
int music(const World *w);
int cue(const World *before, const World *after, int key);
void sound_level(unsigned step);
void sound_start(void);
void sound_update(int background, int effect);
