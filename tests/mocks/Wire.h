#pragma once
#include <cstdint>
#include <cstddef>
#include <string>
#include <sstream>
#include <array>
#include <cassert>
using std::uint8_t; using std::uint16_t; using std::uint32_t; using std::int8_t;
constexpr int D4=4,D5=5,D6=6,D7=7,A0=14,LED_BUILTIN=13;
constexpr int HIGH=1,LOW=0,OUTPUT=1,INPUT_PULLDOWN=2;
inline std::array<int,32> pins{};
inline bool loopback=true, ack=true;
inline uint32_t clock_ms=0;
inline uint16_t adc_value=0;
inline unsigned clock_edges=0;
inline void pinMode(int,int){}
inline void digitalWrite(int pin,int value){
  if(pin==D6 && value==HIGH && pins[pin]==LOW) ++clock_edges;
  pins[pin]=value;
}
inline int digitalRead(int pin){return pin==D5?(loopback?pins[D4]:0):pins[pin];}
inline void delayMicroseconds(unsigned){}
inline void analogReadResolution(int bits){assert(bits==12);}
inline uint16_t analogRead(int pin){assert(pin==A0);return adc_value;}
inline uint32_t millis(){return clock_ms;}
struct MockWire {
  void begin(){}
  void setClock(unsigned hz){assert(hz==100000);}
  void beginTransmission(uint8_t addr){assert(addr==0x3C);}
  void write(uint8_t){}
  void write(const uint8_t*,size_t){}
  int endTransmission(){return ack?0:2;}
};
inline MockWire Wire;
struct MockSerial {
  std::ostringstream stream;
  void begin(unsigned baud){assert(baud==115200);}
  template<class T> void print(T value){stream<<value;}
  template<class T> void println(T value){stream<<value<<'\n';}
  std::string take(){auto s=stream.str();stream.str("");stream.clear();return s;}
};
inline MockSerial Serial;
