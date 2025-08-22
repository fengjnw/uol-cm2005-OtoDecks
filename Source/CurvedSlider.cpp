/*
  ==============================================================================

    CurvedSlider.cpp
    Created: 5 Mar 2025 10:14:52am
    Author:  冯锦炜

  ==============================================================================
*/

#include "CurvedSlider.h"

/**
 * Constructor configures slider appearance and behavior
 *
 * Setup:
 * - Rotary style with no built-in text box
 * - Range 0.0 to 10.0 with default at 1.0
 * - Centered value and title labels
 * - Plus/minus/reset button listeners
 * - Value change callback for display formatting
 */
CurvedSlider::CurvedSlider(String _title, bool _exponential)
    : title(_title), exponential(_exponential)
{
  setSliderStyle(Slider::Rotary);
  setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
  setRange(0.0, 10.0);
  setValue(1.0);

  addAndMakeVisible(valueLabel);
  valueLabel.setJustificationType(Justification::centred);
  valueLabel.setColour(Label::textColourId, Colours::white);

  addAndMakeVisible(titleLabel);
  titleLabel.setText(title, dontSendNotification);
  titleLabel.setJustificationType(Justification::centred);
  titleLabel.setColour(Label::textColourId, Colours::white);

  auto setupButton = [](TextButton &button)
  {
    button.setColour(TextButton::buttonColourId, Colours::black);
    button.setColour(TextButton::textColourOffId, Colours::white);
    button.setColour(TextButton::buttonOnColourId, Colours::darkgrey);
    button.setColour(TextButton::textColourOnId, Colours::white);
  };

  setupButton(plusButton);
  setupButton(minusButton);
  setupButton(resetButton);

  addAndMakeVisible(plusButton);
  addAndMakeVisible(minusButton);
  addAndMakeVisible(resetButton);
  plusButton.addListener(this);
  minusButton.addListener(this);
  resetButton.addListener(this);

  // Set up value change callback for display formatting
  onValueChange = [this]()
  {
    float value = getValue();
    if (exponential)
    {
      // Convert linear slider value to exponential display
      value = std::exp(value);
      valueLabel.setText(String::formatted("%.3f x", value), dontSendNotification);
    }
    else
    {
      valueLabel.setText(String::formatted("%.3f", value), dontSendNotification);
    }
  };
}

CurvedSlider::~CurvedSlider()
{
}

void CurvedSlider::paint(juce::Graphics &g)
{
  Slider::paint(g);
}

/**
 * Layout implementation
 * - Value display at center
 * - Plus/minus/reset buttons below
 * - Title at bottom
 */
void CurvedSlider::resized()
{
  auto bounds = getLocalBounds();
  auto diameter = jmin(bounds.getWidth(), bounds.getHeight()) * 0.8f;
  auto center = bounds.getCentre();

  Slider::resized();

  valueLabel.setBounds(center.getX() - diameter * 0.375, center.getY() - diameter / 4, diameter * 0.75, diameter / 4);

  minusButton.setBounds(center.getX() - diameter * 0.375, center.getY(), diameter / 4, diameter / 4);

  resetButton.setBounds(center.getX() - diameter * 0.125, center.getY(), diameter / 4, diameter / 4);

  plusButton.setBounds(center.getX() + diameter * 0.125, center.getY(), diameter / 4, diameter / 4);

  titleLabel.setBounds(center.getX() - diameter * 0.375, center.getY() + diameter / 3, diameter * 0.75, diameter / 4);
}

/**
 * Button click handler
 * Implements:
 * - Fine value adjustment (+/- 0.001)
 * - Reset to default (0.0 for exp, 0.5 for linear)
 */
void CurvedSlider::buttonClicked(Button *button)
{
  if (button == &plusButton)
  {
    setValue(getValue() + 0.001, sendNotificationSync);
  }
  else if (button == &minusButton)
  {
    setValue(getValue() - 0.001, sendNotificationSync);
  }
  else if (button == &resetButton)
  {
    if (exponential)
    {
      setValue(0.0, sendNotificationSync);
    }
    else
    {
      setValue(0.5, sendNotificationSync);
    }
  }
}

/**
 * Button state handler for continuous adjustment
 * Enables hold-to-adjust
 */
void CurvedSlider::buttonStateChanged(Button *button)
{
  if (button->isMouseButtonDown())
  {
    if (button == &plusButton)
    {
      isPlus = true;
      startTimer(100);
    }
    else if (button == &minusButton)
    {
      isMinus = true;
      startTimer(100);
    }
  }
  else
  {
    isPlus = false;
    isMinus = false;
    stopTimer();
  }
}

/**
 * Timer callback for continuous adjustment
 */
void CurvedSlider::timerCallback()
{
  if (isPlus)
  {
    setValue(getValue() + 0.003, sendNotificationSync);
  }
  else if (isMinus)
  {
    setValue(getValue() - 0.003, sendNotificationSync);
  }
}