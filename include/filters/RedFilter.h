#ifndef REDFILTER_H_
#define REDFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class RedFilter : public SimpleFilter {

public:
  RedFilter() : intensity(50) {}

  RedFilter(int intensity) : intensity(intensity) {}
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

protected:
  std::string GetGPUCode() const { 
    float scaledIntensity = static_cast<float>(intensity) / 100.0f;
    std::string strIntensity = std::to_string(scaledIntensity);
    std::string code = 
    "float red = (trackColor.r * (1.0 - " + strIntensity + ") + 1.0 * "+ strIntensity +");\n"
    "float green = (trackColor.g * (1.0 - " + strIntensity + "));\n"
    "float blue = (trackColor.b * (1.0 - " + strIntensity + "));\n"
    "trackColor = vec4(red, green, blue, trackColor.a);\n";
    return code;
  }

  virtual Color applyAtPixel(const Color& color) const override {
    float scaledIntensity = static_cast<float>(intensity) / 100.0f;
    float red = color.red() * (1 - scaledIntensity) + 255.0f * scaledIntensity;
    float green = color.green() * (1 - scaledIntensity);
    float blue = color.blue() * (1 - scaledIntensity);
    return Color(red, green, blue, color.alpha());
  }
private:
  int intensity;
};



} // namespace csci3081

#endif // REDFILTER_H_
