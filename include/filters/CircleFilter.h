#ifndef CIRCLEFILTER_H_
#define CIRCLEFILTER_H_
//#include "filters/SimpleFilter.h"
#include "filters/IFilter.h"  
#include <string>
#include <cmath>

namespace csci3081{
class CircleFilter: public IFilter{
public:
// For circle the intensity is equal to the radius, since this is a filter 
// that does not alter the RGBA colors
CircleFilter() : radius(40) {}
      
CircleFilter(int radius) : radius(radius) {}
  
// Intensity interface
bool hasIntensity() const { return true; }
  
int getIntensity() const { return radius; }
void setIntensity(int value) {
    if (value < 0) {
        radius = 0;
    } else if (value > 100) {
        radius = 100;
    } else {
        radius = value;
    }
    }

//From IFilter for CPU version
void Apply(const Image& original, Image& filtered) const override {
filtered = original;

int height = original.getHeight();
int width = original.getWidth();

float centerX = width / 2.0f;
float centerY = height / 2.0f;

//convert radius to actual pixels 
float maxRad = std::min(width,height) / 2.0f;
float actualRad = maxRad * (static_cast<float>(radius)/100.0f);

//go thorugh each pixel
for(int x=0;x<width; x++){
    for(int y = 0;y<height;y++){
    //Find distance from center
    float dx = x-centerX;
    float dy = y-centerY;
    float dist = std::sqrt(dx*dx+dy*dy);

    //if pixel is outside of radius make it transparent
    if(dist > actualRad){
        Color color = original.getPixel(x,y);
        filtered.setPixel(x,y,Color(color.red(),color.green(),color.blue(),0.0f));
    }
    }
}

}
protected:
//GPU version of the Apply function 
std::string GetGPUCode() const {
    float normalizedRad = 0.5f * (static_cast<float>(radius) / 100.0f);
    std::string strRad = std::to_string(normalizedRad);

    std::string code = 
    "vec2 center = vec2(0.5,0.5);\n"
    "float dist = distance(pos,center);\n"
    "if (dist > " + strRad + ") {\n"
    "trackColor.a = 0.0;\n"
"}\n";
return code;
}

private:
int radius; //same as intensity for circle


};
} // namespace csci3081

#endif //CIRCLEFILTER_H_