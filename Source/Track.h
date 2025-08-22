/*
  ==============================================================================

    Track.h
    Created: 6 Mar 2025 1:57:53pm
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once
#include "../JuceLibraryCode/JuceHeader.h"

/**
 * @brief A track in the playlist.
 * This is for storing information of tracks, then displaying in the table.
 * Provides serialization capabilities for persistent storage.
 */
class Track
{
public:
  /**
   * @brief Construct a new Track object
   * @param _file The file of the track
   */
  Track(const File &_file);

  File file;     // Reference to the actual audio file
  String title;  // Display name of the track (filename without extension)
  String length; // Duration in mm:ss format

  /**
   * @brief Serialize the track to a JSON object, use juce::var to store
   * @return The JSON object
   * @see https://docs.juce.com/master/tutorial_value_tree.html#tutorial_value_tree_var_overview
   */
  juce::var serialize() const;

  /**
   * @brief Creates a Track object from serialized data
   * @param data JSON data previously created by serialize()
   * @return std::unique_ptr<Track> New Track instance, or nullptr if invalid
   * @see https://docs.juce.com/master/tutorial_value_tree.html#tutorial_value_tree_var_overview
   */
  static std::unique_ptr<Track> deserialize(const juce::var &data);
};