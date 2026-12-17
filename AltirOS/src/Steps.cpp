#include <Arduino.h>
#include <Wire.h>
#include "bosch/bma423.h"

static uint16_t read05(uint8_t addr,uint8_t reg,uint8_t *out,uint16_t n){
 Wire.beginTransmission(addr);
 Wire.write(reg);
 if(Wire.endTransmission(false)||Wire.requestFrom(addr,size_t(n))!=n)return BMA4_E_FAIL;
 for(uint16_t i=0;i<n;i++)out[i]=Wire.read();
 return BMA4_OK;
}
static uint16_t write05(uint8_t addr,uint8_t reg,uint8_t *data,uint16_t n){
 Wire.beginTransmission(addr);
 Wire.write(reg);
 size_t sent=Wire.write(data,n);
 return Wire.endTransmission()||sent!=n?BMA4_E_FAIL:BMA4_OK;
}
static bool init05(uint8_t addr){
 bma4_dev d{};
 d.dev_addr=addr;d.interface=BMA4_I2C_INTERFACE;
 d.bus_read=read05;d.bus_write=write05;d.delay=[](uint32_t n){delay(n);};d.read_write_len=8;
 uint8_t cmd=BMA4_RESET_ADDR;
 if(write05(addr,BMA4_RESET_SET_MASK,&cmd,1))return false;
 delay(20);
 if(bma423_init(&d)||bma423_write_config_file(&d))return false;
 bma4_accel_config setup{};
 setup.odr=BMA4_OUTPUT_DATA_RATE_100HZ;setup.range=BMA4_ACCEL_RANGE_2G;
 setup.bandwidth=BMA4_ACCEL_NORMAL_AVG4;setup.perf_mode=BMA4_CONTINUOUS_MODE;
 if(bma4_set_accel_config(&setup,&d)||bma4_set_accel_enable(BMA4_ENABLE,&d))return false;
 bma423_axes_remap axes{};
 axes.x_axis=1;axes.y_axis=0;axes.z_axis=2;
 axes.x_axis_sign=axes.y_axis_sign=axes.z_axis_sign=1;
 return !bma423_set_remap_axes(&axes,&d)&&!bma423_feature_enable(BMA423_STEP_CNTR,BMA4_ENABLE,&d);
}
// The BMA keeps counting between ESP32 wakes. Never reload its configuration on a normal wake.
bool sampleSteps05(uint8_t &addr,uint32_t &steps,bool &restarted){
 if(!addr){
  for(uint8_t a:{0x18,0x19}){
   uint8_t id=0;
   if(!read05(a,0,&id,1)&&id==BMA423_CHIP_ID){addr=a;break;}
  }
  if(!addr)return false;
  restarted=true;
 }
 uint8_t status=0;
 if(read05(addr,BMA4_INTERNAL_STAT,&status,1))return false;
 if(restarted||(status&15)!=BMA4_ASIC_INITIALIZED){
  restarted=true;
  if(!init05(addr)){addr=0;return false;}
 }
 uint8_t bytes[4];
 if(read05(addr,BMA4_STEP_CNT_OUT_0_ADDR,bytes,4))return false;
 steps=uint32_t(bytes[0])|(uint32_t(bytes[1])<<8)|(uint32_t(bytes[2])<<16)|(uint32_t(bytes[3])<<24);
 return steps!=UINT32_MAX;
}
