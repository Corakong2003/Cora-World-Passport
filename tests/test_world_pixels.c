#include "lvgl.h"
#include "screens.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
static unsigned short fb[320][240],buf[40][240];
static void flush(lv_display_t*d,const lv_area_t*a,uint8_t*p){
 for(int y=a->y1;y<=a->y2;y++){int n=(a->x2-a->x1+1)*2;memcpy(&fb[y][a->x1],p,n);p+=n;}
 lv_display_flush_ready(d);
}
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);
 unsigned char *data=malloc(size);assert(fread(data,1,size,f)==size);fclose(f);
 lv_init();lv_display_t*d=lv_display_create(240,320);lv_display_set_color_format(d,LV_COLOR_FORMAT_RGB565);
 lv_display_set_buffers(d,buf,NULL,sizeof(buf),LV_DISPLAY_RENDER_MODE_PARTIAL);lv_display_set_flush_cb(d,flush);
 lv_obj_t*o=lv_image_create(lv_screen_active());static lv_image_dsc_t imgs[N_IMAGES];
 for(int i=0;i<N_IMAGES;i++){
  int w=frames[i].w,h=frames[i].h,rgb=i<2;unsigned char*p=data+frames[i].offset;
  imgs[i]=(lv_image_dsc_t){.header={.magic=LV_IMAGE_HEADER_MAGIC,.cf=rgb?LV_COLOR_FORMAT_RGB565:LV_COLOR_FORMAT_I8,.w=w,.h=h,.stride=w*(1+rgb)},.data_size=rgb?w*h*2:1024+w*h,.data=p};
  lv_image_set_src(o,imgs+i);lv_obj_set_pos(o,0,0);lv_obj_invalidate(o);lv_refr_now(d);
  int bad=0;
  for(int j=0;j<w*h;j++){
   unsigned char*c=rgb?p:p+4*p[1024+j];
   unsigned expected=rgb?((unsigned short*)p)[j]:((c[2]>>3)<<11)|((c[1]>>2)<<5)|(c[0]>>3);
   if(fb[j/w][j%w]!=expected)bad++;
  }
  if(bad){fprintf(stderr,"frame %d: %d incorrect pixels\n",i,bad);return 1;}
 }
 printf("LVGL RGB565: all %d frames matched\n",N_IMAGES);
}
