#pragma once
#include "sound.h"
#include "sound_bank.h"
typedef struct {int id, value, index; unsigned pos;} Voice;
static const uint8_t *bank;

// IMA ADPCM, high nibble first, matching audioop.lin2adpcm.
static int sample(Voice *v, bool loop) {
    static const int delta[]={-1,-1,-1,-1,2,4,6,8};
    static const int steps[]={
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,
        55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,
        279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,
        1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,
        3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,
        11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
    if (!v->id) return 0;
    unsigned p=v->pos++;
    int b=bank[clips[v->id].offset+p/2];
    int n=(p&1)?b&15:b>>4, s=steps[v->index];
    int d=(s>>3)+((n&4)?s:0)+((n&2)?s>>1:0)+((n&1)?s>>2:0);
    int x=v->value+((n&8)?-d:d);
    v->value=x=x>32767?32767:x<-32768?-32768:x;
    int i=v->index+delta[n&7];
    v->index=i<0?0:i>88?88:i;
    if (v->pos==clips[v->id].samples) *v=(Voice){.id=loop?v->id:OFF};
    return x;
}
