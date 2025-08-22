/*
  ==============================================================================

    This file was auto-generated!

  ==============================================================================
*/

#include "MainComponent.h"

//==============================================================================
/**
 * Constructor sets up:
 * - Window size (800x600)
 * - Audio permissions
 * - Audio channels
 * - Component visibility
 * - Audio format support
 */
MainComponent::MainComponent()
{
    setSize(800, 600);

    // Request audio permissions on platforms that require it
    if (RuntimePermissions::isRequired(RuntimePermissions::recordAudio) && !RuntimePermissions::isGranted(RuntimePermissions::recordAudio))
    {
        RuntimePermissions::request(RuntimePermissions::recordAudio,
                                    [&](bool granted)
                                    { if (granted)  setAudioChannels (2, 2); });
    }
    else
    {
        // Configure stereo output (2 channels)
        setAudioChannels(0, 2);
    }

    // Make components visible
    addAndMakeVisible(deckGUI1);
    addAndMakeVisible(deckGUI2);
    addAndMakeVisible(playlistComponent);

    // Register basic audio formats
    formatManager.registerBasicFormats();
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

//==============================================================================
/**
 * Audio system preparation
 * Sets up:
 * - Both audio players
 * - Mixer source
 * - Audio routing configuration
 */
void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    // Prepare both players
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);

    // Prepare mixer and route audio
    mixerSource.prepareToPlay(samplesPerBlockExpected, sampleRate);

    mixerSource.addInputSource(&player1, false);
    mixerSource.addInputSource(&player2, false);
}

/**
 * Real-time audio processing callback
 * Handles mixing of both decks' audio
 */
void MainComponent::getNextAudioBlock(const AudioSourceChannelInfo &bufferToFill)
{
    mixerSource.getNextAudioBlock(bufferToFill);
}

/**
 * Resource cleanup
 * Ensures proper shutdown of:
 * - Both audio players
 * - Mixer source
 */
void MainComponent::releaseResources()
{
    player1.releaseResources();
    player2.releaseResources();
    mixerSource.releaseResources();
}

//==============================================================================
void MainComponent::paint(Graphics &g)
{
    g.fillAll(Colours::black.withAlpha(0.9f));
}

/**
 * Layout implementation
 * Divides window into three equal rows:
 * - Top third: Deck 1
 * - Middle third: Deck 2
 * - Bottom third: Playlist
 */
void MainComponent::resized()
{
    double rowH = getHeight() / 3;
    double colW = getWidth();
    deckGUI1.setBounds(0, 0, colW, rowH);
    deckGUI2.setBounds(0, rowH, colW, rowH);
    playlistComponent.setBounds(0, rowH * 2, colW, rowH);
}
