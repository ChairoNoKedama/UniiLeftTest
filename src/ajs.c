#include <zephyr/drivers/adc.h>
#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/logging/log.h>
#include <dt-bindings/zmk/keys.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/usb.h>
#include <zmk/usb_hid.h>
#include <stdlib.h>
LOG_MODULE_REGISTER(ajs_test, LOG_LEVEL_INF);
#define STICK DT_PATH(zephyr_user)
static const struct adc_dt_spec adc_axes[] = {
 ADC_DT_SPEC_GET_BY_IDX(STICK,0), ADC_DT_SPEC_GET_BY_IDX(STICK,1)
};
static const uint32_t keys[] = {0, LEFT, RIGHT, UP, DOWN};
static int held, center[2], count, low[2], high[2], sum[2];
static struct k_work_delayable sampler;
static void change(int next) {
 if (held == next) return;
 if (held) raise_zmk_keycode_state_changed_from_encoded(keys[held], false, k_uptime_get());
 held = next;
 if (held) raise_zmk_keycode_state_changed_from_encoded(keys[held], true, k_uptime_get());
}
static void poll_axes(struct k_work *work) {
 k_work_reschedule(&sampler, K_MSEC(15));
 if (!zmk_usb_is_hid_ready() || zmk_usb_get_status() == USB_DC_SUSPEND) {
  change(0); count=0; return;
 }
 int16_t v[2]={0};
 struct adc_sequence seq={.channels=BIT(0)|BIT(1),.resolution=12,.buffer=v,.buffer_size=sizeof(v)};
 int err=adc_read(adc_axes[0].dev,&seq);
 if(err){change(0); LOG_ERR("ADC %d",err); return;}
 static unsigned tick;
 if(++tick%10==0) LOG_INF("X=%d Y=%d center=%d,%d ready=%d key=%d",v[0],v[1],center[0],center[1],count==48,held);
 if(count<48){
  for(int i=0;i<2;i++){
   low[i]=count?MIN(low[i],v[i]):v[i];
   high[i]=count?MAX(high[i],v[i]):v[i];
   sum[i]=count?sum[i]+v[i]:v[i];
  }
  if(++count==48){
   for(int i=0;i<2;i++){
    if(high[i]-low[i]>120 || low[i]<32 || high[i]>4063){count=0;return;}
    center[i]=sum[i]/48;
   }
  }
  return;
 }
 int x=v[0]-center[0], y=v[1]-center[1];
 int mag=MAX(abs(x),abs(y));
 int next=abs(x)>=abs(y)?(x<0?1:2):(y<0?3:4);
 if(mag>=260) change(next);
 else if(mag<140 || held!=next) change(0);
}
static int start_axes(void){
 for(int i=0;i<2;i++){
  if(!adc_is_ready_dt(&adc_axes[i]))return -ENODEV;
  int err=adc_channel_setup_dt(&adc_axes[i]);
  if(err)return err;
 }
 k_work_init_delayable(&sampler,poll_axes);
 k_work_schedule(&sampler,K_MSEC(300));
 return 0;
}
SYS_INIT(start_axes, APPLICATION, 80);
