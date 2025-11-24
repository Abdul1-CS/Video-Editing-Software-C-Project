#ifndef INTENSITY_MENU_MODEL_H_
#define INTENSITY_MENU_MODEL_H_

#include "include/filters/IFilter.h"   
#include <string>
#include <vector>

namespace csci3081 {

class IntensityMenuModel {
public:
    IntensityMenuModel();
    ~IntensityMenuModel();

    void setFilter(IFilter* filter);
    IFilter* getFilter() const;
    int getIntensity() const;
    void increaseIntensity(int step);
    void decreaseIntensity(int step);

private:
    IFilter* filter;
};

} // namespace csci3081

#endif // INTENSITY_MENU_MODEL_H_
