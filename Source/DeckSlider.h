/*
  ==============================================================================

    DeckSlider.h
    Created: 4 Mar 2025 9:29:41pm
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "CurvedSlider.h"
#include "DJAudioPlayer.h"

//==============================================================================
/**
 * @brief This is a control panel component including 3 sliders for volume, speed and position.
 * - Volume control with curved response
 * - Playback speed control with curved response
 * - Position slider for position fine-tuning
 */
class DeckSlider : public juce::Component, public Slider::Listener, public Timer
{
public:
  /**
   * @brief Constructs slider panel for audio player control
   * @param _player Pointer to the audio player to control
   */
  DeckSlider(DJAudioPlayer *_player);
  ~DeckSlider() override;

  //==============================================================================
  // Component methods
  void paint(juce::Graphics &) override;
  void resized() override;

  /**
   * @brief Handles value changes from any slider
   * @param slider The slider that changed
   */
  void sliderValueChanged(Slider *slider) override;

  //==============================================================================
  // Mouse event handlers for the posSlider
  /**
   * @brief Handles mouse up event
   * @param event The mouse event
   */
  void mouseUp(const MouseEvent &event) override;

  /**
   * @brief Handles mouse down event
   * @param event The mouse event
   */
  void mouseDown(const MouseEvent &event) override;

  /**
   * @brief Timer callback for updating the posSlider
   */
  void timerCallback() override;

private:
  CurvedSlider volSlider{"Volume", false}; // Volume slider with linear response

  CurvedSlider speedSlider{"Speed", true}; // Speed slider with exponential response

  Slider posSlider; // Position slider for fine-tuning

  Label posLabel; // Label for the position slider

  DJAudioPlayer *player; // Pointer to the audio player

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckSlider)
};
