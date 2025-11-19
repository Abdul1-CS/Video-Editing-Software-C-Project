#ifndef INVERTFILTER_H_
#define INVERTFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class InvertFilter : public SimpleFilter {
protected:
  virtual Color applyAtPixel(const Color& color) override {
    return Color(255-color.red(), 255-color.green(), 255-color.blue(), color.alpha());
  }
};

} // namespace csci3081

#endif // INVERTFILTER_H_
