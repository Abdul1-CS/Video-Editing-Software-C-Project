#include "ui/intensity/IntensityMenuModel.h"

namespace csci3081 {

// Constructor
IntensityMenuModel::IntensityMenuModel()
    : filter(nullptr) {}

// Destructor
IntensityMenuModel::~IntensityMenuModel() {}

/**
 * @brief Set filter
 * @param asset The asset to export
 */
void IntensityMenuModel::setFilter(IFilter* filter) { this->filter = filter; }

/**
 * @brief Get the current filter
 * @return Pointer to current filter, or nullptr if none set
 */
IFilter* IntensityMenuModel::getFilter() const { return filter; }

int IntensityMenuModel::getIntensity() const {
    if (filter == nullptr) { //no filter
        return 0;
    }

    if (!filter->hasIntensity()) { //no intensity var
        return 0;
    }
    
    return filter->getIntensity();
}


void IntensityMenuModel::increaseIntensity(int step) {
    if (filter == nullptr) {
        return;
    }

    if (!filter->hasIntensity()) {
        return;
    }

    int current = filter->getIntensity();

    int updated = current + step;
    filter->setIntensity(updated);
}

void IntensityMenuModel::decreaseIntensity(int step) {
    if (filter == nullptr) {
        return;
    }

    if (!filter->hasIntensity()) {
        return;
    }

    int current = filter->getIntensity();
    
    int updated = current - step;
    filter->setIntensity(updated);
}


}