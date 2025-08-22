/*
  ==============================================================================

    InfoDisplay.cpp
    Created: 4 Mar 2025 3:51:38pm
    Author:  冯锦炜

  ==============================================================================
*/

#include "InfoDisplay.h"

//==============================================================================
/**
 *  Constructor initializes and configures all labels
 * Sets up:
 * - Text justification
 * - Font sizes
 * - Label visibility
 */
InfoDisplay::InfoDisplay(int _number)
{
  // Title label setup
  addAndMakeVisible(titleLabel);
  titleLabel.setJustificationType(Justification::centred);

  // Time label setup
  addAndMakeVisible(timeLabel);
  timeLabel.setJustificationType(Justification::centred);
  timeLabel.setFont(juce::FontOptions(22.0f));

  // Deck number label setup
  addAndMakeVisible(numberLabel);
  numberLabel.setJustificationType(Justification::left);
  numberLabel.setText("Deck " + String(_number), dontSendNotification);
}

InfoDisplay::~InfoDisplay()
{
}

void InfoDisplay::paint(juce::Graphics &g)
{
  // Create dark gradient background
  ColourGradient gradient(
      Colours::black.brighter(0.4f),
      0.0f, 0.0f,
      Colours::black,
      0.0f, (float)getHeight(),
      false);
  g.setGradientFill(gradient);
  g.fillAll();

  // Draw border
  g.setColour(Colours::darkgrey.withAlpha(0.4f));
  g.drawRect(getLocalBounds().reduced(1), 1);
}

/**
 *  Layout implementation
 * Divides space into three sections:
 * - Left 1/6: Deck number
 * - Middle 5/12: Track title
 * - Right 5/12: Time display
 */
void InfoDisplay::resized()
{
  auto area = getLocalBounds();
  numberLabel.setBounds(area.removeFromLeft(area.getWidth() / 6));
  titleLabel.setBounds(area.removeFromLeft(area.getWidth() / 2));
  timeLabel.setBounds(area);
}

/**
 *  Updates track title display
 */
void InfoDisplay::setSongTitle(const String &title)
{
  titleLabel.setText(title, dontSendNotification);
}

/**
 *  Updates time display with current and total time
 * Format: "MM:SS / MM:SS"
 */
void InfoDisplay::setTime(double currentTime, double totalTime)
{
  String timeText = String::formatted("%02d:%02d / %02d:%02d",
                                      ((int)currentTime / 60), ((int)currentTime % 60),
                                      ((int)totalTime / 60), ((int)totalTime % 60));
  timeLabel.setText(timeText, dontSendNotification);
}