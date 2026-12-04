#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    unsigned level; // Last audible step, 1..10
    bool muted;
    int64_t until;
} Volume;
static inline unsigned audible(Volume v) { return v.muted ? 0 : v.level; }
static inline unsigned packed(Volume v) { return v.level | (v.muted ? 16 : 0); }
static inline Volume restore(unsigned raw) {
    unsigned n=raw&15;
    if(raw>26 || !n || n>10) return (Volume){.level=7};
    return (Volume){.level=n,.muted=(raw&16)!=0};
}
static inline bool volume_key(Volume *v,int key,bool held,int64_t now) {
    if(!v->until && !(held && key==1)) return false;
    v->until=now+3000;
    if(held) {
        if(key==2) v->until=0;
    } else if(key==2) v->muted=!v->muted;
    else if(key==0) {
        unsigned n=audible(*v);
        v->level=n<10?n+1:10;
        v->muted=false;
    } else if(!v->muted) {
        if(v->level==1) v->muted=true;
        else v->level--;
    }
    return true;
}
static inline void volume_tick(Volume *v,int64_t now,bool pressing) {
    if(!pressing && now>=v->until) v->until=0;
}
