#include "volume.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Volume v=restore(0);
    assert(audible(v)==7 && !volume_key(&v,1,false,0));
    assert(volume_key(&v,1,true,1000) && audible(v)==7);
    volume_tick(&v,3999,false);assert(v.until);
    volume_tick(&v,4000,true);assert(v.until);
    volume_tick(&v,4000,false);assert(!v.until);
    volume_key(&v,1,true,5000);
    for(int i=0;i<6;i++) volume_key(&v,0,false,5100+i);
    assert(audible(v)==10);
    volume_key(&v,2,false,5200);
    assert(!audible(v) && !audible(restore(packed(v))));
    v=restore(packed(v));assert(!v.until);
    volume_key(&v,1,true,5300);volume_key(&v,2,false,5400);
    assert(audible(v)==10);
    for(int i=0;i<12;i++)volume_key(&v,1,false,5500+i);
    assert(!audible(v));
    volume_key(&v,2,false,5600);assert(audible(v)==1);
    volume_key(&v,2,true,5700);assert(!v.until && audible(v)==1);
    assert(!volume_key(&v,2,false,5800));
    puts("Volume controls and saved state: PASS");
}
