#ifndef BRIGHTFILTER_H_
#define BRIGHTFILTER_H_
#include "filters/SimpleFilter.h"
#include <string>
#include <cmath>

namespace csci3081{
class BrightFilter: public SimpleFilter{

public:

    BrightFilter() : intensity(50) {}
      
    BrightFilter(int intensity) : intensity(intensity) {}
      
      // Intensity interface
    bool hasIntensity() const { return true; }
      
    int getIntensity() const { return intensity; }
      
    void setIntensity(int value) {
    if (value < 0) {
        intensity = 0;
    } else if (value > 100) {
        intensity = 100;
    } else {
        intensity = value;
    }
    }

protected:
std::string GetGPUCode() const {
    // multiplies all RGB for more or less brigthness, scales from 0.0 to 5. 
    float multiplier = (static_cast<float>(intensity) / 100.0f) * 5.0f;
    std::string strMultiplier = std::to_string(multiplier);
    std::string  code = 
    "aggregateColor *= vec4(" + strMultiplier + ", " + strMultiplier + ", " + strMultiplier + ", 1);\n"//keep alpha the same
    "trackColor *= vec4(" + strMultiplier + ", "+  strMultiplier + ", "+  strMultiplier + ", 1);\n";

    return code;
}

virtual Color applyAtPixel(const Color& color) const override {
    float multiplier = static_cast<float>(intensity) / 100.0f * 5.0f;
    float red = color.red() * multiplier;
    float green = color.green() * multiplier;
    float blue = color.blue() * multiplier;
    return Color(red, green, blue, color.alpha());
  }


private:
  int intensity;
};


} // namespace csci3081

#endif // BRIGHTFILTER_H_

