#pragma once

#include <JuceHeader.h>
//Functions Declarations 
class MainComponent : public juce::AudioAppComponent,
    public juce::ChangeListener,
    public juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(
        const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void timerCallback() override;

    bool keyPressed(const juce::KeyPress& key) override;

    void changeListenerCallback(
        juce::ChangeBroadcaster* source) override;

    void mouseDown(const juce::MouseEvent& event) override;

private:
    enum TransportState
    {
        Stopped,
        Starting,
        Playing,
        Stopping
    };

    bool loadTrack(const juce::File& file);
    void changeState(TransportState newState);
    void openButtonClicked();
    void playButtonClicked();
    void seekBySeconds(double seconds);
    juce::String formatTime(double seconds);
    void trackSelected();

    juce::File getLibraryDirectory();
    void refreshLibraryList();


    // =========================================================
    // PLAYLIST FUNCTIONS
    // =========================================================

    void createPlaylist();
    void addTrackToPlaylist();
    void removeTrackFromPlaylist();
    void loadPlaylist(int index);

    void playNextTrack();
    void playPreviousTrack();

    void savePlaylists();
    void loadPlaylists();

    void updateShuffleButton();

    void refreshPlaylistDisplay();
    void playPlaylistTrack(int index);




    // =========================================================
    // ONLINE MUSIC INFORMATION
    // =========================================================

    void fetchOnlineMusicInfo(
        juce::String title,
        juce::String artist,
        juce::String album,
        double duration);

    void updateMusicInfo(
        const juce::String& title,
        const juce::String& artist,
        const juce::String& album,
        const juce::String& lyrics,
        const juce::Image& artwork);

    juce::String parseArtistFromFileName(
        const juce::String& fileName);

    juce::String parseTitleFromFileName(
        const juce::String& fileName);


    // Heavy Metal Volume Control
    juce::TextButton openButton;
    juce::TextButton playButton;
    juce::ComboBox libraryBox;

    juce::Slider volumeSlider;
    // SONG PROGRESS BAR
    juce::Slider progressSlider;

    juce::Label currentTimeLabel;
    juce::Label totalTimeLabel;
    juce::Label volumeLabel;


    // =========================================================
    // SONG INFORMATION UI
    // =========================================================

    juce::Label songTitleLabel;
    juce::Label artistLabel;
    juce::Label albumLabel;

    juce::TextButton lyricsButton;
    juce::TextEditor lyricsEditor;

    bool lyricsExpanded = false;

    juce::ImageComponent albumArtComponent;
    juce::Image albumArt;

    juce::Label onlineStatusLabel;

    juce::ImageComponent playIcon;
    juce::ImageComponent pauseIcon;

    juce::Colour lighterPurple = juce::Colour(0xff56009E);
    juce::Colour purple = juce::Colour(0xff6800BD);

    juce::AudioFormatManager formatManager;
    juce::AudioTransportSource transportSource;

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    std::unique_ptr<juce::FileChooser> chooser;

    juce::Array<juce::File> libraryFiles; //maps combobox item ids to files


    juce::TextButton playPlaylistButton;
    juce::Label playbackSourceLabel;




    // =========================================================
    // SHUFFLE AND PLAYLISTS
    // =========================================================

    class PlaylistListModel : public juce::ListBoxModel
    {
    public:
        explicit PlaylistListModel(MainComponent& owner)
            : owner(owner)
        {
        }

        int getNumRows() override;

        void paintListBoxItem(
            int rowNumber,
            juce::Graphics& g,
            int width,
            int height,
            bool rowIsSelected) override;        

        void listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override;

        void selectedRowsChanged(int lastRowSelected) override;

    private:
        MainComponent& owner;
    };

    std::unique_ptr<PlaylistListModel> playlistListModel;


    struct Playlist
    {
        juce::String name;
        juce::Array<juce::File> tracks;
    };

    juce::OwnedArray<Playlist> playlists;

    juce::ComboBox playlistBox;

    juce::TextButton createPlaylistButton;
    juce::TextButton addToPlaylistButton;
    juce::TextButton removeFromPlaylistButton;

    juce::TextButton shuffleButton;
    juce::TextButton previousButton;
    juce::TextButton nextButton;


    juce::ListBox playlistListBox;
    juce::TextButton deletePlaylistButton;

    bool shuffleEnabled = false;

    int currentPlaylistIndex = -1;
    int currentTrackIndex = -1;
    int selectedPlaylistTrackIndex = -1;

    //automatic next song control
    bool autoAdvancePending = false;
    int autoAdvanceDelayTicks = 0;



    juce::ImageComponent soundIcon;

    TransportState state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
