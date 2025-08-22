/*
  ==============================================================================

    DeckGUI.h
    Created: 13 Mar 2020 6:44:48pm
    Author:  matthew

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "InfoDisplay.h"
#include "DeckButton.h"
#include "CurvedSlider.h"
#include "DeckSlider.h"

//==============================================================================
/**
 * I simplified the DeckGUI class by wrapping buttons and sliders into individual classes.
 * And changed the layout, now it contains:
 * - DeckButton: Playback and loop controls
 * - DeckSlider: Volume, speed, and position bias controls
 * - WaveformDisplay: Visual representation of audio
 * - InfoDisplay: Track information and timing
 */
class DeckGUI : public Component,
                public FileDragAndDropTarget,
                public Timer
{
public:
  DeckGUI(DJAudioPlayer *player,
          AudioFormatManager &formatManagerToUse,
          AudioThumbnailCache &cacheToUse, int _number);
  ~DeckGUI();

  //==============================================================================
  // Component methods
  void paint(Graphics &) override;
  void resized() override;

  //==============================================================================
  // FileDragAndDropTarget methods
  bool isInterestedInFileDrag(const StringArray &files) override;
  void filesDropped(const StringArray &files, int x, int y) override;

  /**
   * @brief Loads an audio file from URL
   * @param audioURL The URL of the audio file
   * Updates all components with new track information
   */
  void loadURL(const URL &audioURL);

  void timerCallback() override;

private:
  DeckButton deckButton;           // Playback and loop controls
  DeckSlider deckSlider;           // Volume, speed, position controls
  WaveformDisplay waveformDisplay; // Audio visualization
  DJAudioPlayer *player;           // Audio playback engine
  InfoDisplay infoDisplay;         // Track info and timing display

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI)
};
