#include "MainComponent.h"
#include "TicketMaster.h"

MainComponent::MainComponent()
    : state(Stopped),
    lyricsExpanded(false)
{
    openButton.setButtonText("Open...");
    openButton.onClick = [this] { openButtonClicked(); };
    addAndMakeVisible(openButton);

    libButton.setButtonText(" Open Library ");
    libButton.onClick = [this] {libButtonClicked(); };
    addAndMakeVisible(libButton);

    TicketButton.setButtonText(" Open Ticketmaster ");
    TicketButton.onClick = [this] {TicketButtonClicked(); };
    addAndMakeVisible(TicketButton);

    playButton.setButtonText("Play");
    playButton.onClick = [this] { playButtonClicked(); };
    playButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colours::green
    );
    playButton.setEnabled(false);
    addAndMakeVisible(playButton);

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

    shuffleButton.setButtonText("Shuffle OFF");

    shuffleButton.onClick = [this]
        {
            shuffleEnabled = !shuffleEnabled;
            updateShuffleButton();
        };

    addAndMakeVisible(shuffleButton);


    previousButton.setButtonText("|<");

    previousButton.onClick = [this]
        {
            playPreviousTrack();
        };
    addAndMakeVisible(previousButton);


    nextButton.setButtonText(">|");

    nextButton.onClick = [this]
        {
            playNextTrack();
        };
    addAndMakeVisible(nextButton);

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


    // load playlists
    loadPlaylists();



    // Keyboard controls
    setWantsKeyboardFocus(true);

    // Update playback progress 10 times per second
    startTimerHz(10);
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
    g.fillAll(
        getLookAndFeel().findColour(
            juce::ResizableWindow::backgroundColourId
        )
    );

    //volume bar background
    g.setColour(juce::Colour(0xff56009E));
    g.drawRoundedRectangle(getWidth() - 100, 20, 100, getHeight() - 160, 10, 5);
    g.setColour(juce::Colour(0xff6800BD));
    g.fillRoundedRectangle(getWidth() - 100, 20, 100, getHeight() - 160, 10);

    //play button background
    g.setColour(juce::Colour(0xff56009E));
    g.drawRoundedRectangle(0, getHeight() - 120, getWidth(), getHeight(), 10, 5);
    g.setColour(juce::Colour(0xff6800BD));
    g.fillRoundedRectangle(0, getHeight() - 120, getWidth(), getHeight(), 10);

}


void MainComponent::resized()
{
    openButton.setBounds(
        10,
        10,
        80,
        30
    );

    libButton.setBounds(
        500,            // Shift Left Right
        10,             // Height
        130,            // Button Width
        35
    );

    playButton.setBounds(
        (getWidth() / 2) - 40,
        getHeight() - 100,
        80,
        30
    );

    // =========================================================
// CENTERED SONG PROGRESS BAR
// =========================================================

    int progressWidth = 500;

    int progressX =
        (getWidth() - progressWidth) / 2;

    currentTimeLabel.setBounds(
        progressX - 55,
        getHeight() - 65,
        50,
        25
    );

    progressSlider.setBounds(
        (getWidth() - 500) / 2,
        getHeight() - 55,
        500,
        20
    );

    totalTimeLabel.setBounds(
        progressX + progressWidth + 5,
        getHeight() - 65,
        50,
        25
    );

    libraryBox.setBounds(
        190,
        10,
        300,
        30
    );


    // =========================================================
    // ALBUM ART
    // =========================================================

    albumArtComponent.setBounds(
        30,
        70,
        300,
        300
    );


    // =========================================================
    // LYRICS TAB
    // =========================================================

    lyricsButton.setBounds(
        30,
        380,
        300,
        35
    );


    if (lyricsExpanded)
    {
        lyricsEditor.setVisible(true);

        lyricsEditor.setBounds(
            30,
            420,
            300,
            juce::jmax(
                0,
                juce::jmin(150, getHeight() - 550)
            )
        );
    }
    else
    {
        lyricsEditor.setVisible(false);

        lyricsEditor.setBounds(
            30,
            420,
            300,
            0
        );
    }


    // =========================================================
    // SONG INFORMATION
    // =========================================================

    songTitleLabel.setBounds(
        350,
        75,
        500,
        40
    );

    artistLabel.setBounds(
        350,
        120,
        500,
        30
    );

    albumLabel.setBounds(
        350,
        155,
        500,
        30
    );

    audioVisualizer.setBounds(
        getWidth() - 245,
        getHeight() - 100,
        230,
        90
    );


    // =========================================================
    // ONLINE STATUS
    // =========================================================

    // Online status label intentionally has no visible bounds.

    libButton.setBounds(
        500,            // Shift Left Right
        10,             // Height
        130,            // Button Width
        35
    );

    TicketButton.setBounds(
        700,            // Shift Left Right
        10,             // Height
        130,            // Button Width
        35
    );

    // =========================================================
    // VOLUME
    // =========================================================

    playButton.setBounds(
        (getWidth() / 2) - 40,
        getHeight() - 100,
        80,
        30
    );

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
        getWidth() - 500,
        10,
        200,
        30
    );

    createPlaylistButton.setBounds(
        getWidth() - 275,
        10,
        140,
        30
    );

    addToPlaylistButton.setBounds(
        getWidth() - 275,
        50,
        140,
        30
    );

    removeFromPlaylistButton.setBounds(
        getWidth() - 275,
        90,
        140,
        30
    );

    playlistListBox.setBounds(
        getWidth() - 475,
        getHeight() - 500,
        350,
        350
    );

    // previous/next/shuffle
    previousButton.setBounds(
        getWidth() / 2 - 230,
        getHeight() - 100,
        55,
        30
    );

    nextButton.setBounds(
        getWidth() / 2 - 165,
        getHeight() - 100,
        55,
        30
    );

    playButton.setBounds(
        getWidth() / 2 - 40,
        getHeight() - 100,
        80,
        30
    );

    shuffleButton.setBounds(
        getWidth() / 2 + 100,
        getHeight() - 100,
        110,
        30
    );


    // playlist song display

    playPlaylistButton.setBounds(
        getWidth() - 275,
        130,
        140,
        30
    );

    playbackSourceLabel.setBounds(
        350,
        195,
        500,
        25
    );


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

void MainComponent::updateShuffleButton()
{
    shuffleButton.setButtonText(shuffleEnabled ? "Shuffle: On" : "Shuffle: Off");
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
