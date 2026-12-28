#include "Arduino.h"
#include <cassert>
#include <iostream>
bool mockEmitter=false;
unsigned long mockTime=0;
unsigned int mockReads=0,mockEnableCount=0;
MockSerial Serial;
void setup();
void loop();
int main(){
    setup();loop();
    assert(!mockEmitter&&mockReads==0);
    Serial.input="RUN\n";loop();
    assert(mockReads==4*9*2&&mockEnableCount==1&&!mockEmitter);
    assert(Serial.out.str().find(",100,700,600,100,700,600,100,700,600,100,700,600,1")!=std::string::npos);
    Serial.input="STOP\n";mockTime+=1000;loop();
    assert(mockEnableCount==1&&!mockEmitter);
    Serial.input="an-overlong-command-RUN\n";loop();
    assert(mockEnableCount==1&&!mockEmitter);
    Serial.input="RUN\n";loop();assert(mockEnableCount==2&&!mockEmitter);
    mockTime+=61000;loop();assert(mockEnableCount==2&&!mockEmitter);
    std::cout<<"PASS: mocked full firmware; safe idle, RUN/STOP, CSV and session timeout\n";
}
