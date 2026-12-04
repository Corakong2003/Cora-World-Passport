#include "world.h"
int phase_for(int m) {
    if (m<0 || m>=1440) return UNKNOWN;
    return m<540 || m>=1320 ? REST : m<1080 ? WORK : PLAY;
}
void tick(World *s,int minute,int64_t now) {
    int next=phase_for(minute);
    if(next!=s->phase) {
        s->phase=next; s->effect=STILL; s->action=0; s->dirty=true;
    }
    if(s->effect && now>=s->effect_until) {
        s->effect=s->effect==EAT?JOY:STILL;
        s->effect_until=now+1100;
    }
}
static void edit(World *s,int minute,bool resume) {
    s->view=CLOCK_EDIT; s->resume_pet=resume; s->field=0;
    if(minute<0) minute=12*60;
    s->hour=minute/60; s->minute=minute%60;
}
void input(World *s,int key,bool held,int minute,int64_t now,int *save) {
    *save=-1;
    tick(s,minute,now);
    int d=key==0?-1:1;
    if(held) {
        if(key==2 && s->view!=COVER) {s->view=COVER;s->effect=STILL;s->hint_until=0;}
        else if(key==0 && s->view==COVER) edit(s,minute,false);
        return;
    }
    switch(s->view) {
    case COVER:
        if(key!=2){s->choice^=1;break;}
        s->page=s->action=0;
        if(s->choice && s->phase==UNKNOWN){edit(s,minute,true);break;}
        s->view=s->choice?PET:LETTER;
        if(!s->hinted){s->hint_until=now+2000;s->hinted=true;}
        break;
    case CLOCK_EDIT:
        if(key!=2){
            if(s->field)s->minute=(s->minute-d+60)%60;
            else s->hour=(s->hour-d+24)%24;
        }else if(!s->field)s->field=1;
        else{
            *save=s->hour*60+s->minute;
            s->view=s->resume_pet?PET:COVER;
            if(s->resume_pet&&!s->hinted){s->hint_until=now+2000;s->hinted=true;}
        }
        break;
    case LETTER:
        s->hint_until=0;
        if(key==2 && s->page==3)s->view=COVER;
        else s->page=(s->page+d+4)%4;
        break;
    case PET:
        s->hint_until=0;
        if(s->phase==UNKNOWN){edit(s,minute,true);break;}
        if(s->phase==REST){if(key==2)s->view=COVER;break;}
        if(s->effect)break;
        if(key!=2){s->action=(s->action+d+3)%3;break;}
        if(!s->action){s->effect=EAT;s->dirty=true;}
        else if(s->action==1)s->effect=JOY;
        else{s->effect=s->dirty?CLEANED:EMPTY;s->dirty=false;}
        s->effect_until=now+(s->effect==EAT?1350:1150);
        break;
    }
}
