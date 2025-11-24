#include "ui/intensity/IntensityMenuView.h"
#include "ui/intensity/IntensityMenuController.h"
#include <iostream>

namespace csci3081 {

IntensityMenuView::IntensityMenuView(float x, float y, float w, float h, IntensityMenuModel* model)
    : x(x), y(y), w(w), h(h), model(model), controller(nullptr), container(nullptr) {

    container = new Container(x, y, w, h, Color(0, 0, 0, 255));

    createUI();
}

IntensityMenuView::~IntensityMenuView() {
    clearUI();
}

// Create UI elements
void IntensityMenuView::createUI() {
    // Delete existing buttons if any
    clearUI();

    if (!model || !controller) {
        return;
    }
    float buttonHeight = 0.04f;
    float buttonSpacing = 0.02f;
    float buttonWidth = (w - buttonSpacing * 3);
    // Create container



    // "-" button for decreasing intensity
    Button* decreaseBtn = new TextButton(
        x+(buttonWidth*0.75), y, buttonWidth, buttonHeight,   // position + size
        "-",                      // text
        Color(255, 80, 80, 255),                // color
        32,                 // font size
        "Roboto-Regular.ttf",               // font filename
        [this]() {                // callback
            if (controller) {
                controller->onDecreaseClicked(5);
            }
        }
    );

        // "+" button for increasing intensity
    Button* increaseBtn = new TextButton(
        x+(buttonWidth*2.5), y, buttonWidth, buttonHeight,   // position + size
        "+",                      // text
        Color(80, 255, 80, 255),                // color
        32,                 // font size
        "Roboto-Regular.ttf",               // font filename
        [this]() {                // callback
            if (controller) {
                controller->onIncreaseClicked(5);
            }
        }
    );

    // Add buttons to container and local list
    container->addChild(decreaseBtn);
    container->addChild(increaseBtn);
    buttons.push_back(decreaseBtn);
    buttons.push_back(increaseBtn);

}

// Clear UI elements
void IntensityMenuView::clearUI() {
    for (Button* btn : buttons) {
        delete btn;
    }
    buttons.clear();
}

// Draw the intensity menu
void IntensityMenuView::draw() const {
    if (!container) return;
    container->draw();
}

// Update view based on model
void IntensityMenuView::update() {
    createUI();
}

// Get button at normalized (x, y) coordinate
Button* IntensityMenuView::getButtonAt(float x, float y) const {
    for (Button* button : buttons) {
        if (button && button->contains(x, y)) {
            return button;
        }
    }
    return nullptr;
}

} // namespace csci3081
