#ifndef INTENSITY_MENU_VIEW_H_
#define INTENSITY_MENU_VIEW_H_

#include "ui/intensity/IntensityMenuModel.h"
#include "ui/Container.h"
#include "ui/TextButton.h"
#include <vector>

namespace csci3081 {

// Forward declaration
class IntensityMenuController;

/**
 * @brief View for the export menu (MVC Pattern)
 *
 * ExportMenuView renders the export menu UI and delegates user
 * interactions to the controller.
 *
 * Design Pattern: Model-View-Controller (MVC)
 * - IntensityMenuModel is the Model (data and business logic)
 * - IntensityMenuView is the View (UI rendering)
 * - IntensityMenuController is the Controller (user interaction handling)
 *
 * The view contains buttons for:
 * - increasing filter intensity
 * - decreasing filter intensity
 */
class IntensityMenuView {
public:
  /**
   * @brief Create an export menu view
   * @param x X position (normalized 0-1)
   * @param y Y position (normalized 0-1)
   * @param w Width (normalized 0-1)
   * @param h Height (normalized 0-1)
   * @param model The model to display
   */
  IntensityMenuView(float x, float y, float w, float h, IntensityMenuModel* model);

  ~IntensityMenuView();

  /**
   * @brief Set the controller for this view
   * @param controller The controller to use
   */
  void setController(IntensityMenuController* controller) {
    this->controller = controller;
  }

  /**
   * @brief Draw the intensity menu
   */
  void draw() const;

  void onMouseClick() const;

  /**
   * @brief Update the view based on model changes
   */
  void update();

  /**
   * @brief Check if a point is inside any button
   * @param x X coordinate (normalized)
   * @param y Y coordinate (normalized)
   * @return Pointer to button containing point, or nullptr
   */
  Button* getButtonAt(float x, float y) const;

  /**
   * @brief Get all buttons in the view
   * @return Vector of button pointers
   */
  const std::vector<Button*>& getButtons() const { return buttons; }

private:
  IntensityMenuModel* model;
  IntensityMenuController* controller;
  Container* container;
  std::vector<Button*> buttons;

  float x, y, w, h;

  /**
   * @brief Create the UI elements
   */
  void createUI();

  /**
   * @brief Clear all UI elements
   */
  void clearUI();
};

} // namespace csci3081

#endif // INTENSITY_MENU_VIEW_H_
