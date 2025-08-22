/*
  ==============================================================================

    PlaylistComponent.h
    Created: 27 Feb 2025 7:55:33pm
    Author:  冯锦炜

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include "Track.h"

//==============================================================================
/**
 * @brief This component manage the playlist.
 * It provides a table displaying tracks, with buttons to add, remove, and load tracks.
 * And it also provides a search box to filter tracks.
 */
class PlaylistComponent : public juce::Component, public TableListBoxModel, public Button::Listener, public TextEditor::Listener, public FileDragAndDropTarget
{
public:
  /**
   * @brief Constructs the playlist component with references to both decks
   * @param deckGUI1 Pointer to the first deck
   * @param deckGUI2 Pointer to the second deck
   */
  PlaylistComponent(DeckGUI *deckGUI1, DeckGUI *_deckGUI2);
  ~PlaylistComponent() override;

  //==============================================================================
  // Component methods
  /**
   * @brief Paint the playlist component
   */
  void paint(juce::Graphics &) override;

  /**
   * @brief Resize the playlist component
   */
  void resized() override;

  //==============================================================================
  // TableListBoxModel methods
  /**
   * @brief Get the number of rows in the table
   * @return int The number of rows
   */
  int getNumRows() override;

  /**
   * @brief Draw the background of a row
   */
  void paintRowBackground(Graphics &, int rowNumber, int width, int height, bool rowIsSelected) override;

  /**
   * @brief Draw the content of a cell
   */
  void paintCell(Graphics &, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;

  /**
   * @brief Creates or updates buttons in action columns
   */
  Component *refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component *existingComponentToUpdate) override;

  //==============================================================================
  // Button and TextEditor methods
  /**
   * @brief Handle button click events
   */
  void buttonClicked(Button *button) override;
  /**
   * @brief Handle text editor text change events
   */
  void textEditorTextChanged(TextEditor &) override;

  //==============================================================================
  // Playlist persistence
  /**
   * @brief Saves playlist to JSON file
   * @see Track::serialize()
   */
  void savePlaylist();

  /**
   * @brief Loads playlist from JSON file
   */
  void loadPlaylist();

  //==============================================================================
  // FileDragAndDropTarget methods
  /**
   * @brief Check if the component is interested in file drag
   * @param files The list of files being dragged
   */
  bool isInterestedInFileDrag(const StringArray &files) override;

  /**
   * @brief Handle files dropped event
   * @param files The list of files dropped
   */
  void filesDropped(const StringArray &files, int x, int y) override;

private:
  //==============================================================================
  // GUI components
  TableListBox tableComponent;
  TextButton addButton{"Add"};
  TextButton removeButton{"Remove"};
  TextEditor searchBox;
  Component controlPanel;

  //==============================================================================
  // Data storage
  std::vector<std::unique_ptr<Track>> tracks; // Owns all tracks
  std::vector<Track *> filteredTracks;        // Non-owning view for search

  //==============================================================================
  DeckGUI *deckGUI1; // Pointer to the first deck
  DeckGUI *deckGUI2; // Pointer to the second deck

  //==============================================================================
  // Helper methods
  /**
   * @brief Add a track to the playlist
   */
  void addTrack();

  /**
   * @brief Remove the selected track from the playlist
   */
  void removeSelectedTrack();

  /**
   * @brief Load the selected track to a deck
   * @param deckGUI The deck to load the track to
   * @param rowNumber The row number of the selected track
   */
  void loadToDeckGUI(DeckGUI *deckGUI, int rowNumber);

  /**
   * @brief Update the search results based on the search query
   */
  void updateSearchResults();

  juce::FileChooser fChooser{"Select a file..."};

  /**
   * @brief Gets the file path for playlist storage.
   * For the playlist persistence feature.
   * @return File object pointing to playlist storage location
   * @see https://docs.juce.com/master/classFile.html
   */
  File getPlaylistFile() const;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistComponent)
};
