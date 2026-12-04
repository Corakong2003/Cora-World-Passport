#include "world.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 World s={0};int save;
 assert(phase_for(-1)==UNKNOWN && phase_for(0)==REST && phase_for(539)==REST);
 assert(phase_for(540)==WORK && phase_for(1079)==WORK && phase_for(1080)==PLAY);
 assert(phase_for(1319)==PLAY && phase_for(1320)==REST && phase_for(1439)==REST);
 #define KEY(k,h,m,t) input(&s,k,h,m,t,&save)
 KEY(2,0,600,0);assert(s.view==LETTER && s.hint_until==2000);
 KEY(0,0,600,1);assert(s.page==3);KEY(2,0,600,2);assert(s.view==COVER);
 KEY(1,0,600,3);KEY(2,0,600,4);assert(s.view==PET);
 KEY(2,0,600,5);assert(s.effect==EAT);tick(&s,600,1200);assert(s.effect==EAT);tick(&s,600,1355);assert(s.effect==JOY);
 KEY(2,1,600,1380);assert(s.view==COVER && !s.effect);
 KEY(2,0,1319,1400);KEY(0,0,1319,1500);KEY(2,0,1319,1600);assert(s.effect==CLEANED && !s.dirty);
 tick(&s,1320,1700);KEY(1,0,1320,1750);assert(!s.effect && !s.action);
 KEY(2,0,1320,1800);assert(s.view==COVER);
 KEY(2,0,-1,1900);assert(s.view==CLOCK_EDIT);KEY(0,0,-1,1910);KEY(2,0,-1,1920);KEY(1,0,-1,1930);KEY(2,0,-1,1940);assert(save==839 && s.view==PET);
 puts("Cora navigation, clock and care: PASS");
}
