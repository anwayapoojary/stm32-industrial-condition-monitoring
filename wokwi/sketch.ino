#include <Wire.h>

const uint8_t OLED = 0x3C;
// Software SPI mode 0: D4 MOSI, D5 MISO, D6 SCK, D7 CS.
const uint8_t MOSI_PIN=D4, MISO_PIN=D5, SCK_PIN=D6, CS_PIN=D7;
uint8_t spiTransfer(uint8_t out) {
  uint8_t in=0;
  for(int8_t bit=7;bit>=0;--bit) {
    digitalWrite(MOSI_PIN,(out >> bit)&1);
    delayMicroseconds(5); digitalWrite(SCK_PIN,HIGH);
    in=(in<<1)|digitalRead(MISO_PIN);
    delayMicroseconds(5); digitalWrite(SCK_PIN,LOW);
  }
  return in;
}
bool spiSelfTest() {
  digitalWrite(CS_PIN,LOW);
  uint8_t a=spiTransfer(0xA5), b=spiTransfer(0x5A);
  digitalWrite(CS_PIN,HIGH);
  return a==0xA5 && b==0x5A;
}
const uint16_t ALARM_ON = 2200, ALARM_OFF = 1900;
bool alarmState = false, oledReady = false;
uint32_t lastSample = 0;

// Compact 5-column glyphs for the status display.
const char alphabet[] = "0123456789ACDELMNORTV: .IFU";
const uint8_t font[][5] = {
 {62,81,73,69,62},{0,66,127,64,0},{66,97,81,73,70},
 {33,65,69,75,49},{24,20,18,127,16},{39,69,69,69,57},
 {60,74,73,73,48},{1,113,9,5,3},{54,73,73,73,54},
 {6,73,73,41,30},{126,17,17,17,126},{62,65,65,65,34},
 {127,65,65,34,28},{127,73,73,73,65},{127,64,64,64,64},
 {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},
 {127,9,25,41,70},{1,1,127,1,1},{31,32,64,32,31},
 {0,54,54,0,0},{0,0,0,0,0},{0,96,96,0,0},{0,65,127,65,0},{127,9,9,9,1},{63,64,64,64,63}
};

void cmd(uint8_t b) {
  Wire.beginTransmission(OLED); Wire.write(0); Wire.write(b);
  Wire.endTransmission();
}
void line(uint8_t page, const char *s) {
  uint8_t buf[128] = {0};
  uint8_t col = 0;
  while (*s && col <= 122) {
    const char *p = alphabet;
    while (*p && *p != *s) ++p;
    if (*p) for (uint8_t i=0;i<5;++i) buf[col+i]=font[p-alphabet][i];
    col += 6; ++s;
  }
  cmd(0xB0 | page); cmd(0x00); cmd(0x10);
  for (uint8_t i=0;i<128;i+=16) {
    Wire.beginTransmission(OLED); Wire.write(0x40);
    Wire.write(buf+i,16); Wire.endTransmission();
  }
}
void digits(char *p,uint16_t n) {
  for (int8_t i=3;i>=0;--i) {p[i]='0'+n%10; n/=10;}
}
void setup() {
  Serial.begin(115200);
  pinMode(MOSI_PIN,OUTPUT); pinMode(MISO_PIN,INPUT_PULLDOWN);
  pinMode(SCK_PIN,OUTPUT); pinMode(CS_PIN,OUTPUT);
  digitalWrite(SCK_PIN,LOW); digitalWrite(CS_PIN,HIGH);
  analogReadResolution(12); pinMode(LED_BUILTIN, OUTPUT);
  Wire.begin(); Wire.setClock(100000);
  Wire.beginTransmission(OLED); oledReady=(Wire.endTransmission()==0);
  Serial.println("ms,adc,millivolts,spi_ok,oled_ok,state");
  if (oledReady) {
    const uint8_t init[]={0xAE,0xD5,0x80,0xA8,0x3F,0xD3,0,0x40,
      0x8D,0x14,0x20,0x02,0xA1,0xC8,0xDA,0x12,0x81,0x7F,
      0xD9,0xF1,0xDB,0x40,0xA4,0xA6,0xAF};
    for (uint8_t b:init) cmd(b);
    for (uint8_t i=0;i<8;i++) line(i,"");
    line(0,"CONDITION MONITOR");
  }
}
void loop() {
  uint32_t now=millis();
  if(now-lastSample<500) return;
  lastSample=now;
  uint16_t adc=analogRead(A0);
  uint16_t mv=((uint32_t)adc*3300+2047)/4095;
  if(adc>=ALARM_ON) alarmState=true;
  else if(adc<=ALARM_OFF) alarmState=false;
  bool spiOK=spiSelfTest();
  Wire.beginTransmission(OLED); bool displayOK=(Wire.endTransmission()==0);
  bool fault=!spiOK || !displayOK;
  digitalWrite(LED_BUILTIN,(alarmState||fault)?HIGH:LOW);
  const char *state=fault?"FAULT":alarmState?"ALERT":"NORMAL";
  char raw[]="ADC: 0000"; digits(raw+5,adc);
  char volts[]="V: 0.000"; volts[3]='0'+mv/1000;
  volts[5]='0'+(mv/100)%10; volts[6]='0'+(mv/10)%10; volts[7]='0'+mv%10;
  Serial.print(now); Serial.print(','); Serial.print(adc); Serial.print(',');
  Serial.print(mv); Serial.print(','); Serial.print(spiOK); Serial.print(',');
  Serial.print(displayOK); Serial.print(','); Serial.println(state);
  if(oledReady && displayOK) {line(2,raw); line(4,volts); line(6,state);}
}
