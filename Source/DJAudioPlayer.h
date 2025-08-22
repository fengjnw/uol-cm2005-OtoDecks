/*
  ==============================================================================

    DJAudioPlayer.h
    Created: 13 Mar 2020 4:22:22pm
    Author:  matthew

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

/**
 * @brief Audio player with DJ-specific functionality
 */
class DJAudioPlayer : public AudioSource
{
public:
  /**
   * @brief Constructs player with format support
   * @param _formatManager Reference to shared format manager
   */
  DJAudioPlayer(AudioFormatManager &_formatManager);
  ~DJAudioPlayer();

  //==============================================================================
  // AudioSource interface implementation
  void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
  void getNextAudioBlock(const AudioSourceChannelInfo &bufferToFill) override;
  void releaseResources() override;

  //==============================================================================
  // File and playback control
  /**
   * @brief Loads audio file from URL
   * Supports formats registered in formatManager
   */
  void loadURL(URL audioURL);

  /**
   * @brief Sets output volume
   * @param gain Volume level
   */
  void setGain(double gain);

  /**
   * @brief Sets playback speed/pitch
   * @param ratio Speed multiplier
   */
  void setSpeed(double ratio);

  /**
   * @brief Sets playback position in seconds
   * @param posInSecs Position in seconds
   */
  void setPosition(double posInSecs);

  /**
   * @brief Sets position as proportion of total length
   * @param pos Position (0.0 to 1.0)
   */
  void setPositionRelative(double pos);

  //==============================================================================
  // Transport controls
  void start();
  void stop();
  bool isPlaying() const;

  //==============================================================================
  // Position queries
  /** @return Current position in seconds */
  double getCurrentPosition();
  /** @return Total length in seconds */
  double getLengthInSeconds();
  /** @return Current position as proportion (0-1) */
  double getPositionRelative();

  //==============================================================================
  // Loop point control
  /**
   * @brief Sets loop start point
   * @param pos Position as proportion (0-1)
   */
  void setLoopPointA(double pos);

  /**
   * @brief Sets loop end point
   * @param pos Position as proportion (0-1)
   */
  void setLoopPointB(double pos);

  /** @return Loop start position (0-1) */
  double getLoopPointA() const { return loopPointA; }
  /** @return Loop end position (0-1) */
  double getLoopPointB() const { return loopPointB; }

private:
  AudioFormatManager &formatManager;                                // Handles audio file formats
  std::unique_ptr<AudioFormatReaderSource> readerSource;            // Reads audio files
  AudioTransportSource transportSource;                             // Handles playback
  ResamplingAudioSource resampleSource{&transportSource, false, 2}; // Speed control

  double loopPointA = 0.0; // Loop start (0-1)
  double loopPointB = 1.0; // Loop end (0-1)
  bool loopEnabled = true; // Loop state
};
