/*
  ==============================================================================

    This file was auto-generated!

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "DeckGUI.h"
#include "PlaylistComponent.h"

//==============================================================================

/**
 * @brief Main application component implementing audio functionality
 *
 * Manages:
 * - Two independent DJ decks
 * - Audio mixing between decks
 * - Shared playlist interface
 * - Audio format handling
 * - Thumbnail caching
 */
class MainComponent : public AudioAppComponent
{
public:
  //==============================================================================
  /** Constructor - initializes audio system and GUI components */
  MainComponent();
  ~MainComponent();

  //==============================================================================
  // AudioAppComponent interface implementation
  /**
   * @brief Sets up audio processing chain
   * @param samplesPerBlockExpected Expected buffer size
   * @param sampleRate System sample rate
   */
  void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;

  /**
   * @brief Handles real-time audio processing
   * @param bufferToFill Buffer to fill with audio data
   * Mixes audio from both decks
   */
  void getNextAudioBlock(const AudioSourceChannelInfo &bufferToFill) override;

  /**
   * @brief Releases audio resources
   */
  void releaseResources() override;

  //==============================================================================
  // Component methods
  void paint(Graphics &g) override;
  void resized() override;

private:
  // Audio system components
  AudioFormatManager formatManager;    // Handles audio file formats
  AudioThumbnailCache thumbCache{100}; // Caches waveform data

  // First deck components
  DJAudioPlayer player1{formatManager};
  DeckGUI deckGUI1{&player1, formatManager, thumbCache, 1};

  // Second deck components
  DJAudioPlayer player2{formatManager};
  DeckGUI deckGUI2{&player2, formatManager, thumbCache, 2};

  MixerAudioSource mixerSource; // Mixes audio from both decks

  // Shared playlist component
  PlaylistComponent playlistComponent{&deckGUI1, &deckGUI2};

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
