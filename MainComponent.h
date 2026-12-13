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

    void trackSelected();

    juce::File getLibraryDirectory();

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
    void libButtonClicked();     // Calls openNewWindow
    void playButtonClicked();
    void openNewWindow();        // Opens library window
	void openTicketWindow();        // Opens ticketmaster window
    void TicketButtonClicked();
    void seekBySeconds(double seconds);
    juce::String formatTime(double seconds);

    void refreshLibraryList();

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
    juce::TextButton libButton;
    juce::TextButton TicketButton;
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


    juce::AudioFormatManager formatManager;
    juce::AudioTransportSource transportSource;

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    std::unique_ptr<juce::FileChooser> chooser;

    juce::Array<juce::File> libraryFiles; //maps combobox item ids to files

    juce::ImageComponent soundIcon;

    TransportState state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};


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

    void paint(juce::Graphics& g) override
    {
        // Clear the background
        g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

        // Draw custom vector graphics/text
        g.setFont(juce::FontOptions(16.0f));
        g.setColour(juce::Colours::white);
        g.drawText("Your Ticket Window!", getLocalBounds(), juce::Justification::centred, true);
    }

    void resized() override
    {
        // Layout and size child components relative to the parent bounds
    }

private:

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TicketWindow)
};
