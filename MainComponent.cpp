#include "MainComponent.h"
#include "TicketMaster.h"

MainComponent::MainComponent()
    : state(Stopped),
    lyricsExpanded(false)

{
    openButton.setButtonText(" Add New Song ");
    openButton.onClick = [this] { openButtonClicked(); };
    addAndMakeVisible(openButton);

    libListButton.setButtonText(" Display Library List ");
    libListButton.onClick = [this] {libListButtonClicked(); };
    addAndMakeVisible(libListButton);

    libButton.setButtonText(" Open Library ");
    libButton.onClick = [this] {libButtonClicked(); };
    addAndMakeVisible(libButton);

    TicketButton.setButtonText(" Open Ticketmaster ");
    TicketButton.onClick = [this] {TicketButtonClicked(); };
    addAndMakeVisible(TicketButton);

    // =========================================================
    // PLAY PAUSE 
    // =========================================================

    auto playButton = juce::ImageCache::getFromMemory(BinaryData::Play_png, BinaryData::Play_pngSize);
    playIcon.setImage(playButton, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(playIcon);
    playIcon.setVisible(true);
    playIcon.addMouseListener(this, true);

    auto pauseButton = juce::ImageCache::getFromMemory(BinaryData::Pause_png, BinaryData::Pause_pngSize);
    pauseIcon.setImage(pauseButton, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(pauseIcon);
    pauseIcon.setVisible(false);
    pauseIcon.addMouseListener(this, true);


    // =========================================================
    // SONG PROGRESS BAR
    // =========================================================

    progressSlider.setSliderStyle(
        juce::Slider::LinearHorizontal
    );

    progressSlider.setTextBoxStyle(
        juce::Slider::NoTextBox,
        false,
        0,
        0
    );

    progressSlider.setRange(0.0, 1.0, 0.01);


    progressSlider.setRange(0.0, 1.0, 0.01);
    progressSlider.setValue(0.0);

    progressSlider.setColour(
        juce::Slider::trackColourId,
        juce::Colours::red
    );

    progressSlider.setColour(
        juce::Slider::backgroundColourId,
        juce::Colours::darkgrey
    );

    progressSlider.setColour(
        juce::Slider::thumbColourId,
        juce::Colours::white
    );

    progressSlider.setWantsKeyboardFocus(false);

    progressSlider.onValueChange = [this]
        {
            if (transportSource.getLengthInSeconds() > 0.0)
            {
                    transportSource.setPosition(
                    progressSlider.getValue()
                );

                    transportSource.setPosition(
                        progressSlider.getValue()
                    );
            }
        };

    addAndMakeVisible(progressSlider);

    progressSlider.setSliderStyle(juce::Slider::LinearHorizontal);

    // CURRENT TIME

    currentTimeLabel.setText(
        "00:00",
        juce::dontSendNotification
    );

    currentTimeLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white
    );

    currentTimeLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(currentTimeLabel);


    // TOTAL TIME

    totalTimeLabel.setText(
        "00:00",
        juce::dontSendNotification
    );

    totalTimeLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white
    );

    totalTimeLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(totalTimeLabel);

    libraryBox.setTextWhenNothingSelected("Library (empty)");
    libraryBox.onChange = [this] { trackSelected(); };
    addAndMakeVisible(libraryBox);
    libraryBox.setVisible(false);

    formatManager.registerBasicFormats();
    transportSource.addChangeListener(this);

    // =========================================================
    // SONG INFORMATION UI
    // =========================================================

    songTitleLabel.setText(
        "No song selected",
        juce::dontSendNotification
    );

    songTitleLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white
    );

    songTitleLabel.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(26.0f)
            .withStyle("Bold")
        )
    );

    songTitleLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(songTitleLabel);


    artistLabel.setText(
        "Artist",
        juce::dontSendNotification
    );

    artistLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::lightgrey
    );

    artistLabel.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(18.0f)
        )
    );

    artistLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(artistLabel);


    albumLabel.setText(
        "Album",
        juce::dontSendNotification
    );

    albumLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::grey
    );

    albumLabel.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(16.0f)
        )
    );

    albumLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(albumLabel);


    // =========================================================
    // ALBUM ART
    // =========================================================

    albumArtComponent.setImagePlacement(
        juce::RectanglePlacement::centred
        | juce::RectanglePlacement::onlyReduceInSize
    );

    addAndMakeVisible(albumArtComponent);


    // =========================================================
    // AUDIO SPECTRUM VISUALIZER
    // =========================================================

    audioVisualizer.setColours(
        juce::Colours::black,
        juce::Colours::violet
    );

    addAndMakeVisible(audioVisualizer);
    audioVisualizer.setVisible(false);


    // =========================================================
    // LYRICS TAB
    // =========================================================

    // Use ASCII characters only.
    // This avoids the JUCE ASCII assertion caused by Unicode arrows.

    lyricsButton.setButtonText(
        "+  LYRICS"
    );

    lyricsButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colours::black
    );

    lyricsButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white
    );

    lyricsButton.setColour(
        juce::TextButton::buttonOnColourId,
        juce::Colours::darkgrey
    );

    lyricsButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colours::white
    );

    lyricsButton.onClick = [this]
        {
            lyricsExpanded = !lyricsExpanded;

            if (lyricsExpanded)
            {
                lyricsButton.setButtonText(
                    "-  LYRICS"
                );
            }
            else
            {
                lyricsButton.setButtonText(
                    "+  LYRICS"
                );
            }

            resized();
        };

    addAndMakeVisible(lyricsButton);


    lyricsEditor.setMultiLine(true);
    lyricsEditor.setReadOnly(true);
    lyricsEditor.setScrollbarsShown(true);
    lyricsEditor.setCaretVisible(false);
    lyricsEditor.setPopupMenuEnabled(false);

    lyricsEditor.setColour(
        juce::TextEditor::backgroundColourId,
        juce::Colours::black
    );

    lyricsEditor.setColour(
        juce::TextEditor::textColourId,
        juce::Colours::white
    );

    lyricsEditor.setColour(
        juce::TextEditor::outlineColourId,
        juce::Colours::darkgrey
    );

    lyricsEditor.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(17.0f)
        )
    );

    lyricsEditor.setText(
        "Lyrics will appear here...",
        false
    );

    addAndMakeVisible(lyricsEditor);


    // =========================================================
    // ONLINE STATUS
    // =========================================================

    onlineStatusLabel.setText(
        "Online information: Ready",
        juce::dontSendNotification
    );

    onlineStatusLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::grey
    );

    onlineStatusLabel.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(13.0f)
        )
    );

    onlineStatusLabel.setJustificationType(
        juce::Justification::centred
    );

    // Online lookup remains active, but its status text is hidden
    // (No addAndMakeVisible call for onlineStatusLabel.)


    setSize(1100, 700);

    setAudioChannels(0, 2);

    refreshLibraryList();

    //==========================================================================
    // HEAVY METAL VOLUME CONTROL
    //==========================================================================

    volumeSlider.setRange(0.0, 100.0, 1.0);
    volumeSlider.setValue(75.0);

    volumeSlider.setSliderStyle(juce::Slider::LinearVertical);

    volumeSlider.setTextBoxStyle(
        juce::Slider::TextBoxBelow,
        false,
        70,
        25
    );

    volumeSlider.setTextValueSuffix("%");

    volumeSlider.setColour(
        juce::Slider::backgroundColourId,
        juce::Colours::black
    );

    volumeSlider.setColour(
        juce::Slider::trackColourId,
        juce::Colours::darkgrey
    );

    volumeSlider.setColour(
        juce::Slider::thumbColourId,
        juce::Colours::red
    );

    volumeSlider.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colours::white
    );

    volumeSlider.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colours::black
    );

    volumeSlider.setColour(
        juce::Slider::textBoxOutlineColourId,
        juce::Colours::darkgrey
    );

    // Actually change the music volume
    volumeSlider.onValueChange = [this]
        {
            transportSource.setGain(
                static_cast<float>(
                    volumeSlider.getValue() / 100.0
                    )
            );
        };

    addAndMakeVisible(volumeSlider);


    // Volume Label

    volumeLabel.setText(
        "VOLUME",
        juce::dontSendNotification
    );

    volumeLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::white
    );

    volumeLabel.setFont(
        juce::Font(
            juce::FontOptions()
            .withHeight(18.0f)
            .withStyle("Bold")
        )
    );

    volumeLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(volumeLabel);


    //shuffle, previous, next buttons

    auto shuffleImage = juce::ImageCache::getFromMemory(BinaryData::shuffle_png, BinaryData::shuffle_pngSize);
    shuffleButton.setImage(shuffleImage, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(shuffleButton);
    shuffleButton.setVisible(true);
    shuffleButton.addMouseListener(this, true);

    auto shuffledImage = juce::ImageCache::getFromMemory(BinaryData::shuffled_png, BinaryData::shuffled_pngSize);
    shuffledButton.setImage(shuffledImage, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(shuffledButton);
    shuffledButton.setVisible(false);
    shuffledButton.addMouseListener(this, true);


    auto previousImage = juce::ImageCache::getFromMemory(BinaryData::rewind_png, BinaryData::rewind_pngSize);
    previousButton.setImage(previousImage, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(previousButton);
    previousButton.setVisible(true);
    previousButton.addMouseListener(this, true);



    auto nextImage = juce::ImageCache::getFromMemory(BinaryData::skip_png, BinaryData::skip_pngSize);
    nextButton.setImage(nextImage, juce::RectanglePlacement::stretchToFit);
    addAndMakeVisible(nextButton);
    nextButton.setVisible(true);
    nextButton.addMouseListener(this, true);



    playPlaylistButton.setButtonText("Play Playlist");

    playPlaylistButton.onClick = [this]
        {
            if (currentPlaylistIndex >= 0 &&
                currentPlaylistIndex < playlists.size())
            {
                playPlaylistTrack(0);
            }
        };

    addAndMakeVisible(playPlaylistButton);


    //playlist dropdown menu

    playlistBox.setTextWhenNothingSelected(
        "Select Playlist"
    );

    playlistBox.onChange = [this]
        {
            int index = playlistBox.getSelectedId() - 1;

            if (index >= 0)
                loadPlaylist(index);
        };
    addAndMakeVisible(playlistBox);

    playlistListModel =
        std::make_unique<PlaylistListModel>(*this);

    playlistListBox.setModel(
        playlistListModel.get()
    );

    addAndMakeVisible(playlistListBox);

    playlistListBox.setRowHeight(45);

    playlistListBox.setColour(
        juce::ListBox::backgroundColourId,
        juce::Colours::black
    );

    playlistListBox.setColour(
        juce::ListBox::outlineColourId,
        juce::Colours::darkgrey
    );

    playlistListBox.setOutlineThickness(1);

    addAndMakeVisible(playlistListBox);

   




    //create playlist button

    createPlaylistButton.setButtonText("New Playlist");

    createPlaylistButton.onClick = [this]
        {
            createPlaylist();
            refreshPlaylistDisplay();
        };

    addAndMakeVisible(createPlaylistButton);



    //add and remove song buttons

    addToPlaylistButton.setButtonText("Add Song");

    addToPlaylistButton.onClick = [this]
        {
            addTrackToPlaylist();
            refreshPlaylistDisplay();
        };

    addAndMakeVisible(addToPlaylistButton);

    removeFromPlaylistButton.setButtonText("Remove Song");

    removeFromPlaylistButton.onClick = [this]
        {
            removeTrackFromPlaylist();
            refreshPlaylistDisplay();
        };

    addAndMakeVisible(removeFromPlaylistButton);

    //==========================================================================
    // DELETE PLAYLIST BUTTON
    //==========================================================================
    deletePlaylistButton.setButtonText("Delete Playlist");

    deletePlaylistButton.onClick = [this]
        {
            if (currentPlaylistIndex < 0 || currentPlaylistIndex >= playlists.size())
                return;

            juce::AlertWindow::showOkCancelBox(
                juce::MessageBoxIconType::WarningIcon,
                "Delete Playlist",
                "Are you sure you want to delete the playlist \"" + playlists[currentPlaylistIndex]->name + "\"?",
                "Delete",
                "Cancel",
                nullptr,

                juce::ModalCallbackFunction::create(
                    [this](int result)
                    {
                        if (result == 1)  //delete == 1, cancel == 0
                        {
                            playlists.remove(currentPlaylistIndex);

                            currentPlaylistIndex = -1;
                            currentTrackIndex = -1;
                            selectedPlaylistTrackIndex = -1;

                            playlistBox.clear(
                                juce::dontSendNotification
                            );
                            //rebuilds menu
                            for (int i = 0; i < playlists.size(); ++i)
                            {
                                playlistBox.addItem(
                                    playlists[i]->name,
                                    i + 1
                                );
                            }
                            playlistBox.setSelectedId(
                                0,
                                juce::dontSendNotification
                            );

                            refreshPlaylistDisplay();

                            savePlaylists();
                        }
                    }
                )
            );
        };

    addAndMakeVisible(deletePlaylistButton);

    displayPlaylistButton.setButtonText("Open Playlist");

    displayPlaylistButton.onClick = [this]
        {
            changePlaylistListBoxDisplay();
        };

    addAndMakeVisible(displayPlaylistButton);

    //hide all that stuff
    changePlaylistListBoxDisplay();

    // load playlists
    loadPlaylists();



    // Keyboard controls
    setWantsKeyboardFocus(true);

    // Update playback progress 10 times per second
    startTimerHz(10);

    //KEEP THIS AT THE BOTTOM
    setSize(1245, 700);
    resized();
}


void MainComponent::visibilityChanged()
{
    if (isShowing())
        grabKeyboardFocus();
}


MainComponent::~MainComponent()
{

    stopTimer();
    transportSource.stop();
    transportSource.setSource(nullptr);
    readerSource.reset();

    shutdownAudio();
}


void MainComponent::prepareToPlay(
    int samplesPerBlockExpected,
    double sampleRate)
{
    transportSource.prepareToPlay(
        samplesPerBlockExpected,
        sampleRate
    );
}


void MainComponent::getNextAudioBlock(
    const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (transportSource.getTotalLength() <= 0)
    {
        bufferToFill.clearActiveBufferRegion();
        audioVisualizer.pushBuffer(bufferToFill);
        return;
    }

    transportSource.getNextAudioBlock(bufferToFill);
    audioVisualizer.pushBuffer(bufferToFill);
}


void MainComponent::releaseResources()
{
    transportSource.releaseResources();
}


void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff171717));


    //right side bar background
    g.setColour(lighterPurple);
    g.drawRoundedRectangle(getWidth() - 100, 20, 100, getHeight() - 160, 10, 5);
    g.setColour(purple);
    g.fillRoundedRectangle(getWidth() - 100, 20, 100, getHeight() - 160, 10);

    //left side bar background
    g.setColour(lighterPurple);
    g.drawRoundedRectangle(0, 20, 100, getHeight() - 160, 10, 5);
    g.setColour(purple);
    g.fillRoundedRectangle(00, 20, 100, getHeight() - 160, 10);

    //play button background
    g.setColour(lighterPurple);
    g.drawRoundedRectangle(0, getHeight() - 120, getWidth(), getHeight(), 10, 5);
    g.setColour(purple);
    g.fillRoundedRectangle(0, getHeight() - 120, getWidth(), getHeight(), 10);

    if (albumArt.isNull() == false) {
        //album cover background
        g.setColour(lighterPurple);
        g.drawRoundedRectangle(albumArtComponent.getX(), albumArtComponent.getY(), 300, 300, 0, 10);

        //audio visualizer background
        g.setColour(lighterPurple);
        g.drawRoundedRectangle(audioVisualizer.getX(), audioVisualizer.getY(), audioVisualizer.getWidth(), audioVisualizer.getHeight(), 0, 10);
        audioVisualizer.setVisible(true);

        repaint();
    }

    g.setColour(juce::Colour(0xff000000));
    g.drawRect(onlineStatusLabel.getX(), onlineStatusLabel.getY(), onlineStatusLabel.getWidth(), onlineStatusLabel.getHeight());
}


void MainComponent::resized()
{
    openButton.setBounds(
        5,
        30,
        90,
        40
    );

    libraryBox.setBounds(
        110,
        75,
        200,
        40
    );

    playIcon.setBounds(
        (getWidth() / 2) - 30,
        getHeight() - 100,
        60,
        60
    );

    pauseIcon.setBounds(
        (getWidth() / 2) - 30,
        getHeight() - 100,
        60,
        60
    );

// =========================================================
// CENTERED SONG PROGRESS BAR
// =========================================================

    int progressWidth = 500;

    int progressX =
        (getWidth() - progressWidth) / 2;

    currentTimeLabel.setBounds(
        progressX - 55,
        getHeight() - 45,
        50,
        25
    );

    progressSlider.setBounds(
        (getWidth() - 500) / 2,
        getHeight() - 35,
        500,
        20
    );

    totalTimeLabel.setBounds(
        progressX + progressWidth + 5,
        getHeight() - 45,
        50,
        25
    );

    


    // =========================================================
    // ALBUM ART
    // =========================================================

    albumArtComponent.setBounds(
        (getWidth() / 2) - (albumArtComponent.getWidth() / 2),
        getHeight() - (getHeight() / 2 + albumArtComponent.getHeight() - 50),
        300,
        300
    );

    
    // =========================================================
    // LYRICS TAB
    // =========================================================

    lyricsButton.setBounds(
        albumArtComponent.getX() + albumArtComponent.getWidth() + 20,
        albumArtComponent.getY(),
        260,
        35
    );

    if (getWidth() < 1075)
    {
        albumArtComponent.setBounds(
            albumArtComponent.getX() - (1075 - getWidth()) / 2,
            albumArtComponent.getY(),
            albumArtComponent.getWidth(),
            albumArtComponent.getHeight()
        );

        lyricsButton.setBounds(
            lyricsButton.getX() - (1075 - getWidth()) / 2,
            lyricsButton.getY(),
            lyricsButton.getWidth(),
            lyricsButton.getHeight()
        );
    }

    lyricsEditor.setBounds(
        lyricsButton.getX(),
        lyricsButton.getY() + 40,
        260,
        260
    );

    if (lyricsExpanded)
    {
        lyricsEditor.setVisible(true);
    }
    else
    {
        lyricsEditor.setVisible(false);
    }


    // =========================================================
    // SONG INFORMATION
    // =========================================================

    songTitleLabel.setBounds(
        albumArtComponent.getX(),
        albumArtComponent.getY() + albumArtComponent.getHeight() + 30,
        albumArtComponent.getWidth(),
        40
    );

    artistLabel.setBounds(
        albumArtComponent.getX(),
        albumArtComponent.getY() + albumArtComponent.getHeight() + 60,
        albumArtComponent.getWidth(),
        30
    );

    albumLabel.setBounds(
        albumArtComponent.getX(),
        albumArtComponent.getY() + albumArtComponent.getHeight() + 80,
        albumArtComponent.getWidth(),
        30
    );

    audioVisualizer.setBounds(
        lyricsEditor.getX() + (lyricsEditor.getWidth()/2) - 130,
        lyricsEditor.getY() + lyricsEditor.getHeight() + 25,
        260,
        90
    );


    // =========================================================
    // ONLINE STATUS
    // =========================================================

    // Online status label intentionally has no visible bounds.

    libListButton.setBounds(
        5,            // Shift Left Right
        75,             // Height
        90,            // Button Width
        40
    );

    libButton.setBounds(
        5,            // Shift Left Right
        120,             // Height
        90,            // Button Width
        40
    );

    TicketButton.setBounds(
        5,            // Shift Left Right
        165,             // Height
        90,            // Button Width
        40
    );

    // =========================================================
    // VOLUME
    // =========================================================

    volumeSlider.setBounds(getWidth() - 90,
        getHeight() - 360,
        80,
        190
    );

    soundIcon.setBounds(
        getWidth() - 65,
        getHeight() - 395,
        30,
        30
    );

    //playlist controls

    playlistBox.setBounds(
        110,
        getHeight() - 580,
        200,
        30
    );

    createPlaylistButton.setBounds(
        320,
        getHeight() - 580,
        140,
        30
    );

    addToPlaylistButton.setBounds(
        110,
        getHeight() - 540,
        110,
        30
    );

    removeFromPlaylistButton.setBounds(
        230,
        getHeight() - 540,
        110,
        30
    );

    playPlaylistButton.setBounds(
        350,
        getHeight() - 540,
        110,
        30
    );

    deletePlaylistButton.setBounds(
        5,
        255,
        90,
        40
    );

    displayPlaylistButton.setBounds(
        5,
        210,
        90,
        40
    );

    playlistListBox.setBounds(
        110,
        getHeight() - 500,
        350,
        350
    );

    // previous/next/shuffle
    previousButton.setBounds(
        getWidth() / 2 - 200,
        getHeight() - 85,
        30,
        30
    );

    nextButton.setBounds(
        getWidth() / 2 - 130,
        getHeight() - 85,
        30,
        30
    );

    shuffleButton.setBounds(
        getWidth() / 2 + 100,
        getHeight() - 90,
        40,
        40
    );

    shuffledButton.setBounds(
        getWidth() / 2 + 100,
        getHeight() - 90,
        40,
        40
    );


    // playlist song display

    playbackSourceLabel.setBounds(
        albumArtComponent.getX(),
        albumArtComponent.getBottom() + 10,
        albumArtComponent.getWidth(),
        25
    );

   
    
    if (getWidth() < 800) { setSize(800, getHeight()); }
    if (getHeight() < 600) { setSize(getWidth(), 600); }

    if (getWidth() < 1245 && playlistListBox.isVisible() == true) { changePlaylistListBoxDisplay();  }
}


void MainComponent::changeListenerCallback(
    juce::ChangeBroadcaster* source)
{
    if (source == &transportSource)
    {
        if (transportSource.isPlaying())
            changeState(Playing);
        else
            changeState(Stopped);
    }
}


void MainComponent::changeState(
    TransportState newState)
{
    if (state == newState)
        return;

    state = newState;

    switch (state)
    {
    case Stopped:
        playButton.setButtonText("Play");
        playButton.setColour(
            juce::TextButton::buttonColourId,
            juce::Colours::green
        );
        break;

    case Starting:
        playButton.setEnabled(true);
        transportSource.start();
        break;

    case Playing:
        playButton.setButtonText("Pause");
        playButton.setColour(
            juce::TextButton::buttonColourId,
            juce::Colours::red
        );
        break;

    case Stopping:
        transportSource.stop();
        break;
    }
}


juce::File MainComponent::getLibraryDirectory()
{
    auto libraryDir =
        juce::File::getSpecialLocation(
            juce::File::currentExecutableFile)
        .getParentDirectory()
        .getChildFile("library");

    if (!libraryDir.exists())
        libraryDir.createDirectory();

    return libraryDir;
}


void MainComponent::refreshLibraryList()
{
    libraryFiles.clear();
    libraryBox.clear(juce::dontSendNotification);

    auto libraryDir = getLibraryDirectory();

    auto files = libraryDir.findChildFiles(
        juce::File::findFiles,
        false
    );

    int itemId = 1;

    for (auto& f : files)
    {
        if (f.getFileName() == ".gitkeep")
            continue;
        if (f.getFileName() == "playlists.txt")
            continue;

        libraryFiles.add(f);

        libraryBox.addItem(
            f.getFileName(),
            itemId
        );

        ++itemId;
    }
}


// =============================================================
// PARSE ARTIST FROM FILE NAME
// =============================================================

juce::String MainComponent::parseArtistFromFileName(
    const juce::String& fileName)
{
    auto separator =
        fileName.indexOf(" - ");

    if (separator > 0)
    {
        return fileName.substring(
            0,
            separator
        ).trim();
    }

    return {};
}


// =============================================================
// PARSE TITLE FROM FILE NAME
// =============================================================

juce::String MainComponent::parseTitleFromFileName(
    const juce::String& fileName)
{
    auto separator =
        fileName.indexOf(" - ");

    if (separator >= 0)
    {
        return fileName.substring(
            separator + 3
        ).trim();
    }

    return fileName.trim();
}


bool MainComponent::loadTrack(
    const juce::File& file)
{
    auto* reader =
        formatManager.createReaderFor(file);

    if (reader == nullptr)
        return false;


    // =========================================================
    // READ EMBEDDED SONG INFORMATION
    // =========================================================

    juce::String title =
        reader->metadataValues["title"];

    juce::String artist =
        reader->metadataValues["artist"];

    juce::String album =
        reader->metadataValues["album"];


    if (title.isEmpty())
        title = reader->metadataValues["TITLE"];

    if (artist.isEmpty())
        artist = reader->metadataValues["ARTIST"];

    if (album.isEmpty())
        album = reader->metadataValues["ALBUM"];


    // =========================================================
    // FALL BACK TO FILE NAME
    // =========================================================

    if (title.isEmpty())
        title =
        parseTitleFromFileName(
            file.getFileNameWithoutExtension()
        );

    if (artist.isEmpty())
        artist =
        parseArtistFromFileName(
            file.getFileNameWithoutExtension()
        );


    // Stop and remove the current track first
    transportSource.stop();
    transportSource.setSource(nullptr);
    readerSource.reset();


    // Create the new audio source
    auto newSource =
        std::make_unique<juce::AudioFormatReaderSource>(
            reader,
            true
        );


    // Connect the new source to the transport
    transportSource.setSource(
        newSource.get(),
        0,
        nullptr,
        reader->sampleRate
    );


    // Store the source so it stays alive
    readerSource = std::move(newSource);


    // Restore current volume
    transportSource.setGain(
        static_cast<float>(
            volumeSlider.getValue() / 100.0
            )
    );


    // Reset playback state
    transportSource.setPosition(0.0);
    state = Stopped;

    // Reset automatic next-track detection
    autoAdvancePending = false;
    autoAdvanceDelayTicks = 0;


    // Reset progress display for new track
    progressSlider.setRange(
        0.0,
        transportSource.getLengthInSeconds(),
        0.01
    );

    progressSlider.setValue(
        0.0,
        juce::dontSendNotification
    );

    currentTimeLabel.setText(
        "00:00",
        juce::dontSendNotification
    );

    totalTimeLabel.setText(
        formatTime(transportSource.getLengthInSeconds()),
        juce::dontSendNotification
    );


    playButton.setButtonText("Play");

    playButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colours::green
    );

    playButton.setEnabled(true);

    playbackSourceLabel.setText(
        "Playing from: Library",
        juce::dontSendNotification
    );

    playbackSourceLabel.setColour(
        juce::Label::textColourId,
        juce::Colours::lightgrey
    );

    playbackSourceLabel.setJustificationType(
        juce::Justification::centred
    );

    addAndMakeVisible(playbackSourceLabel);


    // =========================================================
    // SHOW LOCAL INFORMATION IMMEDIATELY
    // =========================================================

    songTitleLabel.setText(
        title.isNotEmpty()
        ? title
        : "Searching...",
        juce::dontSendNotification
    );

    artistLabel.setText(
        artist.isNotEmpty()
        ? artist
        : "Searching...",
        juce::dontSendNotification
    );

    albumLabel.setText(
        album.isNotEmpty()
        ? album
        : "Searching...",
        juce::dontSendNotification
    );


    lyricsEditor.setText(
        "Searching for lyrics...",
        false
    );


    albumArtComponent.setImage(
        juce::Image(),
        juce::RectanglePlacement::centred
        | juce::RectanglePlacement::onlyReduceInSize
    );


    onlineStatusLabel.setText(
        "Searching online...",
        juce::dontSendNotification
    );


    // =========================================================
    // SEARCH ONLINE
    // =========================================================

    fetchOnlineMusicInfo(
        title,
        artist,
        album,
        reader->lengthInSamples /
        reader->sampleRate
    );


    return true;
}


// =============================================================
// ONLINE MUSIC INFORMATION
// =============================================================

void MainComponent::fetchOnlineMusicInfo(
    juce::String title,
    juce::String artist,
    juce::String album,
    double duration)
{
    std::thread(
        [this, title, artist, album, duration]()
        {
            juce::String onlineTitle = title;
            juce::String onlineArtist = artist;
            juce::String onlineAlbum = album;

            juce::String lyrics;
            juce::Image artwork;


            // =================================================
            // ITUNES SEARCH
            // =================================================

            if (title.isNotEmpty())
            {
                juce::String searchTerm = title;

                if (artist.isNotEmpty())
                {
                    searchTerm =
                        artist + " " + title;
                }


                auto iTunesURL =
                    juce::URL(
                        "https://itunes.apple.com/search"
                    )
                    .withParameter(
                        "term",
                        searchTerm
                    )
                    .withParameter(
                        "media",
                        "music"
                    )
                    .withParameter(
                        "entity",
                        "song"
                    )
                    .withParameter(
                        "limit",
                        "5"
                    );


                auto iTunesOptions =
                    juce::URL::InputStreamOptions(
                        juce::URL::ParameterHandling::inAddress
                    )
                    .withConnectionTimeoutMs(
                        10000
                    )
                    .withNumRedirectsToFollow(
                        5
                    )
                    .withExtraHeaders(
                        "User-Agent: MetalMachine/1.0\r\n"
                    );


                std::unique_ptr<juce::InputStream>
                    iTunesStream(
                        iTunesURL.createInputStream(
                            iTunesOptions
                        )
                    );


                if (iTunesStream != nullptr)
                {
                    auto iTunesText =
                        iTunesStream
                        ->readEntireStreamAsString();


                    auto iTunesJson =
                        juce::JSON::parse(
                            iTunesText
                        );


                    if (auto* iTunesObject =
                        iTunesJson.getDynamicObject())
                    {
                        auto results =
                            iTunesObject->getProperty(
                                "results"
                            );


                        if (auto* resultArray =
                            results.getArray())
                        {
                            if (!resultArray->isEmpty())
                            {
                                auto bestResult =
                                    resultArray->getFirst();


                                if (auto* resultObject =
                                    bestResult.getDynamicObject())
                                {
                                    auto foundTitle =
                                        resultObject
                                        ->getProperty(
                                            "trackName"
                                        )
                                        .toString();

                                    auto foundArtist =
                                        resultObject
                                        ->getProperty(
                                            "artistName"
                                        )
                                        .toString();

                                    auto foundAlbum =
                                        resultObject
                                        ->getProperty(
                                            "collectionName"
                                        )
                                        .toString();

                                    auto artworkURL =
                                        resultObject
                                        ->getProperty(
                                            "artworkUrl100"
                                        )
                                        .toString();


                                    if (foundTitle.isNotEmpty())
                                        onlineTitle =
                                        foundTitle;

                                    if (foundArtist.isNotEmpty())
                                        onlineArtist =
                                        foundArtist;

                                    if (foundAlbum.isNotEmpty())
                                        onlineAlbum =
                                        foundAlbum;


                                    // =================================================
                                    // DOWNLOAD ALBUM ART
                                    // =================================================

                                    if (artworkURL.isNotEmpty())
                                    {
                                        artworkURL =
                                            artworkURL.replace(
                                                "100x100",
                                                "600x600"
                                            );


                                        auto artworkURLObject =
                                            juce::URL(
                                                artworkURL
                                            );


                                        auto artworkOptions =
                                            juce::URL::InputStreamOptions(
                                                juce::URL::ParameterHandling::inAddress
                                            )
                                            .withConnectionTimeoutMs(
                                                10000
                                            )
                                            .withNumRedirectsToFollow(
                                                5
                                            )
                                            .withExtraHeaders(
                                                "User-Agent: MetalMachine/1.0\r\n"
                                            );


                                        std::unique_ptr<
                                            juce::InputStream>
                                            imageStream(
                                                artworkURLObject
                                                .createInputStream(
                                                    artworkOptions
                                                )
                                            );


                                        if (imageStream != nullptr)
                                        {
                                            juce::MemoryBlock imageData;


                                            imageStream
                                                ->readIntoMemoryBlock(
                                                    imageData
                                                );


                                            artwork =
                                                juce::ImageFileFormat::loadFrom(
                                                    imageData.getData(),
                                                    imageData.getSize()
                                                );
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }


            // =================================================
            // LRCLIB EXACT SEARCH
            // =================================================

            if (onlineTitle.isNotEmpty() &&
                onlineArtist.isNotEmpty())
            {
                auto lyricsURL =
                    juce::URL(
                        "https://lrclib.net/api/get"
                    )
                    .withParameter(
                        "track_name",
                        onlineTitle
                    )
                    .withParameter(
                        "artist_name",
                        onlineArtist
                    );


                if (onlineAlbum.isNotEmpty())
                {
                    lyricsURL =
                        lyricsURL.withParameter(
                            "album_name",
                            onlineAlbum
                        );
                }


                if (duration > 0.0 &&
                    duration <= 3600.0)
                {
                    lyricsURL =
                        lyricsURL.withParameter(
                            "duration",
                            juce::String(
                                juce::roundToInt(
                                    duration
                                )
                            )
                        );
                }


                auto lyricsOptions =
                    juce::URL::InputStreamOptions(
                        juce::URL::ParameterHandling::inAddress
                    )
                    .withConnectionTimeoutMs(
                        10000
                    )
                    .withNumRedirectsToFollow(
                        5
                    )
                    .withExtraHeaders(
                        "User-Agent: MetalMachine/1.0\r\n"
                    );


                std::unique_ptr<juce::InputStream>
                    lyricsStream(
                        lyricsURL.createInputStream(
                            lyricsOptions
                        )
                    );


                if (lyricsStream != nullptr)
                {
                    auto lyricsText =
                        lyricsStream
                        ->readEntireStreamAsString();


                    auto lyricsJson =
                        juce::JSON::parse(
                            lyricsText
                        );


                    if (auto* lyricsObject =
                        lyricsJson.getDynamicObject())
                    {
                        lyrics =
                            lyricsObject
                            ->getProperty(
                                "plainLyrics"
                            )
                            .toString();


                        if (lyrics.isEmpty())
                        {
                            lyrics =
                                lyricsObject
                                ->getProperty(
                                    "syncedLyrics"
                                )
                                .toString();
                        }
                    }
                }
            }


            // =================================================
            // LRCLIB BROAD SEARCH FALLBACK
            // =================================================

            if (lyrics.isEmpty() &&
                onlineTitle.isNotEmpty())
            {
                auto searchTerm =
                    onlineTitle;

                if (onlineArtist.isNotEmpty())
                {
                    searchTerm +=
                        " " + onlineArtist;
                }


                auto lyricsSearchURL =
                    juce::URL(
                        "https://lrclib.net/api/search"
                    )
                    .withParameter(
                        "q",
                        searchTerm
                    );


                auto lyricsSearchOptions =
                    juce::URL::InputStreamOptions(
                        juce::URL::ParameterHandling::inAddress
                    )
                    .withConnectionTimeoutMs(
                        10000
                    )
                    .withNumRedirectsToFollow(
                        5
                    )
                    .withExtraHeaders(
                        "User-Agent: MetalMachine/1.0\r\n"
                    );


                std::unique_ptr<juce::InputStream>
                    lyricsSearchStream(
                        lyricsSearchURL.createInputStream(
                            lyricsSearchOptions
                        )
                    );


                if (lyricsSearchStream != nullptr)
                {
                    auto lyricsSearchText =
                        lyricsSearchStream
                        ->readEntireStreamAsString();


                    auto lyricsSearchJson =
                        juce::JSON::parse(
                            lyricsSearchText
                        );


                    if (auto* resultArray =
                        lyricsSearchJson.getArray())
                    {
                        for (auto& result :
                            *resultArray)
                        {
                            if (auto* resultObject =
                                result.getDynamicObject())
                            {
                                auto resultTitle =
                                    resultObject
                                    ->getProperty(
                                        "trackName"
                                    )
                                    .toString();


                                auto resultArtist =
                                    resultObject
                                    ->getProperty(
                                        "artistName"
                                    )
                                    .toString();


                                bool titleMatches =
                                    resultTitle
                                    .equalsIgnoreCase(
                                        onlineTitle
                                    );


                                bool artistMatches =
                                    onlineArtist.isEmpty()
                                    ||
                                    resultArtist.equalsIgnoreCase(
                                        onlineArtist
                                    );


                                if (titleMatches &&
                                    artistMatches)
                                {
                                    lyrics =
                                        resultObject
                                        ->getProperty(
                                            "plainLyrics"
                                        )
                                        .toString();


                                    if (lyrics.isEmpty())
                                    {
                                        lyrics =
                                            resultObject
                                            ->getProperty(
                                                "syncedLyrics"
                                            )
                                            .toString();
                                    }


                                    if (lyrics.isNotEmpty())
                                        break;
                                }
                            }
                        }
                    }
                }
            }


            // =================================================
            // UPDATE JUCE UI ON MESSAGE THREAD
            // =================================================

            juce::MessageManager::callAsync(
                [this,
                onlineTitle,
                onlineArtist,
                onlineAlbum,
                lyrics,
                artwork]()
                {
                    updateMusicInfo(
                        onlineTitle,
                        onlineArtist,
                        onlineAlbum,
                        lyrics,
                        artwork
                    );
                }
            );
        }
    ).detach();
}


// =============================================================
// UPDATE MUSIC INFORMATION
// =============================================================

void MainComponent::updateMusicInfo(
    const juce::String& title,
    const juce::String& artist,
    const juce::String& album,
    const juce::String& lyrics,
    const juce::Image& artwork)
{
    songTitleLabel.setText(
        title.isNotEmpty()
        ? title
        : "Unknown Song",
        juce::dontSendNotification
    );


    artistLabel.setText(
        artist.isNotEmpty()
        ? artist
        : "Unknown Artist",
        juce::dontSendNotification
    );


    albumLabel.setText(
        album.isNotEmpty()
        ? album
        : "Unknown Album",
        juce::dontSendNotification
    );


    if (lyrics.isNotEmpty())
    {
        lyricsEditor.setText(
            lyrics,
            false
        );

        onlineStatusLabel.setText(
            "Online information loaded",
            juce::dontSendNotification
        );
    }
    else
    {
        lyricsEditor.setText(
            "Lyrics not found.",
            false
        );

        onlineStatusLabel.setText(
            "Song information loaded - lyrics unavailable",
            juce::dontSendNotification
        );
    }


    if (artwork.isValid())
    {
        albumArt = artwork;

        albumArtComponent.setImage(
            albumArt,
            juce::RectanglePlacement::centred
            | juce::RectanglePlacement::onlyReduceInSize
        );
    }
    else
    {
        albumArtComponent.setImage(
            juce::Image(),
            juce::RectanglePlacement::centred
        );
    }
}


void MainComponent::trackSelected()
{
    auto index =
        libraryBox.getSelectedId() - 1;

    playbackSourceLabel.setText(
        "Playing from: Library",
        juce::dontSendNotification
    );

    if (index >= 0 &&
        index < static_cast<int>(
            libraryFiles.size()))
    {
        if (!loadTrack(
            libraryFiles[index]))
        {
            juce::AlertWindow::showMessageBoxAsync(
                juce::MessageBoxIconType::WarningIcon,
                "Playback failed",
                "That library file couldn't be read as audio."
            );
        }
    }
}


void MainComponent::openButtonClicked()
{
    auto libraryDirectory =
        getLibraryDirectory();

    // Allow the user to select any file
    chooser = std::make_unique<juce::FileChooser>(
        "Select an audio file...",
        libraryDirectory
    );

    auto fileChooserFlags =
        juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectFiles;

    chooser->launchAsync(
        fileChooserFlags,
        [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();

            // User cancelled the file chooser
            if (file == juce::File{})
                return;

            // Check the file extension
            auto extension =
                file.getFileExtension()
                .toLowerCase();


            // test whether JUCE can actually read the file
            auto* testReader =
                formatManager.createReaderFor(file);

            if (testReader == nullptr)
            {
                juce::AlertWindow::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Unsupported audio file",
                    "JUCE could not read this file as audio.\n\n"
                    "Please select a supported audio file."
                );

                return;
            }

            // test reader is no longer needed
            delete testReader;


            // copy the file into the library
            auto libraryDir =
                getLibraryDirectory();

            auto destFile =
                libraryDir.getNonexistentChildFile(
                    file.getFileNameWithoutExtension(),
                    file.getFileExtension()
                );

            if (!file.copyFileTo(destFile))
            {
                juce::AlertWindow::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Import failed",
                    "Couldn't copy that file into your library."
                );

                return;
            }


            // update the library list
            refreshLibraryList();


            // load the imported track
            if (!loadTrack(destFile))
            {
                juce::AlertWindow::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Playback failed",
                    "The file was copied to your library, "
                    "but couldn't be loaded for playback."
                );
            }
        }
    );
}


void MainComponent::playButtonClicked()
{
    if (state == Stopped)
        changeState(Starting);

    else if (state == Playing)
        changeState(Stopping);
}

void MainComponent::mouseDown(const juce::MouseEvent& event)
{

    auto location = event.getEventRelativeTo(this).getMouseDownPosition();
    auto playBounds = playIcon.getBounds();
    auto skipBounds = nextButton.getBounds();
    auto rewindBounds = previousButton.getBounds();
    auto shuffleBounds = shuffleButton.getBounds();
    auto easterEgg = theSaacComponent.getBounds();
    if (playBounds.contains(location.getX(), location.getY()) && playIcon.isVisible() == true)
    {
        auto playButton_clicked = juce::ImageCache::getFromMemory(BinaryData::clicked_Play_png, BinaryData::clicked_Play_pngSize);
        playIcon.setImage(playButton_clicked, juce::RectanglePlacement::stretchToFit);
    }
    else if (playBounds.contains(location.getX(), location.getY()) && playIcon.isVisible() == false) {
        auto pauseButton_clicked = juce::ImageCache::getFromMemory(BinaryData::clicked_Pause_png, BinaryData::clicked_Pause_pngSize);
        pauseIcon.setImage(pauseButton_clicked, juce::RectanglePlacement::stretchToFit);
    }
    else if (rewindBounds.contains(location.getX(), location.getY()))
    {
        auto previousImage_clicked = juce::ImageCache::getFromMemory(BinaryData::clicked_Rewind_png, BinaryData::clicked_Rewind_pngSize);
        previousButton.setImage(previousImage_clicked, juce::RectanglePlacement::stretchToFit);
    }
    else if (skipBounds.contains(location.getX(), location.getY()))
    {
        auto nextImage_clicked = juce::ImageCache::getFromMemory(BinaryData::clicked_Skip_png, BinaryData::clicked_Skip_pngSize);
        nextButton.setImage(nextImage_clicked, juce::RectanglePlacement::stretchToFit);
    }
    else if (shuffleBounds.contains(location.getX(), location.getY()))
    {
        auto shuffleImage_clicked = juce::ImageCache::getFromMemory(BinaryData::clicked_shuffle_png, BinaryData::clicked_shuffle_pngSize);
        shuffleButton.setImage(shuffleImage_clicked, juce::RectanglePlacement::stretchToFit);
        shuffledButton.setImage(shuffleImage_clicked, juce::RectanglePlacement::stretchToFit);
    }
    else if (easterEgg.contains(location.getX(), location.getY())) {
        theSaacComponent.setVisible(false);
        theSaacComponent.setEnabled(false);
    }
}

void MainComponent::mouseUp(const juce::MouseEvent& event)
{

    auto location = event.getEventRelativeTo(this).getPosition();
    auto playBounds = playIcon.getBounds();
    auto skipBounds = nextButton.getBounds();
    auto rewindBounds = previousButton.getBounds();
    auto shuffleBounds = shuffleButton.getBounds();
    if (playBounds.contains(location.getX(), location.getY()) && playIcon.isVisible() == true)
    {
        playIcon.setVisible(false);
        pauseIcon.setVisible(true);
        changeState(Starting);
    }
    else if (playBounds.contains(location.getX(), location.getY()) && playIcon.isVisible() == false) {
        playIcon.setVisible(true);
        pauseIcon.setVisible(false);
        changeState(Stopping);
    }
    else if (rewindBounds.contains(location.getX(), location.getY()))
    {
        playPreviousTrack();
    }
    else if (skipBounds.contains(location.getX(), location.getY()))
    {
        playNextTrack();
    }
    else if (shuffleBounds.contains(location.getX(), location.getY()))
    {
        if (shuffleButton.isVisible() == true) { shuffleButton.setVisible(false); shuffledButton.setVisible(true); }
        else { shuffleButton.setVisible(true); shuffledButton.setVisible(false); }
        shuffleEnabled = !shuffleEnabled;
    }

    auto playButton = juce::ImageCache::getFromMemory(BinaryData::Play_png, BinaryData::Play_pngSize);
    playIcon.setImage(playButton, juce::RectanglePlacement::stretchToFit);

    auto pauseButton = juce::ImageCache::getFromMemory(BinaryData::Pause_png, BinaryData::Pause_pngSize);
    pauseIcon.setImage(pauseButton, juce::RectanglePlacement::stretchToFit);

    auto previousImage = juce::ImageCache::getFromMemory(BinaryData::rewind_png, BinaryData::rewind_pngSize);
    previousButton.setImage(previousImage, juce::RectanglePlacement::stretchToFit);

    auto nextImage = juce::ImageCache::getFromMemory(BinaryData::skip_png, BinaryData::skip_pngSize);
    nextButton.setImage(nextImage, juce::RectanglePlacement::stretchToFit);

    auto shuffleImage = juce::ImageCache::getFromMemory(BinaryData::shuffle_png, BinaryData::shuffle_pngSize);
    shuffleButton.setImage(shuffleImage, juce::RectanglePlacement::stretchToFit);

    auto shuffledImage = juce::ImageCache::getFromMemory(BinaryData::shuffled_png, BinaryData::shuffled_pngSize);
    shuffledButton.setImage(shuffledImage, juce::RectanglePlacement::stretchToFit);
}

// =========================================================
// FORMAT TIME: 00:00
// =========================================================

juce::String MainComponent::formatTime(double seconds)
{
    int totalSeconds = juce::jmax(
        0,
        juce::roundToInt(seconds)
    );

    int minutes = totalSeconds / 60;
    int remainingSeconds = totalSeconds % 60;

    return juce::String::formatted(
        "%02d:%02d",
        minutes,
        remainingSeconds
    );
}


// =========================================================
// UPDATE PROGRESS BAR
// =========================================================





void MainComponent::timerCallback()
{
    double totalTime =
        transportSource.getLengthInSeconds();

    double currentTime =
        transportSource.getCurrentPosition();

    if (totalTime <= 0.0)
        return;

    //wait 1 second after song ends

    if (autoAdvancePending)
    {
        --autoAdvanceDelayTicks;

        if (autoAdvanceDelayTicks <= 0)
        {
            autoAdvancePending = false;

            // Play the next playlist track
            playNextTrack();
        }

        return;
    }

    //detect end of song

    if (!transportSource.isPlaying() &&
        currentTime >= totalTime - 0.15)
    {
        autoAdvancePending = true;

        // Timer runs at 10Hz.
        // 10 ticks = approximately 1 second.
        autoAdvanceDelayTicks = 10;

        return;
    }

    //update progress bar
    progressSlider.setRange(
        0.0,
        totalTime,
        0.01
    );

    if (!progressSlider.isMouseButtonDown())
    {
        progressSlider.setValue(
            currentTime,
            juce::dontSendNotification
        );
    }

    currentTimeLabel.setText(
        formatTime(currentTime),
        juce::dontSendNotification
    );

    totalTimeLabel.setText(
        formatTime(totalTime),
        juce::dontSendNotification
    );
}



// =========================================================
// SEEK FORWARD / BACKWARD
// =========================================================

void MainComponent::seekBySeconds(double seconds)
{
    double totalTime =
        transportSource.getLengthInSeconds();

    if (totalTime <= 0.0)
        return;

    double newPosition =
        transportSource.getCurrentPosition() + seconds;

    newPosition = juce::jlimit(
        0.0,
        totalTime,
        newPosition
    );

    transportSource.setPosition(newPosition);

    progressSlider.setValue(
        newPosition,
        juce::dontSendNotification
    );
}


// =========================================================
// KEYBOARD CONTROLS
// =========================================================

bool MainComponent::keyPressed(
    const juce::KeyPress& key)
{
    // SPACEBAR: PLAY / PAUSE
    if (key == juce::KeyPress::spaceKey)
    {
        playButtonClicked();
        return true;
    }

    // LEFT ARROW: REWIND 10 SECONDS
    if (key == juce::KeyPress::leftKey)
    {
        seekBySeconds(-10.0);
        return true;
    }
    // RIGHT ARROW: FORWARD 10 SECONDS
    if (key == juce::KeyPress::rightKey)
    {
        seekBySeconds(10.0);
        return true;
    }

    return false;
}

void MainComponent::libListButtonClicked() {
    //hides playlist if visible
    if (playlistListBox.isVisible() == true && playlistBox.getY() < libraryBox.getBottom()) { changePlaylistListBoxDisplay(); }
    if (libraryBox.isVisible() == true) { libraryBox.setVisible(false); }
    else { libraryBox.setVisible(true); }

    
}

void MainComponent::libButtonClicked()    // libButton function, calls openNewWindow to open the library
{
    openNewWindow();
}

void MainComponent::TicketButtonClicked()    // Opens the Ticketmaster window
{
    openTicketWindow();
}






void MainComponent::playNextTrack()
{
    // Check selected playlist
    if (currentPlaylistIndex < 0 ||
        currentPlaylistIndex >= playlists.size())
        return;

    auto* playlist =
        playlists[currentPlaylistIndex];

    if (playlist->tracks.isEmpty())
        return;

    int numberOfTracks =
        playlist->tracks.size();

    int nextIndex = currentTrackIndex;

    // Shuffle mode
    if (shuffleEnabled && numberOfTracks > 1)
    {
        juce::Random random;

        do
        {
            nextIndex = random.nextInt(numberOfTracks);

        } while (nextIndex == currentTrackIndex);
    }
    else
    {
        nextIndex =
            (currentTrackIndex + 1) % numberOfTracks;
    }

    // Try to load the next valid track
    for (int i = 0; i < numberOfTracks; ++i)
    {
        if (playlist->tracks[nextIndex].existsAsFile())
        {
            if (loadTrack(playlist->tracks[nextIndex]))
            {
                currentTrackIndex = nextIndex;

                playbackSourceLabel.setText(
                    "Playing from: " + playlist->name,
                    juce::dontSendNotification
                );

                changeState(Starting);
                playIcon.setVisible(false);
                pauseIcon.setVisible(true);

                return;
            }
        }

        nextIndex = (nextIndex + 1) % numberOfTracks;
    }

    // No playable tracks found
    state = Stopped;
}



void MainComponent::playPreviousTrack()
{
    if (currentPlaylistIndex < 0 ||
        currentPlaylistIndex >= playlists.size())
        return;

    auto* playlist = playlists[currentPlaylistIndex];

    if (playlist->tracks.isEmpty())
        return;

    currentTrackIndex =
        (currentTrackIndex - 1 +
            playlist->tracks.size()) %
        playlist->tracks.size();

    loadTrack(playlist->tracks[currentTrackIndex]);

    changeState(Starting);
    playIcon.setVisible(false);
    pauseIcon.setVisible(true);
}



void MainComponent::playPlaylistTrack(int index)
{
    if (currentPlaylistIndex < 0 ||
        currentPlaylistIndex >= playlists.size())
        return;

    auto* playlist =
        playlists[currentPlaylistIndex];

    if (index < 0 ||
        index >= playlist->tracks.size())
        return;

    if (loadTrack(playlist->tracks[index]))
    {
        currentTrackIndex = index;

        playbackSourceLabel.setText(
            "Playing from: " + playlist->name,
            juce::dontSendNotification
        );

        changeState(Starting);
        playIcon.setVisible(false);
        pauseIcon.setVisible(true);
    }
}




void MainComponent::createPlaylist()
{
    auto* alert = new juce::AlertWindow(
        "Create Playlist",
        "Enter playlist name:",
        juce::MessageBoxIconType::NoIcon
    );

    alert->addTextEditor(
        "playlistName",
        "My Playlist",
        "Playlist name:"
    );

    alert->addButton("Create", 1);
    alert->addButton("Cancel", 0);

    alert->enterModalState(
        true,
        juce::ModalCallbackFunction::create(
            [this, alert](int result)
            {
                if (result == 1)
                {
                    auto name = alert->getTextEditorContents(
                        "playlistName"
                    ).trim();

                    if (name == "The Saac") {
                        auto thesaac = juce::ImageCache::getFromMemory(BinaryData::thesaac_jpeg, BinaryData::thesaac_jpegSize);
                        theSaacComponent.setImage(thesaac, juce::RectanglePlacement::stretchToFit);
                        addAndMakeVisible(theSaacComponent);
                        theSaacComponent.addMouseListener(this, true);
                        theSaacComponent.setEnabled(true);
                        theSaacComponent.setBounds(
                            0,
                            0,
                            getWidth(),
                            getHeight()
                        );
                    }
                    
                    if (name.isNotEmpty())
                    {
                        auto* playlist = new Playlist();

                        playlist->name = name;

                        playlists.add(playlist);

                        refreshPlaylistDisplay();

                        playlistBox.addItem(
                            playlist->name,
                            playlists.size()
                        );

                        playlistBox.setSelectedId(
                            playlists.size()
                        );

                        savePlaylists();
                        refreshPlaylistDisplay();
                    }
                }

                delete alert;
            }
        ),
        true
    );
}



void MainComponent::addTrackToPlaylist()
{
    if (currentPlaylistIndex < 0 ||
        currentPlaylistIndex >= playlists.size())
        return;

    auto* playlist = playlists[currentPlaylistIndex];

    int index = libraryBox.getSelectedId() - 1;

    if (index < 0 || index >= libraryFiles.size())
        return;

    auto file = libraryFiles[index];

    if (!playlist->tracks.contains(file))
    {
        playlist->tracks.add(file);
        savePlaylists();
        refreshPlaylistDisplay();
    }
}


void MainComponent::removeTrackFromPlaylist()
{
    if (currentPlaylistIndex < 0 ||
        currentPlaylistIndex >= playlists.size())
        return;

    auto* playlist = playlists[currentPlaylistIndex];

    int selectedIndex = selectedPlaylistTrackIndex;

    if (selectedIndex < 0 ||
        selectedIndex >= playlist->tracks.size())
        return;

    playlist->tracks.remove(selectedIndex);

    // Adjust currently playing track index if necessary
    if (currentTrackIndex == selectedIndex)
        currentTrackIndex = -1;

    else if (currentTrackIndex > selectedIndex)
        --currentTrackIndex;

    selectedPlaylistTrackIndex = -1;

    savePlaylists();
    refreshPlaylistDisplay();
}

void MainComponent::changePlaylistListBoxDisplay() {

    //hides library list if visible
    if (libraryBox.isVisible() == true && playlistBox.getY() < libraryBox.getBottom()) { libraryBox.setVisible(false); }

    if (playlistListBox.isVisible() == false) 
    {
        playlistListBox.setVisible(true); 
        playlistBox.setVisible(true);
        createPlaylistButton.setVisible(true);
        addToPlaylistButton.setVisible(true);
        removeFromPlaylistButton.setVisible(true);
        playPlaylistButton.setVisible(true);
        deletePlaylistButton.setVisible(true);
        displayPlaylistButton.setButtonText("Close Playlist");
    }
    else 
    { 
        playlistListBox.setVisible(false);
        playlistBox.setVisible(false);
        createPlaylistButton.setVisible(false);
        addToPlaylistButton.setVisible(false);
        removeFromPlaylistButton.setVisible(false);
        playPlaylistButton.setVisible(false);
        deletePlaylistButton.setVisible(false);
        displayPlaylistButton.setButtonText("Open Playlist");
    }

    if (getWidth() < 1245) { setSize(1245, getHeight()); }

    
}

void MainComponent::loadPlaylist(int index)
{
    if (index < 0 || index >= playlists.size())
        return;

    currentPlaylistIndex = index;
    currentTrackIndex = -1;

    refreshPlaylistDisplay();
}



void MainComponent::savePlaylists()
{
    auto file = getLibraryDirectory()
        .getChildFile("playlists.txt");

    juce::String content;

    for (auto* playlist : playlists)
    {
        content += "[PLAYLIST]\n";
        content += playlist->name + "\n";

        for (auto& track : playlist->tracks)
            content += track.getFullPathName() + "\n";
    }

    file.replaceWithText(content);
}


void MainComponent::loadPlaylists()
{
    auto file = getLibraryDirectory()
        .getChildFile("playlists.txt");

    if (!file.existsAsFile())
        return;

    auto lines = juce::StringArray::fromLines(
        file.loadFileAsString()
    );

    Playlist* currentPlaylist = nullptr;

    for (auto& line : lines)
    {
        if (line == "[PLAYLIST]")
        {
            currentPlaylist = new Playlist();
            playlists.add(currentPlaylist);
        }
        else if (currentPlaylist != nullptr &&
            currentPlaylist->name.isEmpty())
        {
            currentPlaylist->name = line;

            playlistBox.addItem(
                line,
                playlists.size()
            );
        }
        else if (currentPlaylist != nullptr)
        {
            juce::File track(line);

            if (track.existsAsFile())
                currentPlaylist->tracks.add(track);
        }
    }
}


int MainComponent::PlaylistListModel::getNumRows()
{
    if (owner.currentPlaylistIndex < 0 || owner.currentPlaylistIndex >= owner.playlists.size())
    {
        return 0;
    }
    auto* playlist =
        owner.playlists[owner.currentPlaylistIndex];
    return playlist->tracks.size();
}


void MainComponent::PlaylistListModel::paintListBoxItem(
    int rowNumber,
    juce::Graphics& g,
    int width,
    int height,
    bool rowIsSelected)
{
    if (owner.currentPlaylistIndex < 0 ||
        owner.currentPlaylistIndex >= owner.playlists.size())
        return;

    auto* playlist =
        owner.playlists[owner.currentPlaylistIndex];

    if (rowNumber < 0 ||
        rowNumber >= playlist->tracks.size())
        return;

    // background color
    if (rowIsSelected)
        g.fillAll(juce::Colour(0xff333333));
    else
        g.fillAll(juce::Colour(0xff181818));

    // song filename
    auto file = playlist->tracks[rowNumber];

    juce::String songName =
        file.getFileNameWithoutExtension();

    // text colour
    g.setColour(juce::Colours::white);

    // draw song name
    g.setFont(16.0f);

    g.drawText(
        songName,
        15,
        0,
        width - 30,
        height,
        juce::Justification::centredLeft
    );

    // separator line
    g.setColour(juce::Colour(0xff444444));

    g.drawHorizontalLine(
        height - 1,
        10.0f,
        static_cast<float>(width - 10)
    );
}

void MainComponent::PlaylistListModel::listBoxItemDoubleClicked(
    int row,
    const juce::MouseEvent&)
{
    owner.playPlaylistTrack(row);
}


void MainComponent::refreshPlaylistDisplay()
{
    playlistListBox.updateContent();

    playlistListBox.deselectAllRows();

    playlistListBox.repaint();
}

void MainComponent::PlaylistListModel::selectedRowsChanged(
    int lastRowSelected)
{
    owner.selectedPlaylistTrackIndex = lastRowSelected;
}



//===============
//  LIBRARY TAB
//===============

LibraryComponent::LibraryComponent()
{
    setSize(800, 600);                              // 1. Set the initial window size

    auto songs = MainComponent().getLibraryDirectory();
    auto files = songs.findChildFiles(juce::File::findFiles, false);

    std::vector<juce::TextButton*> mySongs; // Vector containing buttons

    int i = 0;
    int posX = 0;
    int posY = 100;

    for (auto& f : files)
    {
        if (posX > 600)             // Check X position
        {
            posX = 0; posY += 100;
        }  // Begin new row

        mySongs.push_back(new juce::TextButton());                  // Create a new button

        mySongs[i]->setButtonText(f.getFileNameWithoutExtension()); // Set button text

        mySongs[i]->onClick = [this] { MainComponent().trackSelected(); };

        addAndMakeVisible(mySongs[i]);                              // Make button visible

        mySongs[i]->setBounds(
            posX,            // Shift Left-Right
            posY,            // Shift Up-Down
            130,             // Button Width
            35               // 35  :)
        );

        // TODO:
        // 
        // IMAGES
        // Add image vector & fill with album covers
        // 
        // ADD BUTTON FUNCTIONALITY
        // Button should return index
        // index should be sent to MainComponent
        // file at selected index should be played

        posX += 150; // Set x pos for next pass
        ++i;         // Increment index count.

    };
}


class MyCustomWindow : public juce::DocumentWindow
{
public:
    MyCustomWindow(const juce::String& name)
        : DocumentWindow(name,
            juce::Desktop::getInstance().getDefaultLookAndFeel()
            .findColour(juce::ResizableWindow::backgroundColourId),
            DocumentWindow::allButtons)
    {
        // Create and set your content component
        setContentOwned(new LibraryComponent, true);

        // Configure window properties
        setResizable(true, true);
        centreWithSize(800, 600);
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        // Close and delete the window when the close button is clicked
        clearContentComponent();
        removeFromDesktop();
        // If managed by unique_ptr, reset or delete here
        setVisible(false);
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MyCustomWindow)
};

class TicketCustomWindow : public juce::DocumentWindow
{
public:
    TicketCustomWindow(const juce::String& name)
        : DocumentWindow(name,
            juce::Desktop::getInstance().getDefaultLookAndFeel()
            .findColour(juce::ResizableWindow::backgroundColourId),
            DocumentWindow::allButtons)
    {
        setContentOwned(new TicketWindow, true);
        setResizable(true, true);
        centreWithSize(800, 600);
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        clearContentComponent();
        removeFromDesktop();
        setVisible(false);
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TicketCustomWindow)
};


std::unique_ptr<MyCustomWindow> newWindow;
std::unique_ptr<TicketCustomWindow> ticketWindow;
void MainComponent::openNewWindow()
{
    // Instantiate the window (use a member variable or heap pointer to persist it)
    newWindow = std::make_unique<MyCustomWindow>("My New Window");
}

void MainComponent::openTicketWindow()
{
    ticketWindow = std::make_unique<TicketCustomWindow>("Concerts");
}

TicketWindow::TicketWindow()
{
    addAndMakeVisible(concertViewport);
    concertViewport.setViewedComponent(&concertListContent, false);
    loadConcerts();
}

void TicketWindow::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void TicketWindow::resized()
{
    concertViewport.setBounds(getLocalBounds());
    concertListContent.setSize(getWidth(), concertButtons.size() * 45);

    for (int i = 0; i < concertButtons.size(); ++i)
        concertButtons[i]->setBounds(10, i * 45, getWidth() - 20, 35);
}

void TicketWindow::loadConcerts()
{
    const auto file = juce::File::getCurrentWorkingDirectory()
        .getChildFile("ticketmaster_event.json");
    const auto json = juce::JSON::parse(file.loadFileAsString());

    if (!json.isArray())
        return;

    for (const auto& event : *json.getArray())
    {
        const auto name = event.getProperty("name", juce::var()).toString();
        const auto url = event.getProperty("url", juce::var()).toString();

        if (name.isEmpty())
            continue;

        auto* button = concertButtons.add(new juce::TextButton(name));
        concertURLs.add(url);
        button->onClick = [this, index = concertButtons.size() - 1]
        {
            openConcertURL(index);
        };
        concertListContent.addAndMakeVisible(button);
    }

    resized();
}

void TicketWindow::openConcertURL(int index)
{
    if (juce::isPositiveAndBelow(index, concertURLs.size()))
        juce::URL(concertURLs[index]).launchInDefaultBrowser();
}
