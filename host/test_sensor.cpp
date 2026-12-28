#include "sensor_math.h"
#include <cassert>
#include <iostream>
int main(){
    uint16_t values[]={100,110,102,4095,99,105,101,108,104};
    assert(sensor::median(values,9)==104);
    assert(sensor::corrected(400,900)==500);
    assert(sensor::corrected(900,400,-1)==500);
    assert(sensor::corrected(900,400)==-500);
    assert(!sensor::usable(0)&&!sensor::usable(4095)&&sensor::usable(2048));
    assert(sensor::usable_dark(0) && !sensor::usable_dark(4095));
    std::cout<<"PASS: median filtering, ambient subtraction, polarity and saturation checks\n";
}
