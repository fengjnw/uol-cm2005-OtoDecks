/*
  ==============================================================================

    PlaylistComponent.cpp
    Created: 27 Feb 2025 7:55:33pm
    Author:  冯锦炜

  ==============================================================================
*/

#include "PlaylistComponent.h"

//==============================================================================
/**
 * Constructor sets up the table with columns and control panel.
 * Table columns:
 * 1. Track title (300px)
 * 2. Length (100px)
 * 3-5. Action buttons (100px each)
 */
PlaylistComponent::PlaylistComponent(DeckGUI *_deckGUI1, DeckGUI *_deckGUI2)
    : deckGUI1(_deckGUI1), deckGUI2(_deckGUI2)
{
  addAndMakeVisible(tableComponent);
  tableComponent.setModel(this);
  tableComponent.setMultipleSelectionEnabled(true);
  tableComponent.getHeader().addColumn("Track title", 1, 300);
  tableComponent.getHeader().addColumn("Length", 2, 100);
  tableComponent.getHeader().addColumn("", 3, 100);
  tableComponent.getHeader().addColumn("", 4, 100);
  tableComponent.getHeader().addColumn("", 5, 100);

  addAndMakeVisible(controlPanel);
  controlPanel.addAndMakeVisible(addButton);
  controlPanel.addAndMakeVisible(removeButton);
  controlPanel.addAndMakeVisible(searchBox);

  addButton.addListener(this);
  removeButton.addListener(this);
  searchBox.addListener(this);

  searchBox.setTextToShowWhenEmpty("Search tracks...", Colours::grey);
  searchBox.setFont(Font(18.0f));
  updateSearchResults();

  // Style the buttons
  addButton.setColour(TextButton::buttonColourId, Colours::darkgreen.darker());
  removeButton.setColour(TextButton::buttonColourId, Colours::darkred.darker());

  // Style the search box
  searchBox.setColour(TextEditor::backgroundColourId, Colours::black.withAlpha(0.3f));
  searchBox.setColour(TextEditor::textColourId, Colours::white);
  searchBox.setColour(TextEditor::outlineColourId, Colours::grey);

  loadPlaylist();
}

PlaylistComponent::~PlaylistComponent()
{
  savePlaylist();
}

void PlaylistComponent::paint(juce::Graphics &g)
{
  g.fillAll(Colours::darkgrey.darker().darker());
  g.setColour(Colours::black.withAlpha(0.5f));
  g.drawRect(getLocalBounds(), 1);

  tableComponent.setColour(ListBox::backgroundColourId, Colours::darkgrey.darker());
}

/**
 * Resize the playlist component
 * Use a rectangle layout trick:
 * @see https://docs.juce.com/master/tutorial_rectangle_advanced.html#tutorial_rectangle_advanced_rectangle_layouts
 */
void PlaylistComponent::resized()
{
  auto area = getLocalBounds();
  float colW = getWidth() / 12;
  float rowH = getHeight() / 6;

  controlPanel.setBounds(area.removeFromTop(rowH));

  auto controlArea = controlPanel.getLocalBounds();
  addButton.setBounds(controlArea.removeFromLeft(colW));
  removeButton.setBounds(controlArea.removeFromLeft(colW));
  searchBox.setBounds(controlArea);

  tableComponent.setBounds(area);
}

int PlaylistComponent::getNumRows()
{
  return filteredTracks.size();
}

void PlaylistComponent::paintRowBackground(Graphics &g, int rowNumber, int width, int height, bool rowIsSelected)
{
  if (rowIsSelected)
  {
    // Selected row highlight
    g.setColour(Colours::orange.withAlpha(0.5f));
    g.fillAll();
    // Add highlight edge
    g.setColour(Colours::orange.withAlpha(0.7f));
    g.drawHorizontalLine(0, 0.0f, (float)width);
    g.drawHorizontalLine(height - 1, 0.0f, (float)width);
  }
  // Alternate row colors for better readability
  else if (rowNumber % 2)
  {
    g.fillAll(Colours::lightgrey);
  }
  else
  {
    g.fillAll(Colours::grey);
  }
}

void PlaylistComponent::paintCell(Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
  /**
   * Fill the cell with contents in filteredTracks, based on row number and column ID.
   * The first column is the track title, the second column is the track length.
   */
  if (rowNumber < filteredTracks.size())
  {
    if (columnId == 1)
    {
      g.drawText(filteredTracks[rowNumber]->title, 2, 0, width - 4, height,
                 Justification::centred, true);
    }
    else if (columnId == 2)
    {
      g.drawText(filteredTracks[rowNumber]->length, 2, 0, width - 4, height,
                 Justification::centred, true);
    }
  }
}

/**
 * Handles cell component creation and updating for action buttons.
 * Uses component ID format "row:column" for event handling.
 *
 * Column IDs:
 * 3 = Load to Deck 1
 * 4 = Load to Deck 2
 * 5 = Remove track
 */
Component *PlaylistComponent::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component *existingComponentToUpdate)
{
  if (columnId >= 3)
  {
    auto *button = static_cast<TextButton *>(existingComponentToUpdate);
    if (button == nullptr)
    {
      button = new TextButton();
      button->addListener(this);
    }

    button->setComponentID(String(rowNumber) + ":" + String(columnId));

    if (columnId == 3)
    {
      button->setButtonText("Load 1");
      button->setColour(TextButton::buttonColourId, Colours::darkgreen.darker());
    }
    else if (columnId == 4)
    {
      button->setButtonText("Load 2");
      button->setColour(TextButton::buttonColourId, Colours::darkgreen.darker());
    }
    else
    {
      button->setButtonText("Remove");
      button->setColour(TextButton::buttonColourId, Colours::darkred.darker());
    }
    return button;
  }
  return nullptr;
}

/**
 * Handles text change events in the search box.
 * Ensure we have a live search when typing.
 */
void PlaylistComponent::textEditorTextChanged(TextEditor &editor)
{
  if (&editor == &searchBox)
  {
    updateSearchResults();
    tableComponent.updateContent();
  }
}

/**
 * Handle all button click events.
 * - Add/Remove buttons in control panel
 * - Load/Remove buttons in table cells
 *
 * For table buttons, parses component ID to get row and column
 */
void PlaylistComponent::buttonClicked(Button *button)
{
  if (button == &addButton)
  {
    addTrack();
  }
  else if (button == &removeButton)
  {
    removeSelectedTrack();
  }
  else
  {
    String id = button->getComponentID();
    auto tokens = StringArray::fromTokens(id, ":", "");
    if (tokens.size() == 2)
    {
      int row = tokens[0].getIntValue();
      int col = tokens[1].getIntValue();

      if (col == 3)
      {
        loadToDeckGUI(deckGUI1, row);
      }
      else if (col == 4)
      {
        loadToDeckGUI(deckGUI2, row);
      }
      else if (col == 5)
      {
        /**
         * Use a lambda function, to check and remove the specified track from tracks.
         * Learn from:
         * @see https://en.cppreference.com/w/cpp/language/lambda
         */
        auto *trackToRemove = filteredTracks[row];
        tracks.erase(
            std::remove_if(tracks.begin(), tracks.end(),
                           [trackToRemove](const auto &track)
                           {
                             return track.get() == trackToRemove;
                           }),
            tracks.end());

        updateSearchResults();
        tableComponent.deselectAllRows();
        savePlaylist();
      }
    }
  }
}

/**
 * Use the fileChooser code from the DeckGUI class.
 * Add support for multiple file selection.
 */
void PlaylistComponent::addTrack()
{
  auto fileChooserFlags = FileBrowserComponent::canSelectFiles | FileBrowserComponent::canSelectMultipleItems;
  ;
  fChooser.launchAsync(fileChooserFlags, [this](const FileChooser &chooser)
                       {
            File chosenFile = chooser.getResult();
            if (chosenFile.exists()){
              for (const auto &file : chooser.getResults())
              {
                tracks.push_back(std::make_unique<Track>(file));
              }
              updateSearchResults();
              tableComponent.updateContent();
              savePlaylist();
            } });
}

/**
 * Use the same lambda function to remove selected tracks.
 * Learn from:
 * @see https://en.cppreference.com/w/cpp/language/lambda
 */
void PlaylistComponent::removeSelectedTrack()
{
  auto selectedRows = tableComponent.getSelectedRows();
  for (int i = selectedRows.size() - 1; i >= 0; --i)
  {
    int rowNumber = selectedRows[i];
    if (rowNumber >= 0 && rowNumber < filteredTracks.size())
    {
      auto *trackToRemove = filteredTracks[rowNumber];
      tracks.erase(
          std::remove_if(tracks.begin(), tracks.end(), [trackToRemove](const auto &track)
                         { return track.get() == trackToRemove; }),
          tracks.end());
    }
  }
  updateSearchResults();
  tableComponent.deselectAllRows();
  savePlaylist();
}

/**
 *  Load the selected track to the specified deck
 */
void PlaylistComponent::loadToDeckGUI(DeckGUI *deckGUI, int rowNumber)
{
  if (rowNumber >= 0 && rowNumber < filteredTracks.size())
  {
    deckGUI->loadURL(URL{filteredTracks[rowNumber]->file});
  }
}

/**
 *  Update the search results based on the search query
 * Use two vectors:
 * - tracks: owns all Track objects
 * - filteredTracks: non-owning pointers for current view
 */
void PlaylistComponent::updateSearchResults()
{
  filteredTracks.clear();

  String searchTerm = searchBox.getText().toLowerCase();

  /**
   * Show all tracks when search term is empty
   */
  if (searchTerm.isEmpty())
  {
    for (const auto &track : tracks)
    {
      filteredTracks.push_back(track.get());
    }
  }
  else
  {
    for (const auto &track : tracks)
    {
      /**
       * If search term in the track title, add it to the filteredTracks vector
       */
      if (track->title.toLowerCase().contains(searchTerm))
      {
        filteredTracks.push_back(track.get());
      }
    }
  }
  tableComponent.updateContent();
}

/**
 *  Playlist persistence.
 * This function will return a pointer to the playlist file.
 * @see https://docs.juce.com/master/classFile.html
 */
File PlaylistComponent::getPlaylistFile() const
{
  return File::getSpecialLocation(File::userHomeDirectory)
      .getChildFile(".otodeck_playlist.json");
}

/**
 *  Save the playlist to a JSON file.
 * Then ouput this JSON file to update the saved playlist file.
 * Use FileOutputStream to write the JSON file.
 * @see https://docs.juce.com/master/classFileOutputStream.html
 */
void PlaylistComponent::savePlaylist()
{
  Array<var> playlistData;

  for (const auto &track : tracks)
  {
    playlistData.add(track->serialize());
  }

  var json(playlistData);
  File playlistFile = getPlaylistFile();
  playlistFile.deleteFile();
  FileOutputStream outStream(playlistFile);

  if (outStream.openedOk())
  {
    JSON::writeToStream(outStream, json);
    outStream.flush();
  }
}

/**
 *  Load the playlist from the JSON file.
 * Then read the content of the JSON file to build the playlist.
 */
void PlaylistComponent::loadPlaylist()
{
  File playlistFile = getPlaylistFile();
  if (playlistFile.existsAsFile())
  {
    /**
     * Use the parse method from JSON class:
     * @see https://docs.juce.com/master/classJSON.html
     */
    auto json = JSON::parse(playlistFile);
    if (auto *array = json.getArray())
    {
      tracks.clear();
      for (const auto &trackData : *array)
      {
        if (auto track = Track::deserialize(trackData))
        {
          tracks.push_back(std::move(track));
        }
      }
      updateSearchResults();
      tableComponent.updateContent();
    }
  }
}

/**
 *  File drag and drop function.
 * Copy and modify the code from the DeckGUI class.
 */
bool PlaylistComponent::isInterestedInFileDrag(const StringArray &files)
{
  return true;
}

void PlaylistComponent::filesDropped(const StringArray &files, int x, int y)
{
  repaint();
  for (const auto &filename : files)
  {
    File file(filename);
    if (file.existsAsFile())
    {
      tracks.push_back(std::make_unique<Track>(file));
    }
  }
  updateSearchResults();
  tableComponent.updateContent();
  savePlaylist();
}