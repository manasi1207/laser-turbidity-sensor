#ifndef SENSOR_MATH_H
#define SENSOR_MATH_H
#include <stdint.h>
#include <stddef.h>
namespace sensor {
constexpr int ADC_MAX=4095;
constexpr int ADC_MARGIN=8;
// Median filter mutates its sample buffer. Caller supplies n>0.
inline uint16_t median(uint16_t *samples,size_t n) {
    for(size_t i=1;i<n;i++){
        uint16_t x=samples[i];size_t j=i;
        while(j>0&&samples[j-1]>x){samples[j]=samples[j-1];--j;}
        samples[j]=x;
    }
    return n?samples[n/2]:0;
}
inline bool usable(uint16_t v){return v>ADC_MARGIN && v<ADC_MAX-ADC_MARGIN;}
inline bool usable_dark(uint16_t v){return v<ADC_MAX-ADC_MARGIN;}
inline int16_t corrected(uint16_t dark,uint16_t light,int8_t polarity=1) {
    return static_cast<int16_t>((static_cast<int32_t>(light)-dark)*(polarity<0?-1:1));
}
}
#endif
