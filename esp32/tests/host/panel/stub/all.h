#pragma once
#include <pthread.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include <sched.h>
typedef int esp_err_t; typedef int BaseType_t; typedef unsigned TickType_t;
#define ESP_OK 0
#define ESP_ERROR_CHECK(x) assert((x)==0)
#define pdTRUE 1
#define pdFALSE 0
#define portMAX_DELAY 0xffffffffu
#define pdMS_TO_TICKS(x) (x)
#define IRAM_ATTR
typedef struct { pthread_mutex_t m; pthread_cond_t c; int n, max; } sem_t_, *SemaphoreHandle_t;
static SemaphoreHandle_t mksem(int max){ SemaphoreHandle_t s=calloc(1,sizeof *s); pthread_mutex_init(&s->m,0); pthread_cond_init(&s->c,0); s->max=max; return s; }
#define xSemaphoreCreateBinary() mksem(1)
static void xSemaphoreGive(SemaphoreHandle_t s){ pthread_mutex_lock(&s->m); if(s->n<s->max) s->n++; else { fprintf(stderr,"GIVE OF A FULL SEMAPHORE\n"); } pthread_cond_broadcast(&s->c); pthread_mutex_unlock(&s->m); }
static void xSemaphoreGiveFromISR(SemaphoreHandle_t s, int *w){ xSemaphoreGive(s); }
static int xSemaphoreTake(SemaphoreHandle_t s, TickType_t t){ pthread_mutex_lock(&s->m); while(!s->n) pthread_cond_wait(&s->c,&s->m); s->n--; pthread_mutex_unlock(&s->m); return 1; }
typedef struct { sem_t_ *note; void (*f)(void*); void *a; } task_t, *TaskHandle_t;
static __thread TaskHandle_t me_;
static void *task_run(void *p){ me_=p; me_->f(me_->a); return 0; }
static int xTaskCreatePinnedToCore(void (*f)(void*), const char *n, int st, void *a, int pr, TaskHandle_t *h, int core){ TaskHandle_t t=calloc(1,sizeof *t); t->note=mksem(1<<30); t->f=f; t->a=a; *h=t; pthread_t th; pthread_create(&th,0,task_run,t); return 1; }
static void xTaskNotifyGive(TaskHandle_t t){ xSemaphoreGive(t->note); }
static int ulTaskNotifyTake(int clr, TickType_t w){ xSemaphoreTake(me_->note,w); if(clr){ pthread_mutex_lock(&me_->note->m); me_->note->n=0; pthread_mutex_unlock(&me_->note->m);} return 1; }
static void vTaskDelay(int t){ usleep(t*1000/50); }
#define taskYIELD() sched_yield()
int64_t esp_timer_get_time(void);
#define ESP_LOGI(...)
#define ESP_LOGE(...)
#define MALLOC_CAP_DMA 0
#define MALLOC_CAP_INTERNAL 0
#define MALLOC_CAP_SPIRAM 0
#define MALLOC_CAP_8BIT 0
#define heap_caps_malloc(n,c) malloc(n)
#define heap_caps_calloc(a,b,c) calloc(a,b)
#define heap_caps_free free
/* gpio, ledc */
#define GPIO_NUM(n) n
enum { GPIO_NUM_0,GPIO_NUM_1,GPIO_NUM_2,GPIO_NUM_3,GPIO_NUM_4,GPIO_NUM_5,GPIO_NUM_6,GPIO_NUM_7,GPIO_NUM_8,GPIO_NUM_9,GPIO_NUM_10,GPIO_NUM_11,GPIO_NUM_12,GPIO_NUM_13,GPIO_NUM_14,GPIO_NUM_15,GPIO_NUM_47=47 };
typedef struct { uint64_t pin_bit_mask; int mode; } gpio_config_t; enum { GPIO_MODE_OUTPUT }; static void gpio_config(gpio_config_t *g){} static void gpio_set_level(int p,int v){}
typedef struct { int speed_mode,duty_resolution,timer_num,freq_hz,clk_cfg; } ledc_timer_config_t; typedef struct { int gpio_num,speed_mode,channel,timer_sel,duty; } ledc_channel_config_t;
enum { LEDC_LOW_SPEED_MODE,LEDC_TIMER_13_BIT,LEDC_TIMER_0,LEDC_AUTO_CLK,LEDC_CHANNEL_0,LEDC_FADE_NO_WAIT };
#define ledc_timer_config(x)
#define ledc_channel_config(x)
#define ledc_fade_func_install(x)
#define ledc_set_duty(...)
#define ledc_update_duty(...)
#define ledc_set_fade_with_time(...)
#define ledc_fade_start(...)
/* spi + esp_lcd: a model of the panel */
#define SPI2_HOST 1
#define SPI_DMA_CH_AUTO 0
#define SPICOMMON_BUSFLAG_QUAD 0
typedef struct { int sclk_io_num,data0_io_num,data1_io_num,data2_io_num,data3_io_num,max_transfer_sz,flags; } spi_bus_config_t; static int max_sz; static int spi_bus_initialize(int h,spi_bus_config_t *b,int d){ max_sz=b->max_transfer_sz; return 0; }
typedef void *esp_lcd_panel_io_handle_t; typedef int esp_lcd_panel_io_event_data_t; typedef void *esp_lcd_spi_bus_handle_t;
typedef struct { int cs_gpio_num,dc_gpio_num,spi_mode,pclk_hz,trans_queue_depth,lcd_cmd_bits,lcd_param_bits; bool (*on_color_trans_done)(esp_lcd_panel_io_handle_t,esp_lcd_panel_io_event_data_t*,void*); void *user_ctx; struct { int quad_mode; } flags; } esp_lcd_panel_io_spi_config_t;
static uint16_t gram[360*360]; static int wx1,wx2,wy1,wy2; static bool (*done_cb_)(esp_lcd_panel_io_handle_t,esp_lcd_panel_io_event_data_t*,void*);
static struct { const uint16_t *p; size_t n; int x1,x2,y1,y2; } job; static pthread_mutex_t jm=PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t jc=PTHREAD_COND_INITIALIZER; static int jobs; static int slow;
static void *dma(void *a){ for(;;){ pthread_mutex_lock(&jm); while(!jobs) pthread_cond_wait(&jc,&jm); pthread_mutex_unlock(&jm); const int w=job.x2-job.x1+1; if(slow) usleep(slow); assert(job.n==(size_t)w*(job.y2-job.y1+1)*2);
  for(size_t i=0;i<job.n/2;i++) gram[(job.y1+i/w)*360+job.x1+i%w]=job.p[i]; pthread_mutex_lock(&jm); jobs=0; pthread_cond_broadcast(&jc); pthread_mutex_unlock(&jm); done_cb_(0,0,0); } }
static void drain(void){ pthread_mutex_lock(&jm); while(jobs) pthread_cond_wait(&jc,&jm); pthread_mutex_unlock(&jm); }
static __thread int in_io; static int io_users; 
static int esp_lcd_new_panel_io_spi(void *b, esp_lcd_panel_io_spi_config_t *c, void **io){ done_cb_=c->on_color_trans_done; pthread_t t; pthread_create(&t,0,dma,0); *io=(void*)1; return 0; }
static int enter(void){ int u=__atomic_add_fetch(&io_users,1,__ATOMIC_SEQ_CST); if(u!=1) { fprintf(stderr,"TWO TASKS ON THE WIRE\n"); exit(3);} return 0; }
static void leave(void){ __atomic_sub_fetch(&io_users,1,__ATOMIC_SEQ_CST); }
static int esp_lcd_panel_io_tx_param(void *io, int cmd, const void *d, size_t n){ enter(); drain(); const uint8_t *b=d; int c=cmd>>8&255; if(c==0x2A){wx1=b[0]<<8|b[1];wx2=b[2]<<8|b[3];} if(c==0x2B){wy1=b[0]<<8|b[1];wy2=b[2]<<8|b[3];} leave(); return 0; }
static size_t sent_b; static int sent_n;
static int esp_lcd_panel_io_tx_color(void *io, int cmd, const void *d, size_t n){ enter(); drain(); assert(n<=(size_t)max_sz); assert(!(wx1&1)&&(wx2&1)&&!(wy1&1)&&(wy2&1)); sent_b+=n; sent_n++; job.p=d; job.n=n; job.x1=wx1; job.x2=wx2; job.y1=wy1; job.y2=wy2; pthread_mutex_lock(&jm); jobs=1; pthread_cond_broadcast(&jc); pthread_mutex_unlock(&jm); leave(); return 0; }
