/*
  ==============================================================================

    InfoDisplay.h
    Created: 4 Mar 2025 3:51:38pm
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

//==============================================================================
/**
 * @brief Display the information of the song
 * Shows:
 * - Deck number (1 or 2)
 * - Currently playing track title
 * - Playback time (current/total)
 */
class InfoDisplay : public juce::Component
{
public:
  /**
   * @brief Constructs an InfoDisplay for a specific deck
   * @param _number Deck number (defaults to 1)
   */
  InfoDisplay(int _number = 1);
  ~InfoDisplay() override;

  //==============================================================================
  // Component methods
  void paint(juce::Graphics &) override;
  void resized() override;

  /**
   * @brief Set the title of the currently playing song
   * @param title The title of the song
   */
  void setSongTitle(const String &title);

  /**
   * @brief Set the current playback time,formats as "MM:SS / MM:SS"
   * @param currentTime The current time in seconds
   * @param totalTime The total time in seconds
   */
  void setTime(double currentTime, double totalTime);

private:
  Label titleLabel;  // Display the title of the song
  Label timeLabel;   // Display the current playback time
  Label numberLabel; // Display the deck number

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InfoDisplay)
};
