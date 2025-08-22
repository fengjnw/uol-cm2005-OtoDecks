/*
  ==============================================================================

    DeckSlider.cpp
    Created: 4 Mar 2025 9:29:41pm
    Author:  冯锦炜

  ==============================================================================
*/

#include "DeckSlider.h"

//==============================================================================
/**
 * Constructor initializes all sliders with appropriate ranges and behaviors
 *
 * Volume: 0.0-1.0 (default 0.5)
 * Speed: -3.0-3.0 (default 0.0)
 * Position: -2.0-2.0 (default 0.0)
 */
DeckSlider::DeckSlider(DJAudioPlayer *_player) : player(_player)
{
  // Initialize and configure all sliders and labels
  addAndMakeVisible(volSlider);
  addAndMakeVisible(speedSlider);
  addAndMakeVisible(posSlider);
  addAndMakeVisible(posLabel);

  posLabel.setText("Time Offset", dontSendNotification);
  posLabel.setJustificationType(Justification::centred);

  volSlider.addListener(this);
  speedSlider.addListener(this);
  posSlider.addListener(this);

  volSlider.setRange(0.0, 1.0);
  volSlider.setValue(0.5);
  speedSlider.setRange(-3.0, 3.0);
  speedSlider.setValue(0.0);
  posSlider.setRange(-2.0, 2.0, 0.01);
  posSlider.setValue(0.0);

  posSlider.setTextBoxStyle(Slider::NoTextBox, true, 50, 20);
  posSlider.setNumDecimalPlacesToDisplay(2);
  posSlider.setTextValueSuffix(" s");
  posSlider.setPopupDisplayEnabled(true, false, this);
  speedSlider.setSkewFactorFromMidPoint(0.0);

  posSlider.addMouseListener(this, true);

  // Start position slider auto-return timer
  startTimer(50);
}

DeckSlider::~DeckSlider()
{
  stopTimer();
}

void DeckSlider::paint(juce::Graphics &g)
{
  ColourGradient gradient(Colours::black.brighter(0.1f), 0.0f, 0.0f, Colours::black.darker(), 0.0f, (float)getHeight(), false);

  gradient.addColour(0.5, Colours::darkblue.withAlpha(0.1f));

  g.setGradientFill(gradient);
  g.fillAll();
}

/**
 * Layout implementation
 * Divides space into:
 * - Left half: Volume slider
 * - Right half: Speed slider
 * - Bottom: Position slider with label
 */
void DeckSlider::resized()
{
  float colW = getWidth() / 2;
  float rowH = getHeight() / 5;
  volSlider.setBounds(0, 0, colW, rowH * 4);
  speedSlider.setBounds(colW, 0, colW, rowH * 4);
  posLabel.setBounds(0, rowH * 3.75, colW * 2, rowH * 0.5);
  posSlider.setBounds(0, rowH * 4, colW * 2, rowH);
}

/**
 * Slider value change handler
 *
 * Volume: Linear mapping to gain
 * Speed: Exponential mapping (e^x) for more intuitive control
 * Position: Handled by mouseUp event
 */
void DeckSlider::sliderValueChanged(Slider *slider)
{
  if (slider == &volSlider)
  {
    player->setGain(slider->getValue());
  }
  if (slider == &speedSlider)
  {
    player->setSpeed(exp(slider->getValue()));
  }
}

/**
 * Position slider mouse event handlers
 * Uses timer to create spring-back effect when released
 * Stops timer during dragging for precise control
 */
void DeckSlider::mouseUp(const MouseEvent &event)
{
  if (event.eventComponent == &posSlider)
  {
    player->setPosition(player->getCurrentPosition() + posSlider.getValue());
    startTimer(50);
  }
}

void DeckSlider::mouseDown(const MouseEvent &event)
{
  if (event.eventComponent == &posSlider)
  {
    stopTimer(); // Stop spring-back during adjustment
  }
}

/**
 * Timer callback implements spring-back animation for position slider
 */
void DeckSlider::timerCallback()
{
  if (abs(posSlider.getValue()) > 0.05)
  {
    // Exponential decay for smooth animation
    double currentValue = posSlider.getValue();
    double step = currentValue * 0.5;
    posSlider.setValue(currentValue - step, sendNotificationSync);
  }
  else
  {
    posSlider.setValue(0.0);
  }
}