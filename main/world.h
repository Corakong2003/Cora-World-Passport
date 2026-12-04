#pragma once
#include <stdbool.h>
#include <stdint.h>
enum { COVER, LETTER, PET, CLOCK_EDIT };
enum { WORK, PLAY, REST, UNKNOWN };
enum { STILL, EAT, JOY, CLEANED, EMPTY };
typedef struct {
    int view, choice, page, phase, action, effect, hour, minute, field;
    bool dirty, hinted, resume_pet;
    int64_t hint_until, effect_until;
} World;
int phase_for(int minute);
void tick(World *s, int minute, int64_t now);
void input(World *s,int key,bool held,int minute,int64_t now,int *save);
