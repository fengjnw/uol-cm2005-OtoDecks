/*
  ==============================================================================

    WaveformDisplay.h
    Created: 14 Mar 2020 3:50:16pm
    Author:  matthew

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

//==============================================================================

/**
 * @brief Waveform display component
 *  Will display the waveform both in overview and detailed view.
 * Also provides playback position controls.
 */
class WaveformDisplay : public Component, public ChangeListener
{
public:
  /**
   * @brief Construct a new Waveform Display object
   * @param formatManagerToUse The format manager for analyzing audio files
   * @param cacheToUse The thumbnail cache for storing audio thumbnails
   */
  WaveformDisplay(AudioFormatManager &formatManagerToUse, AudioThumbnailCache &cacheToUse);
  ~WaveformDisplay();

  /**
   * @brief Paint the waveform display
   * @param g The graphics context to paint
   */
  void paint(Graphics &) override;

  /**
   * @brief Resize the waveform display
   */
  void resized() override;

  /**
   * @brief Callback for when the audio thumbnail changes
   * @param source The thumbnail that changed
   */
  void changeListenerCallback(ChangeBroadcaster *source) override;

  /**
   * @brief Load an audio file from a URL
   * @param audioURL The URL of the audio file
   */
  void loadURL(URL audioURL);

  /**
   * @brief Set the playback position of the waveform
   * @param pos The position in seconds
   */
  void setPositionRelative(double pos);

  /**
   * @brief Callback for when the position changes.
   * Allows a function to be set from outside the class to be called when the position changes.
   * Enables calculating new position here and handle it in DeckGUI, where can then updates the player.
   */
  std::function<void(double)> onPositionChange;

  /**
   * @brief Handle mouse down event
   * @param event The mouse event
   */
  void mouseDown(const MouseEvent &event) override;

  /**
   * @brief Handle mouse drag event
   * @param event The mouse event
   */
  void mouseDrag(const MouseEvent &event) override;

  /**
   * @brief Set the loop points of the waveform
   * @param pointA The start loop point
   * @param pointB The end loop point
   */
  void setLoopPoints(double pointA, double pointB);

private:
  AudioThumbnail audioThumb; // The audio thumbnail to display the waveform
  bool fileLoaded;           // Whether a file is loaded
  double position;           // The current playback position

  float zoomFactor = 0.1f;               // The zoom factor for the waveform display
  const float splitRatio = 0.8f;         // The vertical ratio of two views
  const float fixedZoomDuration = 10.0f; // The fixed zoom duration in seconds

  /**
   * @brief Get the zoom factor for the waveform display
   * @return The zoom factor
   */
  float getZoomFactor() const;

  /**
   * @brief Get the bounds of the detailed view
   * @return The bounds of the detailed view
   */
  Rectangle<int> getDetailViewBounds() const;

  /**
   * @brief Get the bounds of the overview
   * @return The bounds of the overview
   */
  Rectangle<int> getOverviewBounds() const;

  /**
   * @brief Get the start position of the zoom window
   * @return The start position of the zoom window
   */
  double getZoomStartPosition() const;

  float dragStartX = 0;    // The x position of the drag start
  double dragStartPos = 0; // The position of the drag start
  double loopPointA = 0.0; // The start loop point
  double loopPointB = 1.0; // The end loop point

  /**
   * @brief Draw the loop points in the waveform
   * @param g The graphics context
   * @param bounds The bounds of the waveform display
   * @param isDetailView Whether the waveform is in detailed view, beacause the loop points are drawn differently in overview and detailed view
   */
  void drawLoopPoints(Graphics &g, const Rectangle<int> &bounds, bool isDetailView);

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformDisplay)
};
