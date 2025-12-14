#ifndef CHROMAFILTER_H_
#define CHROMAFILTER_H_

#include "filters/SimpleFilter.h"
#include <algorithm>

namespace csci3081 {

class ChromaFilter : public SimpleFilter {
public:
  ChromaFilter() : threshold(30) {}
  ChromaFilter(int value) { setIntensity(value); }


  bool hasIntensity() const { return true; }

  int getIntensity() const { return threshold; }

  void setIntensity(int value) {
    if (value < 0) {
      threshold = 0;
    } else if (value > 100) {
      threshold = 100;
    } else {
      threshold = value;
    }
  }

protected:
  std::string GetGPUCode() const override {
    float t = static_cast<float>(threshold) / 100.0f;
    std::string strT = std::to_string(t);

    std::string code =
      "float red = trackColor.r;\n"
      "float green = trackColor.g;\n"
      "float blue = trackColor.b;\n"
      "float maxRB = max(red, blue);\n"
      "if (green > maxRB + " + strT + ") {\n"
      "  trackColor.a = 0.0;\n"
      "}\n";

    return code;
  }

  virtual Color applyAtPixel(const Color& color) const override {
    float t = static_cast<float>(threshold) / 100.0f;
    float maxRB = std::max(color.red(), color.blue());

    if (color.green() > maxRB + t) {
      return Color(
        color.red(),
        color.green(),
        color.blue(),
        0.0f
      );
    }
    return color;
  }

private:
  int threshold;
};

} 

#endif
