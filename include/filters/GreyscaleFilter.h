#ifndef GREYSCALEFILTER_H_
#define GREYSCALEFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class GreyscaleFilter : public SimpleFilter {
public:
  GreyscaleFilter() : intensity(60) {};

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
  virtual std::string GetGPUCode() const override {
    float scaledIntensity = static_cast<float>(intensity) / 100.0f;
    std::string s = std::to_string(scaledIntensity);

    std::string code =
      "float grey = dot(trackColor.rgb, vec3(0.299, 0.587, 0.144));\n"
      "trackColor.r = trackColor.r * (1.0 - " + s + ") + grey * " + s + ";\n"
      "trackColor.g = trackColor.g * (1.0 - " + s + ") + grey * " + s + ";\n"
      "trackColor.b = trackColor.b * (1.0 - " + s + ") + grey * " + s + ";\n";

    return code;

  }


  virtual Color applyAtPixel(const Color& color) const override {
    float s = static_cast<float>(intensity) / 100.0f;

    int grey = color.getLuminance();

    float r = color.red() * (1.0f - s) + grey * s;
    float g = color.green() * (1.0f - s) + grey * s;
    float b = color.blue() * (1.0f - s) + grey * s;

    return Color(static_cast<int>(r+0.5f), static_cast<int>(g+0.5f), static_cast<int>(b+0.5f), color.alpha());
  }

private:
  int intensity;
};


} // namespace csci3081

#endif // GREYSCALEFILTER_H_
