/*
==============================================================================

DJAudioPlayer.cpp
Created: 13 Mar 2020 4:22:22pm
Author:  matthew

==============================================================================
*/

#include "DJAudioPlayer.h"

DJAudioPlayer::DJAudioPlayer(AudioFormatManager &_formatManager)
    : formatManager(_formatManager)
{
}
DJAudioPlayer::~DJAudioPlayer()
{
}

/**
 * AudioSource interface implementation
 * Sets up audio processing chain
 */
void DJAudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

/**
 * Real-time audio processing
 * Implements looping functionality by monitoring position
 */
void DJAudioPlayer::getNextAudioBlock(const AudioSourceChannelInfo &bufferToFill)
{
    resampleSource.getNextAudioBlock(bufferToFill);
    // Loop point handling
    if (loopEnabled && getPositionRelative() > loopPointB)
    {
        setPositionRelative(loopPointA);
    }
}

void DJAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

/**
 * File loading implementation
 * Creates reader and sets up transport source
 */
void DJAudioPlayer::loadURL(URL audioURL)
{
    auto *reader = formatManager.createReaderFor(audioURL.createInputStream(false));
    if (reader != nullptr) // good file!
    {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader, true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());
    }
}

/**
 * Parameter control methods
 * All include value range validation
 */
void DJAudioPlayer::setGain(double gain)
{
    if (gain < 0 || gain > 1.0)
    {
        std::cout << "DJAudioPlayer::setGain gain should be between 0 and 1" << std::endl;
    }
    else
    {
        transportSource.setGain(gain);
    }
}

void DJAudioPlayer::setSpeed(double ratio)
{
    if (ratio < 0 || ratio > 100.0)
    {
        std::cout << "DJAudioPlayer::setSpeed ratio should be between 0 and 100" << std::endl;
    }
    else
    {
        resampleSource.setResamplingRatio(ratio);
    }
}

/**
 * Position control methods
 * Absolute (seconds) and relative (0-1) positioning
 */
void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DJAudioPlayer::setPositionRelative(double pos)
{
    if (pos < 0 || pos > 1.0)
    {
        std::cout << "DJAudioPlayer::setPositionRelative pos should be between 0 and 1" << std::endl;
    }
    else
    {
        double posInSecs = transportSource.getLengthInSeconds() * pos;
        setPosition(posInSecs);
    }
}

/**
 * Transport control methods
 * Basic playback control and state query
 */
void DJAudioPlayer::start()
{
    transportSource.start();
}

void DJAudioPlayer::stop()
{
    transportSource.stop();
}

bool DJAudioPlayer::isPlaying() const
{
    return transportSource.isPlaying();
}

/**
 * Position query methods
 * For time display and position indicators
 */
double DJAudioPlayer::getCurrentPosition()
{
    return transportSource.getCurrentPosition();
}

double DJAudioPlayer::getLengthInSeconds()
{
    return transportSource.getLengthInSeconds();
}

double DJAudioPlayer::getPositionRelative()
{
    return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();
}

/**
 * Loop point control methods
 * Valid ranges:
 * - Loop A between 0 and Loop B
 * - Loop B between Loop A and 1
 */
void DJAudioPlayer::setLoopPointA(double pos)
{
    loopPointA = jlimit(0.0, loopPointB, pos);
}

void DJAudioPlayer::setLoopPointB(double pos)
{
    loopPointB = jlimit(loopPointA, 1.0, pos);
}
