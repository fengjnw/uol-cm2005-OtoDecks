/*
  ==============================================================================

    WaveformDisplay.cpp
    Created: 14 Mar 2020 3:50:16pm
    Author:  matthew

  ==============================================================================
*/

#include "WaveformDisplay.h"

//==============================================================================
WaveformDisplay::WaveformDisplay(AudioFormatManager &formatManagerToUse, AudioThumbnailCache &cacheToUse) : audioThumb(1000, formatManagerToUse, cacheToUse), fileLoaded(false), position(0)
{
  audioThumb.addChangeListener(this);
}

WaveformDisplay::~WaveformDisplay()
{
}

void WaveformDisplay::paint(Graphics &g)
{
  // Dark background
  g.fillAll(Colours::black.withAlpha(0.9f));

  // Subtle border
  g.setColour(Colours::darkgrey.withAlpha(0.4f));
  g.drawRect(getLocalBounds(), 1);

  /**
   * Implement a two-panel waveform view:
   * 1. The top panel is a detailed view of the waveform, showing a zoomed-in portion of the audio file.
   * 2. The bottom panel is an overview of the entire waveform, showing the entire audio file. This part of code is from the original template.
   * This design is inspired by the waveform display in some DJ apps like Rekerdbox.
   */
  if (fileLoaded)
  {
    // Draw detailed view

    // Get the bounds, start place and the length of the detailed view
    auto detailBounds = getDetailViewBounds();
    double zoomStart = getZoomStartPosition();
    double zoomLength = audioThumb.getTotalLength() * zoomFactor;

    // Detailed view with gradient waveform
    ColourGradient waveformGradient(
        Colours::red.withAlpha(0.9f),
        0.0f, detailBounds.getY(),
        Colours::yellow.withAlpha(0.7f),
        0.0f, detailBounds.getBottom(),
        false);
    g.setGradientFill(waveformGradient);

    // Then wen can call the draw function with parameters above
    audioThumb.drawChannel(g, detailBounds, zoomStart, zoomStart + zoomLength, 0, 1.0f);

    // Draw loop points in detail view
    if (loopPointA > 0.0 || loopPointB < 1.0)
    {
      drawLoopPoints(g, detailBounds, true);
    }

    // Draw playhead line in the middle of detail view
    g.setColour(Colours::lightgreen.withAlpha(0.9f));
    float playheadX = detailBounds.getX() + (detailBounds.getWidth() * 0.5f);
    g.drawLine(playheadX, detailBounds.getY(), playheadX, detailBounds.getBottom(), 2.0f);
    // Add glow effect to playhead line
    g.setColour(Colours::lightgreen.withAlpha(0.2f));
    g.drawLine(playheadX - 1, detailBounds.getY(), playheadX - 1, detailBounds.getBottom(), 1.0f);
    g.drawLine(playheadX + 1, detailBounds.getY(), playheadX + 1, detailBounds.getBottom(), 1.0f);

    // Draw overview
    g.setColour(Colours::darkgrey.withAlpha(0.4f));
    auto overviewBounds = getOverviewBounds();
    audioThumb.drawChannel(g, overviewBounds, 0, audioThumb.getTotalLength(), 0, 1.0f);

    // Draw loop points in overview
    if (loopPointA > 0.0 || loopPointB < 1.0)
    {
      drawLoopPoints(g, overviewBounds, false);
    }

    // Draw zoom window in overview
    float zoomWindowX = overviewBounds.getX() + (overviewBounds.getWidth() * (zoomStart / audioThumb.getTotalLength()));
    float zoomWindowWidth = overviewBounds.getWidth() * zoomFactor;
    g.setColour(Colours::lightgreen.withAlpha(0.15f));
    g.fillRect((float)zoomWindowX, (float)overviewBounds.getY(), (float)zoomWindowWidth, (float)overviewBounds.getHeight());
    // Add border to zoom window
    g.setColour(Colours::lightgreen.withAlpha(0.3f));
    g.drawRect((float)zoomWindowX, (float)overviewBounds.getY(),
               (float)zoomWindowWidth, (float)overviewBounds.getHeight(), 1.0f);
  }
  else
  {
    // No file loaded state
    g.setColour(Colours::white.withAlpha(0.6f));
    g.setFont(20.0f);
    g.drawText("Load an audio file...", getLocalBounds(),
               Justification::centred, true);
  }
}

void WaveformDisplay::resized()
{
}

void WaveformDisplay::loadURL(URL audioURL)
{
  audioThumb.clear();
  fileLoaded = audioThumb.setSource(new URLInputSource(audioURL));
  if (fileLoaded)
  {
    repaint();
    zoomFactor = getZoomFactor();
  }
}

void WaveformDisplay::changeListenerCallback(ChangeBroadcaster *source)
{
  repaint();
}

void WaveformDisplay::setPositionRelative(double pos)
{
  if (pos != position)
  {
    position = pos;
    repaint();
  }
}

/** Use a Rectangle object to represent the bounds of views.
 * Modified from:
 * @see https://docs.juce.com/master/tutorial_rectangle_advanced.html#tutorial_rectangle_advanced_rectangle_layouts
 */
Rectangle<int> WaveformDisplay::getDetailViewBounds() const
{
  auto bounds = getLocalBounds();
  return bounds.removeFromTop(bounds.getHeight() * splitRatio);
}

/** Use a Rectangle object to represent the bounds of views.
 * Modified from:
 * @see https://docs.juce.com/master/tutorial_rectangle_advanced.html#tutorial_rectangle_advanced_rectangle_layouts
 */
Rectangle<int> WaveformDisplay::getOverviewBounds() const
{
  auto bounds = getLocalBounds();
  bounds.removeFromTop(bounds.getHeight() * splitRatio);
  return bounds;
}

double WaveformDisplay::getZoomStartPosition() const
{
  double zoomStart = position * audioThumb.getTotalLength() - (audioThumb.getTotalLength() * zoomFactor * 0.5);
  return zoomStart;
}

/**
 * Handle mouse down event.
 * When mouse pressed in detail view, we will first record the position and the start position of the zoom window.
 * When mouse pressed in overview, we will calculate the relative position of the mouse and call the onPositionChange function.
 */
void WaveformDisplay::mouseDown(const MouseEvent &event)
{
  if (!fileLoaded)
    return;

  auto detailBounds = getDetailViewBounds();
  auto overviewBounds = getOverviewBounds();

  if (detailBounds.contains(event.position.toInt()))
  {
    dragStartX = event.position.x;
    dragStartPos = position;
  }
  else if (overviewBounds.contains(event.position.toInt()))
  {
    double relativePos = (event.position.x - overviewBounds.getX()) / (double)overviewBounds.getWidth();
    if (onPositionChange)
      onPositionChange(jlimit(0.0, 1.0, relativePos));
  }
}

void WaveformDisplay::mouseDrag(const MouseEvent &event)
{
  if (!fileLoaded)
    return;

  auto detailBounds = getDetailViewBounds();
  if (detailBounds.contains(event.position.toInt()))
  {
    // Implement the smooth dragging by calculate the drag distance and the position delta
    float dragDistance = event.position.x - dragStartX;
    double posDelta = (dragDistance / detailBounds.getWidth()) * zoomFactor;
    double newPos = dragStartPos - posDelta;

    if (onPositionChange)
      onPositionChange(jlimit(0.0, 1.0, newPos));
  }
  else
  {
    mouseDown(event);
  }
}

/**
 * Draw loop points in the waveform display.
 * This part contains annoying calculation to decide the position of the loop points in the detailed view.
 * Full view is easier.
 */
void WaveformDisplay::drawLoopPoints(Graphics &g, const Rectangle<int> &bounds, bool isDetailView)
{
  if (isDetailView)
  {
    // For detail view, draw loop points relative to zoom window
    double relativeLoopA = loopPointA * audioThumb.getTotalLength();
    double relativeLoopB = loopPointB * audioThumb.getTotalLength();

    // Get zoom window position
    double zoomStart = getZoomStartPosition();
    double zoomLength = audioThumb.getTotalLength() * zoomFactor;

    // Draw loop points
    if (relativeLoopA >= zoomStart && relativeLoopA <= zoomStart + zoomLength)
    {
      double relativeA = (relativeLoopA - zoomStart) / zoomLength;
      float xA = bounds.getX() + (bounds.getWidth() * relativeA);
      g.setColour(Colours::red);
      g.drawLine(xA, bounds.getY(), xA, bounds.getBottom(), 2.0f);
    }

    if (relativeLoopB >= zoomStart && relativeLoopB <= zoomStart + zoomLength)
    {
      double relativeB = (relativeLoopB - zoomStart) / zoomLength;
      float xB = bounds.getX() + (bounds.getWidth() * relativeB);
      g.setColour(Colours::blue);
      g.drawLine(xB, bounds.getY(), xB, bounds.getBottom(), 2.0f);
    }
  }
  else
  {
    // For full view, draw loop points relative to full length
    float xA = bounds.getX() + (bounds.getWidth() * loopPointA);
    float xB = bounds.getX() + (bounds.getWidth() * loopPointB);

    g.setColour(Colours::red);
    g.drawLine(xA, bounds.getY(), xA, bounds.getBottom(), 2.0f);
    g.setColour(Colours::blue);
    g.drawLine(xB, bounds.getY(), xB, bounds.getBottom(), 2.0f);
  }
}

void WaveformDisplay::setLoopPoints(double pointA, double pointB)
{
  loopPointA = pointA;
  loopPointB = pointB;
  repaint();
}

/**
 * First I want to use a fixed zoom factor.
 * However for some long music, fixed zoom factor will make the waveform display too small.
 * So I change it into fixed length, and make conversion.
 */
float WaveformDisplay::getZoomFactor() const
{
  // In case the music is shorter than the fixed zoom duration
  if (audioThumb.getTotalLength() > fixedZoomDuration)
    return fixedZoomDuration / audioThumb.getTotalLength();
  return 0.1;
}