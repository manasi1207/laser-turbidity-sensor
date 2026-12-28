#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H
#include <stdint.h>
#include <string>
#include <sstream>
constexpr int INPUT=0,OUTPUT=1,HIGH=1,LOW=0,ADC_11db=3;
extern bool mockEmitter;
extern unsigned long mockTime;
extern unsigned int mockReads;
extern unsigned int mockEnableCount;
inline void pinMode(uint8_t,int){}
inline void digitalWrite(uint8_t pin,int level){if(pin==25){mockEmitter=level==HIGH;if(mockEmitter)mockEnableCount++;}}
inline void analogReadResolution(int){}
inline void analogSetPinAttenuation(uint8_t,int){}
inline int analogRead(uint8_t){++mockReads;return mockEmitter?700:100;}
inline void delay(unsigned long ms){mockTime+=ms;}
inline void delayMicroseconds(unsigned int){}
inline unsigned long millis(){return mockTime;}
struct MockSerial{
    std::string input;
    std::ostringstream out;
    void begin(int){}
    int available(){return static_cast<int>(input.size());}
    int read(){char c=input.front();input.erase(input.begin());return c;}
    template<typename T>void print(T v){out<<v;}
    template<typename T>void println(T v){out<<v<<'\n';}
};
extern MockSerial Serial;
#endif
