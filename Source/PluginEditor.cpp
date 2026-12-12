#include "PluginEditor.h"
#include "BinaryData.h"

PsyNotesAudioProcessorEditor::PsyNotesAudioProcessorEditor (PsyNotesAudioProcessor& p)
    : AudioProcessorEditor (&p),
      audioProcessor (p),
      webView (createWebOptions())
{
    addAndMakeVisible (webView);
    setResizable (true, true);
    setResizeLimits (460, 480, 1600, 1200);
    setSize (780, 620);

    audioProcessor.setOnStateLoadedCallback ([safeThis = juce::Component::SafePointer<PsyNotesAudioProcessorEditor> (this)]
    {
        if (safeThis != nullptr)
            safeThis->pushStateToWebView();
    });

    loadBundledHtml();
}

PsyNotesAudioProcessorEditor::~PsyNotesAudioProcessorEditor()
{
    audioProcessor.setOnStateLoadedCallback (nullptr);
}

juce::WebBrowserComponent::Options PsyNotesAudioProcessorEditor::createWebOptions()
{
    auto options = juce::WebBrowserComponent::Options{}
        .withNativeIntegrationEnabled()
        .withEventListener ("saveState", [this] (const juce::var& payload)
        {
            if (payload.isString())
                audioProcessor.setNoteStateJson (payload.toString());
            else
                audioProcessor.setNoteStateJson (juce::JSON::toString (payload, true));
        })
        .withEventListener ("requestState", [this] (const juce::var&)
        {
            pushStateToWebView();
        })
        .withEventListener ("openUrl", [] (const juce::var& payload)
        {
            juce::String urlStr;
            if (payload.isString())
                urlStr = payload.toString();
            else if (payload.isObject())
                urlStr = payload.getProperty ("url", "").toString();

            if (urlStr.startsWithIgnoreCase ("https://"))
                juce::URL (urlStr).launchInDefaultBrowser();
        });

#if JUCE_WINDOWS
    auto userDataDir = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                           .getChildFile ("PsyNotes")
                           .getChildFile ("WebView2");
    userDataDir.createDirectory();

    options = options
        .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
        .withWinWebView2Options (
            juce::WebBrowserComponent::Options::WinWebView2{}
                .withUserDataFolder (userDataDir)
                .withBackgroundColour (juce::Colour (0xff131314)));
#endif

    return options;
}

void PsyNotesAudioProcessorEditor::loadBundledHtml()
{
    auto uiDir = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                     .getChildFile ("PsyNotes")
                     .getChildFile ("UI");
    uiDir.createDirectory();

    auto htmlFile = uiDir.getChildFile ("index.html");
    htmlFile.replaceWithData (BinaryData::index_html, static_cast<size_t> (BinaryData::index_htmlSize));

    webView.goToURL (juce::URL (htmlFile).toString (false));
}

void PsyNotesAudioProcessorEditor::pushStateToWebView()
{
    const auto json = audioProcessor.getNoteStateJson();
    if (json.isNotEmpty())
    {
        const auto parsed = juce::JSON::parse (json);
        if (! parsed.isVoid())
            webView.emitEventIfBrowserIsVisible ("loadState", parsed);
    }
}

void PsyNotesAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff131314));
}

void PsyNotesAudioProcessorEditor::resized()
{
    webView.setBounds (getLocalBounds());
}
