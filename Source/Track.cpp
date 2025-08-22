/*
  ==============================================================================

    Track.cpp
    Created: 6 Mar 2025 1:57:53pm
    Author:  冯锦炜

  ==============================================================================
*/

#include "Track.h"

Track::Track(const File &_file) : file(_file)
{
  //  Extract title from filename, excluding extension
  title = file.getFileNameWithoutExtension();

  //  Initialize format manager for audio file reading
  AudioFormatManager formatManager;
  formatManager.registerBasicFormats();

  if (auto reader = std::unique_ptr<AudioFormatReader>(formatManager.createReaderFor(file)))
  {
    //  Calculate duration in mm:ss format
    double durationInSeconds = reader->lengthInSamples / reader->sampleRate;
    int minutes = floor(durationInSeconds / 60.0);
    int seconds = floor(durationInSeconds - minutes * 60.0);
    length = String::formatted("%d:%02d", minutes, seconds);
  }
  else
  {
    length = "unknown";
  }
}

/**
 * Serializes track data to JSON format.
 * For this case only stores file path.
 * @see https://docs.juce.com/master/tutorial_value_tree.html
 */
juce::var Track::serialize() const
{
  /**
   * Create a new DynamicObject to store the file path
   * @see https://docs.juce.com/master/classDynamicObject.html
   */
  juce::DynamicObject *obj = new juce::DynamicObject();
  obj->setProperty("filePath", file.getFullPathName());
  return var(obj);
}

/**
 * Deserializes track data from JSON format.
 * Extract the file path and create a new Track instance.
 */
std::unique_ptr<Track> Track::deserialize(const juce::var &data)
{
  if (auto *obj = data.getDynamicObject())
  {
    File file(obj->getProperty("filePath").toString());
    if (file.existsAsFile())
    {
      return std::make_unique<Track>(file);
    }
  }
  return nullptr;
}