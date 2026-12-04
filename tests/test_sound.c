#include "mixer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv) {
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");
    uint8_t *buf=malloc(BANK_BYTES);
    assert(f && buf && fread(buf,1,BANK_BYTES,f)==BANK_BYTES && fgetc(f)==EOF);
    fclose(f);
    bank=buf;
    for(int id=1;id<S_COUNT;id++) {
        Voice v={.id=id};
        assert(clips[id].offset+clips[id].samples/2<=BANK_BYTES);
        for(unsigned j=0;j<clips[id].samples;j++) {
            int16_t x=sample(&v,false);
            assert(fwrite(&x,2,1,stdout)==1);
        }
        assert(!v.id && !sample(&v,false));
        v=(Voice){.id=id,.pos=clips[id].samples-1};
        sample(&v,true);
        assert(v.id==id && !v.pos && !v.index && !v.value);
    }
    free(buf);
    World a={.view=COVER},b={.view=LETTER};
    assert(music(&a)==S_A && music(&b)==OFF && cue(&a,&b,2)==S_open);
    a=b;b.page=1;assert(cue(&a,&b,1)==S_page && cue(&b,&a,0)==S_prev);
    b.page=3;assert(cue(&a,&b,1)==S_wish);
    a=b=(World){.view=PET,.phase=WORK};
    assert(music(&a)==S_desk);
    b.effect=EAT;assert(cue(&a,&b,2)==S_dry);
    b.effect=JOY;assert(cue(&a,&b,2)==S_pet);
    b.effect=CLEANED;assert(cue(&a,&b,2)==S_sweep);
    b.effect=EMPTY;assert(cue(&a,&b,2)==S_ding);
    b.phase=PLAY;assert(music(&b)==S_C);
    b.phase=REST;assert(music(&b)==S_night && cue(&a,&b,2)==OFF);
    b.view=COVER;assert(cue(&a,&b,2)==S_back);
    return 0;
}
