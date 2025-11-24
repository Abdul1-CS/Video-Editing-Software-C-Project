#include "ui/intensity/IntensityMenuController.h"
#include "ui/intensity/IntensityMenuModel.h"
#include "ui/intensity/IntensityMenuView.h"
#include <GLFW/glfw3.h>
#include <string>
#include <iostream>

namespace csci3081 {

// Constructor
IntensityMenuController::IntensityMenuController(IntensityMenuModel* model,
                                                 IntensityMenuView* view)
    : model(model), view(view) {};

// Destructor
IntensityMenuController::~IntensityMenuController() {};

// Handle increasing intensity
void IntensityMenuController::onIncreaseClicked(int step) {
    if (!model || !view) return;

    model->increaseIntensity(step);  // Increase by step 1
    // view->updateIntensity(model->getIntensity());
   
    std::cout << "Increased intensity to " << model->getIntensity() << std::endl;

    if (onIntensityChanged) onIntensityChanged(); 
}

// Handle decreasing intensity
void IntensityMenuController::onDecreaseClicked(int step) {
    if (!model || !view) return;

    model->decreaseIntensity(step);  
    // view->setIntensity(model->getIntensity());

    std::cout << "Decreased intensity to " << model->getIntensity() << std::endl;

    if (onIntensityChanged) onIntensityChanged(); 
}


// Mouse move
void IntensityMenuController::onMouseMove(float x, float y) {
    if (!view) {
        return;
    }

    // Update button highlighting
    for (Button* button : view->getButtons()) {
        if (button) {
        if (button->contains(x, y)) {
            button->setHighlighted(true);
        } else {
            button->setHighlighted(false);
        }
        }
    }
}

// Mouse click
void IntensityMenuController::onMouseClick(int button, int action, int mods) {
  if (!view) {
    return;
  }

  // Handle button clicks
  for (Button* btn : view->getButtons()) {
    if (btn) {
      if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (btn->isHighlighted()) {
          btn->setClicked(true);
          btn->onClick();
        }
      }
      if (action == GLFW_RELEASE) {
        btn->setClicked(false);
      }
    }
  }
}

// Execute command
bool IntensityMenuController::executeCommand(ICommand* command) {
  if (!command) {
    return false;
  }

  if (!command->canExecute()) {
    std::cerr << "Command cannot execute" << std::endl;
    return false;
  }

  try {
    command->execute();
    return true;
  } catch (const std::exception& e) {
    std::cerr << "Command execution failed: " << e.what() << std::endl;
    return false;
  }
}

}  // namespace csci3081
