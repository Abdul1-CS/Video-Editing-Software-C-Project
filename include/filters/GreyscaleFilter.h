#ifndef GREYSCALEFILTER_H_
#define GREYSCALEFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class GreyscaleFilter : public SimpleFilter {
public:
  GreyscaleFilter() : intensity(50) {};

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
  virtual Color applyAtPixel(const Color& color) const override {
    int luminance = color.getLuminance();
    return Color(luminance, luminance, luminance, color.alpha());
  }

private:
  int intensity;
};



} // namespace csci3081

#endif // GREYSCALEFILTER_H_
