#include <iostream>
#include <stdexcept>
#include "../wokwi/sketch.ino"
unsigned count=0;
void check(bool pred,const char* label){
  if(!pred) throw std::runtime_error(label);
  std::cout<<"PASS "<<++count<<" | "<<label<<'\n';
}
void sample(uint16_t adc,bool spi,bool oled,const char* state,int mv,const char* label){
  adc_value=adc; loopback=spi; ack=oled; clock_ms+=500;
  auto old=clock_edges; loop();
  std::string want=std::to_string(clock_ms)+","+std::to_string(adc)+","+std::to_string(mv)+","+(spi?"1":"0")+","+(oled?"1":"0")+","+state+"\n";
  bool alarm=std::string(state)!="NORMAL";
  check(Serial.take()==want && pins[LED_BUILTIN]==alarm &&
        clock_edges-old==16 && pins[D6]==LOW && pins[D7]==HIGH,label);
}
int main(){
  setup();
  check(Serial.take()=="ms,adc,millivolts,spi_ok,oled_ok,state\n","CSV header");
  loop(); check(Serial.take().empty(),"500 ms scheduler suppresses early sample");
  sample(0,true,true,"NORMAL",0,"ADC zero");
  sample(4095,true,true,"ALERT",3300,"ADC full scale");
  sample(2048,true,true,"ALERT",1650,"Hysteresis retains alarm in deadband");
  sample(1900,true,true,"NORMAL",1531,"Alarm clears at lower threshold");
  sample(2048,true,true,"NORMAL",1650,"Hysteresis retains normal in deadband");
  sample(2199,true,true,"NORMAL",1772,"One count below upper threshold");
  sample(2200,true,true,"ALERT",1773,"Alarm sets at upper threshold");
  sample(4095,false,true,"FAULT",3300,"SPI fault overrides alarm");
  sample(4095,true,true,"ALERT",3300,"SPI recovery restores alert");
  sample(0,false,true,"FAULT",0,"SPI fault overrides normal");
  sample(0,true,true,"NORMAL",0,"SPI recovery restores normal");
  sample(0,true,false,"FAULT",0,"I2C NACK reported as fault (mock)");
  sample(0,true,true,"NORMAL",0,"I2C ACK recovery (mock telemetry)");
  lastSample=UINT32_MAX-250; clock_ms=249; adc_value=0;
  loop(); check(Serial.take()=="249,0,0,1,1,NORMAL\n","Millis rollover scheduling");
  std::cout<<count<<" checks passed\n";
}
