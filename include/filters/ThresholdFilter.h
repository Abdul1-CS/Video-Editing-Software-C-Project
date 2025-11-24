#ifndef THRESHOLDFILTER_H_
#define THRESHOLDFILTER_H_

#include "filters/SimpleFilter.h"
#include <iostream>

namespace csci3081 {

class ThresholdFilter : public SimpleFilter {
public:
  ThresholdFilter(int intensity = 50) : intensity(intensity) {}


  // all intensity stuff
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
  // int getThreshold() const { return intensity; }
  // void setThreshold(int intensity) {         
  //   intensity = (std::clamp(intensity, 0, 100)/100)/255;
  // }

  std::string GetGPUCode() const { 
    float val = (intensity/100.0);
    
    std::string code = 
    "if (trackColor.r < " + std::to_string(val) + ") {\n"
    "   trackColor = vec4(0, 0, 0, 0);\n"
    "}\n";

    return code;
  }

protected:
  virtual Color applyAtPixel(const Color& color) const override {
    int luminance = color.getLuminance();
    int thresholdVal = static_cast<int>(intensity * 255 / 100.0f); 

    if (luminance < thresholdVal) {
      return Color(0, 0, 0, 0);
    } else {
      return color;
    }
  }

private:
  int intensity; //0-100 sacled to threshold value
};

} // namespace csci3081

#endif // THRESHOLDFILTER_H_
