#ifndef MEANBLURFILTER_H_
#define MEANBLURFILTER_H_

#include "filters/IFilter.h"

namespace csci3081 {

class MeanBlurFilter : public IFilter {
public:
  MeanBlurFilter() : intensity(50) {}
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

  virtual void Apply(const Image& original, Image& filtered) const override {
    filtered = original;
    for (int x = 0; x < original.getWidth(); ++x) {
      for (int y = 0; y < original.getHeight(); ++y) {
        Color sum(0, 0, 0, 0);
        for (int dx = -1; dx <= 1; ++dx) {
          for (int dy = -1; dy <= 1; ++dy) {
            sum = sum + original.getPixel(x + dx, y + dy);
          }
        }
        filtered.setPixel(x, y, sum / 9.0f);
      }
    }
  }

private:
  int intensity;
};

} // namespace csci3081

#endif // MEANBLURFILTER_H_
