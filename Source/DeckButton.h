/*
  ==============================================================================

    DeckButton.h
    Created: 4 Mar 2025 9:24:47pm
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"

//==============================================================================
/**
 * @brief Control panel component for buttons
 *
 * Provides:
 * - Play/Pause button
 * - Loop point controls (A/B points)
 * - Loop clear controls
 * - File loading button
 */
class DeckButton : public juce::Component, public Button::Listener
{
public:
  /**
   * @brief Constructs button panel for audio player control
   * @param _player Pointer to the audio player to control
   */
  DeckButton(DJAudioPlayer *_player);
  ~DeckButton() override;

  //==============================================================================
  // Component methods
  void paint(juce::Graphics &) override;
  void resized() override;

  //==============================================================================
  // Button event handlers
  /**
   * @brief Handles button click events
   * - Play/Pause toggling
   * - Loop point setting
   * - Loop point clearing
   * - File loading
   * @param button The button that was clicked
   */
  void buttonClicked(Button *button) override;

  /**
   * @brief Resets loop points to default (full track)
   * Called when loading new track
   */
  void resetLoopPoints();

  /**
   * @brief Callback for file loading
   * Allows DeckGUI to handle file loading events
   * @param url The URL of the file to load
   */
  std::function<void(const URL &)> onFileLoad;

private:
  //  Plackback control
  TextButton playButton{"PLAY / PAUSE"};

  //  Loop control
  TextButton loopA{"LOOP A"};
  TextButton loopB{"LOOP B"};
  TextButton loopClearA{"CLEAR A"};
  TextButton loopClearB{"CLEAR B"};

  //  File loading
  TextButton loadButton{"LOAD"};
  FileChooser fChooser{"Select a file..."};

  DJAudioPlayer *player; //// Non-owning pointer to audio player

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckButton)
};
