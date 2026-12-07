#include "mixer.h"
#include <stdatomic.h>
static atomic_int requested_gain;
void sound_level(unsigned step) {
    // Q12 gain. Step 7 retains the approved mix at the existing codec setting.
    static const int levels[]={0,410,650,1030,1460,2060,2900,4096,4720,5450,6300};
    atomic_store(&requested_gain,levels[step>10?10:step]);
}
#include "bsp_audio.h"
#include "esp_partition.h"
#include "esp_rom_crc.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

typedef struct {int bg, fx;} Command;
static QueueHandle_t commands;

void sound_update(int background,int effect) {
    static int last=-1;
    if (!commands || (last==background && !effect)) return;
    last=background;
    Command c={background,effect};
    xQueueOverwrite(commands,&c);
}

static void player(void *unused) {
    const esp_partition_t *p=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,0x40,"music");
    esp_partition_mmap_handle_t handle;
    const void *data;
    if (!p || esp_partition_mmap(p,0,BANK_BYTES,ESP_PARTITION_MMAP_DATA,&data,&handle)!=ESP_OK ||
        esp_rom_crc32_le(0,data,BANK_BYTES)!=BANK_CRC) {
        ESP_LOGE("CORA","Sound bank missing or corrupt");
        vTaskDelete(NULL);
        return;
    }
    bank=data;
    if (bsp_audio_init()!=ESP_OK || bsp_audio_set_format(24000,16,1)!=ESP_OK) {
        ESP_LOGE("CORA","Audio init failed");
        vTaskDelete(NULL);
        return;
    }
    bsp_audio_set_volume(72);
    ESP_LOGI("CORA","Winter 07 B+B audio ready, 24000 Hz");
    Voice bg={0},fx={0};
    int gain=0,tail=0,fade=0,master=0;
    Command c;
    for (;;) {
        if (xQueueReceive(commands,&c,0)==pdTRUE) {
            if (bg.id!=c.bg) {bg=(Voice){.id=c.bg};gain=0;}
            fx=(Voice){.id=c.fx};
            fade=240;
        }
        int desired=atomic_load(&requested_gain);
        int target=fx.id?180:750;
        if (fx.id==S_hello) target=0;
        int16_t pcm[240];
        for (int i=0;i<240;i++) {
            if (gain<target && !(i%6)) gain++;
            if (gain>target) gain--;
            int music_sample=fx.id==S_hello?0:sample(&bg,true);
            int x=music_sample*gain/1000+sample(&fx,false)*9/10;
            if (fade) {x=(tail*fade+x*(240-fade))/240;fade--;}
            if(i==239) tail=x;
            int diff=desired-master;
            master+=diff>3?3:diff<-3?-3:diff;
            x=x*master/4096;
            pcm[i]=x>32767?32767:x<-32768?-32768:x;
        }

        if (bsp_audio_write(pcm,sizeof pcm)!=ESP_OK) {
            ESP_LOGE("CORA","Audio write failed");
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    }
}
void sound_start(void) {
    commands=xQueueCreate(1,sizeof(Command));
    if (!commands || xTaskCreate(player,"sound",6144,NULL,4,NULL)!=pdPASS)
        ESP_LOGE("CORA","Cannot start audio task");
}
