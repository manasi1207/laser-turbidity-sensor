// Enclosed optical sensing demo. Default to a low-power LED test source.
// GPIO25 is driver ENABLE only; do not drive a bare laser diode.
#include <Arduino.h>
#include <cstring>
#include "sensor_math.h"
static constexpr uint8_t PINS[4]={32,33,35,34}; // ADC1: 0°, 30°, 90°, 180°
static constexpr int8_t POLARITY[4]={1,1,1,1}; // change only after measuring analog front end
static constexpr uint8_t ENABLE_PIN=25;
static constexpr size_t N=9;
static constexpr uint32_t SAMPLE_INTERVAL_MS=500;
static bool running=false;
static uint32_t nextTime=0,sampleId=0,runStarted=0;
static char command[16];static size_t commandLength=0;static bool invalidCommand=false;
static void emitter(bool enable){digitalWrite(ENABLE_PIN,enable?HIGH:LOW);}
static uint16_t sample(uint8_t pin) {
    uint16_t readings[N];
    for(size_t i=0;i<N;i++){readings[i]=analogRead(pin);delayMicroseconds(350);}
    return sensor::median(readings,N);
}
static void acquire() {
    uint16_t dark[4],light[4];int16_t corr[4];bool valid=true;
    emitter(false);delay(8);
    for(size_t i=0;i<4;i++)dark[i]=sample(PINS[i]);
    emitter(true);delay(8);
    for(size_t i=0;i<4;i++)light[i]=sample(PINS[i]);
    emitter(false); // light source off except for short acquisition window
    for(size_t i=0;i<4;i++){
        corr[i]=sensor::corrected(dark[i],light[i],POLARITY[i]);
        valid=valid&&sensor::usable_dark(dark[i])&&sensor::usable(light[i]);
    }
    Serial.print(++sampleId);Serial.print(',');Serial.print(millis());
    for(size_t i=0;i<4;i++){
        Serial.print(',');Serial.print(dark[i]);Serial.print(',');Serial.print(light[i]);Serial.print(',');Serial.print(corr[i]);
    }
    Serial.print(',');Serial.println(valid?1:0);
}
void setup(){
    pinMode(ENABLE_PIN,OUTPUT);emitter(false);
    Serial.begin(115200);analogReadResolution(12);
    for(uint8_t p:PINS){pinMode(p,INPUT);analogSetPinAttenuation(p,ADC_11db);}
    Serial.println("# Enter RUN (enclosed bench/LED setup only) and STOP to disable.");
    Serial.println("sample_id,ms,dark0,light0,corr0,dark30,light30,corr30,dark90,light90,corr90,dark180,light180,corr180,valid");
}
void loop(){
    while(Serial.available()){
        char c=static_cast<char>(Serial.read());
        if(c=='\r')continue;
        if(c=='\n'){
            command[commandLength]=0;
            if(!invalidCommand&&strcmp(command,"RUN")==0){running=true;runStarted=nextTime=millis();}
            else if(!invalidCommand&&strcmp(command,"STOP")==0){running=false;emitter(false);}
            commandLength=0;invalidCommand=false;
        }else if(!invalidCommand&&commandLength<sizeof(command)-1)command[commandLength++]=c;
        else{running=false;emitter(false);invalidCommand=true;}
    }
    uint32_t now=millis();
    // Time-limited bench acquisition; a fresh RUN is needed after one minute.
    if(running&&static_cast<uint32_t>(now-runStarted)>=60000u){running=false;emitter(false);}
    if(running&&static_cast<int32_t>(now-nextTime)>=0){
        nextTime=now+SAMPLE_INTERVAL_MS;acquire();
    }
}
