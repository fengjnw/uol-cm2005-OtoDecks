/*
  ==============================================================================

    CurvedSlider.h
    Created: 5 Mar 2025 10:14:52am
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once
#include "../JuceLibraryCode/JuceHeader.h"

/**
 * @brief Enhanced slider with non-linear control and fine adjustment buttons
 *
 * Provides:
 * - Customizable response curve (linear/exponential)
 * - Fine adjustment buttons (+/-)
 * - Value display with formatting
 * - Reset to default capability
 */
class CurvedSlider : public Slider,
                     public Button::Listener,
                     public Timer
{
public:
  /**
   * @brief Constructs a curved response slider
   * @param _title Display title for the slider
   * @param _exponential True for exponential response, false for linear
   */
  CurvedSlider(String _title, bool _exponential);
  ~CurvedSlider() override;

  //==============================================================================
  // Component methods
  void paint(juce::Graphics &) override;
  void resized() override;

  //==============================================================================
  // Button event handlers
  /**
   * @brief Handles clicks on +/- and reset buttons
   * Implements fine value adjustment and reset functionality
   */
  void buttonClicked(Button *button) override;

  /**
   * @brief Handles button state changes for continuous adjustment
   * Enables hold-to-adjust functionality for +/- buttons
   */
  void buttonStateChanged(Button *button) override;

  /**
   * @brief Timer callback for continuous adjustment
   * Called while +/- buttons are held down
   */
  void timerCallback() override;

private:
  Label valueLabel;            // Displays current value
  Label titleLabel;            // Displays slider title
  TextButton plusButton{"+"};  // Increases value
  TextButton minusButton{"-"}; // Decreases value
  TextButton resetButton{"R"}; // Resets to default

  String title;         // Slider title
  bool exponential;     // Response curve type
  bool isPlus = false;  // Plus button state
  bool isMinus = false; // Minus button state

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CurvedSlider)
};