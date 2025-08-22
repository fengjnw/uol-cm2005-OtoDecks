/*
  ==============================================================================

    DeckGUI.cpp
    Created: 13 Mar 2020 6:44:48pm
    Author:  matthew

  ==============================================================================
*/

#include "DeckGUI.h"

//==============================================================================
/**
 * Constructor initializes all sub-components and sets up callbacks
 */
DeckGUI::DeckGUI(DJAudioPlayer *_player, AudioFormatManager &formatManagerToUse, AudioThumbnailCache &cacheToUse, int _number) : player(_player), waveformDisplay(formatManagerToUse, cacheToUse), deckButton(_player), deckSlider(_player), infoDisplay(_number)
{
    // Add all sub-components
    addAndMakeVisible(deckButton);
    addAndMakeVisible(deckSlider);
    addAndMakeVisible(waveformDisplay);
    addAndMakeVisible(infoDisplay);

    // Setup position change callback from waveform
    waveformDisplay.onPositionChange = [this](double pos)
    {
        player->setPositionRelative(pos);
    };

    // Setup file load callback from deck buttons
    deckButton.onFileLoad = [this](const URL &url)
    {
        loadURL(url);
    };

    // Start update timer
    startTimer(50);
}

DeckGUI::~DeckGUI()
{
    stopTimer();
}

void DeckGUI::paint(Graphics &g)
{
    g.fillAll(Colours::black.withAlpha(0.9f));
}

/**
 * - InfoDisplay (top)
 * - DeckButton (left)
 * - DeckSlider (center)
 * - WaveformDisplay (right)
 */
void DeckGUI::resized()
{
    double rowH = getHeight() / 6;
    double colW = getWidth() / 6;
    infoDisplay.setBounds(0, 0, colW * 3, rowH);
    deckButton.setBounds(0, rowH, colW, rowH * 5);
    deckSlider.setBounds(colW, rowH, colW * 2, rowH * 5);
    waveformDisplay.setBounds(colW * 3, 0, colW * 3, rowH * 6);
}

bool DeckGUI::isInterestedInFileDrag(const StringArray &files)
{
    return true; // Accept all files
}

void DeckGUI::filesDropped(const StringArray &files, int x, int y)
{
    std::cout << "DeckGUI::filesDropped" << std::endl;
    if (files.size() == 1)
    // Updates all components when file is loaded
    {
        loadURL(URL{File{files[0]}});
    }
}

/**
 * Timer callback
 * Updates:
 * - Waveform position
 * - Loop points visualization
 * - Time display
 */
void DeckGUI::timerCallback()
{
    double currentTime = player->getCurrentPosition();
    double totalTime = player->getLengthInSeconds();
    waveformDisplay.setPositionRelative(currentTime / totalTime);
    waveformDisplay.setLoopPoints(player->getLoopPointA(), player->getLoopPointB());
    infoDisplay.setTime(currentTime, totalTime);
}

/** Updates all components with new track information */
void DeckGUI::loadURL(const URL &audioURL)
{
    player->loadURL(audioURL);
    waveformDisplay.loadURL(audioURL);
    infoDisplay.setSongTitle(audioURL.getLocalFile().getFileName());
    deckButton.resetLoopPoints();
}