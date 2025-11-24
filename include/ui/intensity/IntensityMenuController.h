#ifndef INTENSITY_MENU_CONTROLLER_H_
#define INTENSITY_MENU_CONTROLLER_H_

#include "ui/intensity/IntensityMenuModel.h"
#include "ui/intensity/IntensityMenuView.h"
#include "assets/IAsset.h"
#include "commands/ICommand.h"
#include <string>

namespace csci3081 {
  
class IntensityMenuController;
/**
 * @brief Controller for the intensity menu (MVC Pattern)
 *
 * IntensityMenuController handles user interactions with the intensity menu,
 * updates the model, and informs the view of changes.
 *
 * Design Pattern: Model-View-Controller (MVC)
 * - IntensityMenuModel is the Model (state + business logic)
 * - IntensityMenuView is the View (UI rendering)
 * - IntensityMenuController is the Controller (user input handling)
 */
class IntensityMenuController {
public:

  /**
   * @brief Create an intensity menu controller
   * @param model The model to control
   * @param view The view to update
   */
  IntensityMenuController(IntensityMenuModel* model,
                          IntensityMenuView* view);

  ~IntensityMenuController();

  void onFilterSelected(IAsset* filter);
  void onIncreaseClicked(int step);
  void onDecreaseClicked(int step);

  void onMouseMove(float x, float y);
  void onMouseClick(int button, int action, int mods);

  bool executeCommand(ICommand* command);

  void setOnIntensityChangedCallback(std::function<void()> callback) {
      onIntensityChanged = callback;
  }

private:
  IntensityMenuModel* model;
  IntensityMenuView* view;

  std::function<void()> onIntensityChanged;
};

} // namespace csci3081

#endif // EXPORT_MENU_MODEL_H_



