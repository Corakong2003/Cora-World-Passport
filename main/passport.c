#include "world.h"
#include "volume.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "sound.h"
#include "screens.h"
#include "bsp_button.h"
#include "bsp_display.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "driver/usb_serial_jtag.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

extern const uint8_t data_start[] asm("_binary_screens_bin_start");
extern const uint8_t data_end[] asm("_binary_screens_bin_end");
static lv_image_dsc_t images[N_IMAGES];
static lv_obj_t *layer[4],*digits;
static int shown[4]={-2,-2,-2,-2};
static World s={.phase=UNKNOWN,.dirty=true};
typedef struct { int key; bool down; int64_t at; } Edge;
static QueueHandle_t queue;
static int pressed=-1;
static int64_t since;
static bool consumed;
static int64_t ms(void){return esp_timer_get_time()/1000;}
static int minute_now(void){
    time_t t=time(NULL);
    return t<1704067200 ? -1 : (int)((t/60+480)%1440);
}
static void set_clock(time_t t){
    struct timeval v={.tv_sec=t};
    if(settimeofday(&v,NULL)==0)
        ESP_LOGI("CORA","CLOCK OK Beijing %02d:%02d phase=%d",minute_now()/60,minute_now()%60,phase_for(minute_now()));
}
// Local USB console accepts only an epoch timestamp. No Wi-Fi credentials needed.
static void poll_clock(void){
    static char line[32]; static size_t n;
    char buf[64]; int count=usb_serial_jtag_read_bytes(buf,sizeof(buf),0);
    for(int i=0;i<count;i++){
        char c=buf[i];
        if(c=='\n'||c=='\r'){
            line[n]=0;
            if(!strcmp(line,"CORA?")) ESP_LOGI("CORA","WORLD 1 ready minute=%d phase=%d view=%d heap=%lu",minute_now(),phase_for(minute_now()),s.view,(unsigned long)xPortGetFreeHeapSize());
            if(n==15 && !strncmp(line,"TIME ",5) && strspn(line+5,"0123456789")==10){
                time_t t=strtoll(line+5,NULL,10);
                if(t>=1704067200LL && t<4102444800LL)set_clock(t);
            }
            n=0;
        }else if(n<sizeof(line)-1)line[n++]=c;
    }
}
static void on_key(bsp_btn_t key,bsp_btn_ev_t ev,void *unused){
    (void)unused;
    if(ev!=BSP_BTN_PRESS && ev!=BSP_BTN_RELEASE)return;
    Edge e={key,ev==BSP_BTN_PRESS,ms()};
    xQueueSend(queue,&e,0);
}
static Volume volume;
static nvs_handle_t prefs;
static void load_volume(void){
    uint8_t raw=0;
    esp_err_t err=nvs_flash_init();
    if(err==ESP_OK) err=nvs_open("cora_sound",NVS_READWRITE,&prefs);
    if(err==ESP_OK) err=nvs_get_u8(prefs,"level",&raw);
    if(err!=ESP_OK && err!=ESP_ERR_NVS_NOT_FOUND)
        ESP_LOGW("CORA","Volume storage: %s",esp_err_to_name(err));
    volume=restore(raw);
    sound_level(audible(volume));
    ESP_LOGI("CORA","Volume %u%% muted=%d",10*audible(volume),volume.muted);
}
static bool long_key(void){
    return pressed==1 || pressed==2 || (pressed==0 && !volume.until && s.view==COVER);
}
static void dispatch(bool held,int64_t now){
    unsigned old=packed(volume);
    if(volume_key(&volume,pressed,held,now)){
        if(old!=packed(volume)){
            sound_level(audible(volume));
            esp_err_t err=nvs_set_u8(prefs,"level",packed(volume));
            if(err==ESP_OK) err=nvs_commit(prefs);
            if(err!=ESP_OK) ESP_LOGW("CORA","Volume save: %s",esp_err_to_name(err));
            ESP_LOGI("CORA","Volume %u%% muted=%d",10*audible(volume),volume.muted);
        }
        return;
    }
    int save;
    tick(&s,minute_now(),now);
    World before=s;
    input(&s,pressed,held,minute_now(),now,&save);
    if(save>=0){
        // The offline editor only needs time of day. Keep a valid date if known.
        time_t t=time(NULL);
        if(t<1704067200)t=1767225600;
        set_clock(((t+28800)/86400)*86400+save*60-28800);
    }
    tick(&s,minute_now(),now);
    sound_update(music(&s),cue(&before,&s,pressed));
    ESP_LOGI("CORA","key=%d held=%d view=%d page=%d action=%d",pressed,held,s.view,s.page,s.action);
}
static void edge(Edge e){
    if(e.down){if(pressed<0){pressed=e.key;since=e.at;consumed=false;}}
    else if(e.key==pressed){
        if(!consumed)dispatch(e.at-since>=1000 && long_key(),e.at);
        pressed=-1;
    }
}
static void show(int level,int index,int x,int y){
    if(shown[level]==index)return;
    shown[level]=index;
    lv_obj_t *o=layer[level];
    if(index<0){lv_obj_add_flag(o,LV_OBJ_FLAG_HIDDEN);return;}
    lv_image_set_src(o,&images[index]);
    lv_obj_set_pos(o,x,y);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_HIDDEN);
}
extern const uint8_t vol_data[] asm("_binary_volume_bin_start");
extern const uint8_t vol_end[] asm("_binary_volume_bin_end");
static lv_image_dsc_t art[12];
static lv_obj_t *panel,*badge;
static void volume_ui(lv_obj_t *root){
    unsigned off=0;
    for(int i=0;i<12;i++){
        unsigned w=i==11?32:196,h=i==11?28:130,size=1024+w*h;
        art[i]=(lv_image_dsc_t){.header={.magic=LV_IMAGE_HEADER_MAGIC,.cf=LV_COLOR_FORMAT_I8,
            .w=w,.h=h,.stride=w},.data_size=size,.data=vol_data+off};
        off+=size;
    }
    if(off!=(unsigned)(vol_end-vol_data))abort();
    badge=lv_image_create(root);
    lv_image_set_src(badge,&art[11]);
    lv_obj_set_pos(badge,202,6);
    panel=lv_image_create(root);
    lv_obj_set_pos(panel,22,95);
}
static void paint_volume(void){
    static int previous=-1;
    int state=audible(volume)+(volume.until?16:0);
    if(state==previous)return;
    previous=state;
    if(volume.muted)lv_obj_remove_flag(badge,LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(badge,LV_OBJ_FLAG_HIDDEN);
    if(volume.until){
        lv_image_set_src(panel,&art[audible(volume)]);
        lv_obj_remove_flag(panel,LV_OBJ_FLAG_HIDDEN);
    }else lv_obj_add_flag(panel,LV_OBJ_FLAG_HIDDEN);
}
static void init_ui(void){
    for(int i=0;i<N_IMAGES;i++){
        unsigned w=frames[i].w,h=frames[i].h;
        bool rgb=i==HOME0||i==HOME1;
        unsigned stride=rgb?w*2:w, size=stride*h+(rgb?0:1024);
        if(frames[i].offset+size>(size_t)(data_end-data_start))abort();
        images[i]=(lv_image_dsc_t){.header={.magic=LV_IMAGE_HEADER_MAGIC,.cf=rgb?LV_COLOR_FORMAT_RGB565:LV_COLOR_FORMAT_I8,
            .w=w,.h=h,.stride=stride},.data_size=size,.data=data_start+frames[i].offset};
    }
    lv_obj_t *root=lv_screen_active();
    lv_obj_remove_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    for(int i=0;i<4;i++)layer[i]=lv_image_create(root);
    digits=lv_label_create(root);
    volume_ui(root);
    lv_obj_set_style_text_font(digits,&lv_font_montserrat_20,0);
    lv_obj_set_style_text_color(digits,lv_color_hex(0x174d62),0);
    lv_obj_add_flag(digits,LV_OBJ_FLAG_HIDDEN);
}
static void paint(int64_t now){
    int base=HOME0+s.choice,bar=-1;
    if(s.view==LETTER)base=LETTER0+s.page;
    if(s.view==CLOCK_EDIT)base=TIME0+s.field;
    if(s.view==PET){
        if(s.phase==REST||s.phase==UNKNOWN)base=SLEEP;
        else{
            int offset=s.phase==PLAY?GIDLE-WIDLE:0;
            bar=WBAR0+offset+s.action;
            int pose=WIDLE+s.dirty+(now%3900<175?2:0);
            if(s.effect==EAT)pose=WFEED;
            if(s.effect==JOY)pose=WHAPPY+s.dirty;
            if(s.effect==CLEANED)pose=WCLEAN;
            if(s.effect==EMPTY)pose=WEMPTY;
            base=pose+offset;
        }
    }
    show(0,base,0,0);show(1,bar,0,237);
    show(2,now<s.hint_until && s.view!=COVER?HINT:-1,0,12);
    int64_t age=now-since;
    paint_volume();
    bool progress=!volume.until && !consumed && age>=180 && (pressed==1 || (pressed==2 && s.view!=COVER));
    show(3,progress?STAR0+(int)(age/200)%5:-1,104,12);
    static int last=-1;
    int value=s.view==CLOCK_EDIT?s.hour*60+s.minute:-1;
    if(last!=value){
        last=value;
        if(value<0)lv_obj_add_flag(digits,LV_OBJ_FLAG_HIDDEN);
        else{
            lv_label_set_text_fmt(digits,"%02d:%02d",s.hour,s.minute);
            lv_obj_align(digits,LV_ALIGN_TOP_MID,0,135);
            lv_obj_remove_flag(digits,LV_OBJ_FLAG_HIDDEN);
        }
    }
}
void app_main(void){
    load_volume();
    queue=xQueueCreate(24,sizeof(Edge));
    if(!queue)abort();
    // IDF 5.5 nonblocking stdin cannot see incoming bytes without the RX driver.
    // Keep normal console output and poll the driver queue without blocking UI.
    usb_serial_jtag_driver_config_t cfg=USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    bool usb=usb_serial_jtag_is_driver_installed() || usb_serial_jtag_driver_install(&cfg)==ESP_OK;
    ESP_ERROR_CHECK(bsp_display_init());
    if(!bsp_lvgl_init() || !bsp_lvgl_lock(1000))abort();
    init_ui();paint(ms());bsp_lvgl_unlock();
    bsp_display_backlight(80);
    sound_start();
    sound_update(music(&s),S_hello);
    ESP_ERROR_CHECK(bsp_button_init(on_key,NULL));
    ESP_LOGI("CORA","WORLD 1 ready usb=%d",usb);
    for(;;){
        volume_tick(&volume,ms(),pressed>=0);
        if(usb)poll_clock();
        Edge e;
        if(xQueueReceive(queue,&e,pdMS_TO_TICKS(25)))edge(e);
        int64_t now=ms();
        if(pressed>=0&&!consumed&&now-since>=1000&&long_key()){
            dispatch(true,now);consumed=true;
        }
        tick(&s,minute_now(),now);
        sound_update(music(&s),OFF);
        if(bsp_lvgl_lock(100)){paint(now);bsp_lvgl_unlock();}
    }
}
