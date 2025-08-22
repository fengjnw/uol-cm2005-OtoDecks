/*
  ==============================================================================

    DeckButton.cpp
    Created: 4 Mar 2025 9:24:47pm
    Author:  冯锦炜

  ==============================================================================
*/

#include "DeckButton.h"

//==============================================================================
/**
 * Constructor initializes all buttons and sets up listeners
 */
DeckButton::DeckButton(DJAudioPlayer *_player)
    : player(_player)
{
  // Make all buttons visible
  addAndMakeVisible(playButton);
  addAndMakeVisible(loopA);
  addAndMakeVisible(loopB);
  addAndMakeVisible(loopClearA);
  addAndMakeVisible(loopClearB);
  addAndMakeVisible(loadButton);

  // Use lambda function to set button styles
  auto setupButton = [](TextButton &button)
  {
    button.setColour(TextButton::buttonColourId, Colours::black);
    button.setColour(TextButton::textColourOffId, Colours::white);
    button.setColour(TextButton::buttonOnColourId, Colours::darkgrey);
    button.setColour(TextButton::textColourOnId, Colours::white);
  };

  // Style buttons with hierarchy
  setupButton(playButton);
  setupButton(loadButton);
  setupButton(loopA);
  setupButton(loopB);
  setupButton(loopClearA);
  setupButton(loopClearB);

  // Set up button listeners
  playButton.addListener(this);
  loopA.addListener(this);
  loopB.addListener(this);
  loopClearA.addListener(this);
  loopClearB.addListener(this);
  loadButton.addListener(this);

  // Configure loop buttons as toggles
  loopA.setClickingTogglesState(true);
  loopB.setClickingTogglesState(true);
}

DeckButton::~DeckButton()
{
}

void DeckButton::paint(juce::Graphics &g)
{
}

/**
 * Layout implementation
 * Divides space into 5 rows and 2 columns
 */
void DeckButton::resized()
{
  float rowH = getHeight() / 5;
  float colW = getWidth() / 2;
  loadButton.setBounds(0, 0, colW * 2, rowH);
  loopClearA.setBounds(0, rowH, colW, rowH);
  loopClearB.setBounds(colW, rowH, colW, rowH);
  loopA.setBounds(0, rowH * 2, colW, rowH);
  loopB.setBounds(colW, rowH * 2, colW, rowH);
  playButton.setBounds(0, rowH * 3, colW * 2, rowH * 2);
}

/**
 * Central button click handler
 *
 * Implements:
 * - Play/Pause toggle
 * - Loop point setting at current position
 * - Loop point clearing
 * - Async file loading with callback
 */
void DeckButton::buttonClicked(Button *button)
{
  if (button == &playButton)
  {
    // Toggle playback state
    if (player->isPlaying())
    {
      player->stop();
    }
    else
    {
      player->start();
    }
  }
  if (button == &loopA)
  {
    // Set loop start point at current position
    player->setLoopPointA(player->getPositionRelative());
    loopA.setToggleState(true, dontSendNotification);
  }
  if (button == &loopB)
  {
    // Set loop end point at current position
    player->setLoopPointB(player->getPositionRelative());
    loopB.setToggleState(true, dontSendNotification);
  }
  if (button == &loopClearA)
  {
    // Reset loop start to beginning
    player->setLoopPointA(0.0);
    loopA.setToggleState(false, dontSendNotification);
  }
  if (button == &loopClearB)
  {
    // Reset loop end to track end
    player->setLoopPointB(1.0);
    loopB.setToggleState(false, dontSendNotification);
  }
  if (button == &loadButton)
  {
    // Launch async file chooser
    auto fileChooserFlags = FileBrowserComponent::canSelectFiles;
    fChooser.launchAsync(fileChooserFlags, [this](const FileChooser &chooser)
                         {
            File chosenFile = chooser.getResult();
            if (chosenFile.exists() && onFileLoad)
            {
                onFileLoad(URL{chosenFile});
            } });
  }
}

/**
 * Resets all loop points to default values
 * Called when loading new track
 */
void DeckButton::resetLoopPoints()
{
  player->setLoopPointA(0.0);
  player->setLoopPointB(1.0);
  loopA.setToggleState(false, dontSendNotification);
  loopB.setToggleState(false, dontSendNotification);
}