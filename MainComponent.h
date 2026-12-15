#pragma once

#include <array>
#include <algorithm>
#include <cmath>
#include <JuceHeader.h>

class SpectrumComponent : public juce::Component,
                          private juce::Timer
{
public:
    SpectrumComponent()
    {
        startTimerHz (30);
        setOpaque (true);
    }

    void setColours (juce::Colour newBackgroundColour,
                     juce::Colour newSpectrumColour)
    {
        backgroundColour = newBackgroundColour;
        spectrumColour = newSpectrumColour;
        repaint();
    }

    void pushBuffer (const juce::AudioSourceChannelInfo& info)
    {
        if (info.buffer == nullptr || info.numSamples <= 0)
            return;

        for (int sample = 0; sample < info.numSamples; ++sample)
        {
            const auto numChannels = juce::jmin (2, info.buffer->getNumChannels());
            auto value = 0.0f;

            for (int channel = 0; channel < numChannels; ++channel)
                value += info.buffer->getSample (channel, info.startSample + sample);

            if (numChannels > 0)
                value /= static_cast<float> (numChannels);

            int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
            fifo.prepareToWrite (1, start1, size1, start2, size2);

            if (size1 > 0)
            {
                fifoBuffer[static_cast<size_t> (start1)] = value;
                fifo.finishedWrite (1);
            }
            else if (size2 > 0)
            {
                fifoBuffer[static_cast<size_t> (start2)] = value;
                fifo.finishedWrite (1);
            }
        }
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (backgroundColour);
        g.setColour (spectrumColour);

        const auto bounds = getLocalBounds().toFloat();
        const auto barWidth = bounds.getWidth() / static_cast<float> (numBars);

        for (int bar = 0; bar < numBars; ++bar)
        {
            const auto height = juce::jlimit (0.0f, bounds.getHeight(),
                                              magnitudes[static_cast<size_t> (bar)]
                                                  * bounds.getHeight());

            g.fillRect (bar * barWidth,
                        bounds.getBottom() - height,
                        juce::jmax (1.0f, barWidth - 1.0f),
                        height);
        }
    }

private:
    static constexpr int fftSize = 1024;
    static constexpr int numBars = 32;

    void timerCallback() override
    {
        int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
        fifo.prepareToRead (fftSize, start1, size1, start2, size2);

        if (size1 + size2 != fftSize)
        {
            if (size1 + size2 > 0)
                fifo.finishedRead (size1 + size2);
            return;
        }

        std::fill (fftData.begin(), fftData.end(), 0.0f);
        std::copy (fifoBuffer.begin() + start1,
                   fifoBuffer.begin() + start1 + size1,
                   fftData.begin());
        std::copy (fifoBuffer.begin() + start2,
                   fifoBuffer.begin() + start2 + size2,
                   fftData.begin() + size1);
        fifo.finishedRead (size1 + size2);

        const auto binRatio = static_cast<double> (fftSize / 2 - 1);

        for (int bar = 0; bar < numBars; ++bar)
        {
            const auto bandStart = static_cast<int> (std::floor (
                std::pow (binRatio, static_cast<double> (bar) / numBars)));
            const auto bandEnd = static_cast<int> (std::ceil (
                std::pow (binRatio, static_cast<double> (bar + 1) / numBars)));

            auto bandMagnitude = 0.0f;
            auto binsInBand = 0;

            for (int bin = juce::jmax (1, bandStart);
                 bin <= juce::jmin (fftSize / 2 - 1, bandEnd);
                 ++bin)
            {
                auto real = 0.0f;
                auto imaginary = 0.0f;

                for (int sample = 0; sample < fftSize; ++sample)
                {
                    const auto phase = 2.0 * juce::MathConstants<double>::pi
                                       * bin * sample / fftSize;
                    const auto value = fftData[static_cast<size_t> (sample)];
                    real += value * static_cast<float> (std::cos (phase));
                    imaginary -= value * static_cast<float> (std::sin (phase));
                }

                bandMagnitude += std::sqrt (real * real + imaginary * imaginary)
                                 / static_cast<float> (fftSize);
                ++binsInBand;
            }

            if (binsInBand > 0)
                bandMagnitude /= static_cast<float> (binsInBand);

            magnitudes[static_cast<size_t> (bar)] = juce::jlimit (
                0.0f, 1.0f, std::pow (bandMagnitude * 40.0f, 0.5f));
        }

        repaint();
    }

    juce::AbstractFifo fifo { fftSize * 2 };
    std::array<float, fftSize * 2> fifoBuffer {};
    std::array<float, fftSize * 2> fftData {};
    std::array<float, numBars> magnitudes {};

    juce::Colour backgroundColour { juce::Colours::black };
    juce::Colour spectrumColour { juce::Colours::violet };
};

// Functions declarations.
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
    void visibilityChanged() override;

    void timerCallback() override;

    bool keyPressed(const juce::KeyPress& key) override;

    void changeListenerCallback(
        juce::ChangeBroadcaster* source) override;

    void mouseDown(const juce::MouseEvent& event) override;
    void mouseUp(const juce::MouseEvent& event) override;

    void trackSelected();                         //
                                                              // Made Public for Library window
    juce::File getLibraryDirectory();       //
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
    void libListButtonClicked();
    void libButtonClicked();     // Calls openNewWindow
    void playButtonClicked();
    void openNewWindow();        // Opens library window
    void openTicketWindow();        // Opens ticketmaster window
    void TicketButtonClicked();
    void seekBySeconds(double seconds);
    juce::String formatTime(double seconds);
    void refreshLibraryList();




    // =========================================================
    // PLAYLIST FUNCTIONS
    // =========================================================

    void createPlaylist();
    void addTrackToPlaylist();
    void removeTrackFromPlaylist();
    void changePlaylistListBoxDisplay();
    void loadPlaylist(int index);

    void playNextTrack();
    void playPreviousTrack();

    void savePlaylists();
    void loadPlaylists();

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
    juce::TextButton libListButton;
    juce::TextButton libButton;
    juce::TextButton TicketButton;
    juce::ComboBox libraryBox;

    juce::Slider volumeSlider;
    // SONG PROGRESS BAR

    juce::Slider progressSlider;

    juce::Label currentTimeLabel;
    juce::Label totalTimeLabel;
    juce::Label volumeLabel;

    //PLAY PAUSE
    juce::ImageComponent playIcon;
    juce::ImageComponent pauseIcon;

    // =========================================================
    // COLORS
    // =========================================================

    juce::Colour lighterPurple = juce::Colour(0xff56009E);
    juce::Colour purple = juce::Colour(0xff6800BD);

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

    SpectrumComponent audioVisualizer;

    juce::Label onlineStatusLabel;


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
    juce::TextButton deletePlaylistButton;
    juce::TextButton displayPlaylistButton;

    juce::ImageComponent shuffleButton;
    juce::ImageComponent shuffledButton;
    juce::ImageComponent previousButton;
    juce::ImageComponent nextButton;
    juce::ImageComponent theSaacComponent;


    juce::ListBox playlistListBox;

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


// Library Window Component
class LibraryComponent : public juce::Component
{
public:
    LibraryComponent();

    ~LibraryComponent() override {}

    void paint(juce::Graphics& g) override
    {
        // Clear the background
        g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

        // Draw custom vector graphics/text
        g.setFont(juce::FontOptions(16.0f));
        g.setColour(juce::Colours::white);
        g.drawText("Your Library!", getLocalBounds(), juce::Justification::centred, true);
    }

    void resized() override
    {
        // Layout and size child components relative to the parent bounds
    }

private:

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LibraryComponent)
};


class TicketWindow : public juce::Component
{
public:
    TicketWindow();

    ~TicketWindow() override {}

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void loadConcerts();
    void openConcertURL(int index);

    juce::Viewport concertViewport;
    juce::Component concertListContent;
    juce::OwnedArray<juce::TextButton> concertButtons;
    juce::StringArray concertURLs;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TicketWindow)
};
