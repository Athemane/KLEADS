#include "PluginEditor.h"

#include "JuceMidiFileWriter.h"
#include "PluginProcessor.h"

#include "Core/Generation/MidiGenerator.h"
#include "Shared/Localization/Strings.h"

#include <array>
#include <charconv>
#include <cstdint>
#include <string>
#include <string_view>

namespace {

[[nodiscard]] kleads::localization::Language detectLanguage() {
    return juce::SystemStats::getUserLanguage().startsWithIgnoreCase("fr")
               ? kleads::localization::Language::french
               : kleads::localization::Language::english;
}

[[nodiscard]] juce::String toJuceString(std::string_view text) {
    return juce::String::fromUTF8(text.data(), static_cast<int>(text.size()));
}

} // namespace

KleadsAudioProcessorEditor::KleadsAudioProcessorEditor(KleadsAudioProcessor& processorIn)
    : juce::AudioProcessorEditor(processorIn), processor_(processorIn), language_(detectLanguage()) {
    const auto setLabel = [this](juce::Label& label, kleads::localization::StringId id) {
        label.setText(localized(id), juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(label);
    };

    setLabel(tonicLabel_, kleads::localization::StringId::tonic);
    setLabel(scaleLabel_, kleads::localization::StringId::scale);
    setLabel(measuresLabel_, kleads::localization::StringId::measures);
    setLabel(densityLabel_, kleads::localization::StringId::density);
    setLabel(seedLabel_, kleads::localization::StringId::seed);

    constexpr std::array tonicIds{
        kleads::localization::StringId::tonicC,
        kleads::localization::StringId::tonicCSharp,
        kleads::localization::StringId::tonicD,
        kleads::localization::StringId::tonicDSharp,
        kleads::localization::StringId::tonicE,
        kleads::localization::StringId::tonicF,
        kleads::localization::StringId::tonicFSharp,
        kleads::localization::StringId::tonicG,
        kleads::localization::StringId::tonicGSharp,
        kleads::localization::StringId::tonicA,
        kleads::localization::StringId::tonicASharp,
        kleads::localization::StringId::tonicB};
    for (std::size_t index = 0; index < tonicIds.size(); ++index)
        tonicCombo_.addItem(localized(tonicIds[index]), static_cast<int>(index + 1));
    tonicCombo_.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(tonicCombo_);

    constexpr std::array scaleIds{
        kleads::localization::StringId::scaleMinor,
        kleads::localization::StringId::scalePhrygian,
        kleads::localization::StringId::scaleHarmonicMinor,
        kleads::localization::StringId::scalePhrygianDominant,
        kleads::localization::StringId::scaleDorian,
        kleads::localization::StringId::scaleMajor};
    for (std::size_t index = 0; index < scaleIds.size(); ++index)
        scaleCombo_.addItem(localized(scaleIds[index]), static_cast<int>(index + 1));
    scaleCombo_.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(scaleCombo_);

    for (const int count : {1, 2, 4, 8})
        measuresCombo_.addItem(juce::String(count), count);
    measuresCombo_.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(measuresCombo_);

    densitySlider_.setSliderStyle(juce::Slider::LinearHorizontal);
    densitySlider_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 64, 24);
    densitySlider_.setRange(0.0, 1.0, 0.01);
    densitySlider_.setValue(0.65, juce::dontSendNotification);
    addAndMakeVisible(densitySlider_);

    seedEditor_.setInputRestrictions(10, "0123456789");
    seedEditor_.setText("12345", juce::dontSendNotification);
    addAndMakeVisible(seedEditor_);
    lockSeedToggle_.setButtonText(localized(kleads::localization::StringId::lockSeed));
    lockSeedToggle_.setToggleState(true, juce::dontSendNotification);
    addAndMakeVisible(lockSeedToggle_);

    generateButton_.setButtonText(localized(kleads::localization::StringId::generate));
    generateButton_.onClick = [this] { generatePattern(); };
    addAndMakeVisible(generateButton_);
    testC4Button_.setButtonText(localized(kleads::localization::StringId::testC4));
    testC4Button_.onClick = [this] { processor_.requestTestC4(); };
    addAndMakeVisible(testC4Button_);
    saveMidiButton_.setButtonText(localized(kleads::localization::StringId::saveMidi));
    saveMidiButton_.onClick = [this] { saveMidiAs(); };
    addAndMakeVisible(saveMidiButton_);
    dragMidiButton_.setButtonText(localized(kleads::localization::StringId::dragMidiToDaw));
    dragMidiButton_.onClick = [this] { startMidiDrag(); };
    addAndMakeVisible(dragMidiButton_);

    setSize(640, 440);
}

juce::String KleadsAudioProcessorEditor::localized(kleads::localization::StringId id) const {
    return toJuceString(kleads::localization::text(id, language_));
}

void KleadsAudioProcessorEditor::paint(juce::Graphics& graphics) {
    graphics.fillAll(juce::Colour(0xffc0c0c0));
    graphics.setColour(juce::Colours::black);
    graphics.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    graphics.drawFittedText(localized(kleads::localization::StringId::appName),
                            getLocalBounds().removeFromTop(42), juce::Justification::centred, 1);
}

void KleadsAudioProcessorEditor::resized() {
    auto bounds = getLocalBounds().reduced(16);
    bounds.removeFromTop(48);

    auto row = bounds.removeFromTop(68);
    const auto columnWidth = row.getWidth() / 3;
    const auto setComboColumn = [](juce::Rectangle<int> column,
                                   juce::Label& label,
                                   juce::ComboBox& combo) {
        label.setBounds(column.removeFromTop(22));
        combo.setBounds(column.removeFromTop(32));
    };
    setComboColumn(row.removeFromLeft(columnWidth), tonicLabel_, tonicCombo_);
    setComboColumn(row.removeFromLeft(columnWidth), scaleLabel_, scaleCombo_);
    setComboColumn(row, measuresLabel_, measuresCombo_);

    bounds.removeFromTop(8);
    row = bounds.removeFromTop(66);
    auto densityBounds = row.removeFromLeft(row.getWidth() / 2);
    densityLabel_.setBounds(densityBounds.removeFromTop(22));
    densitySlider_.setBounds(densityBounds.removeFromTop(32));
    auto seedBounds = row;
    seedLabel_.setBounds(seedBounds.removeFromTop(22));
    auto seedControls = seedBounds.removeFromTop(32);
    seedEditor_.setBounds(seedControls.removeFromLeft(100).reduced(0, 2));
    lockSeedToggle_.setBounds(seedControls.reduced(4, 0));

    bounds.removeFromTop(8);
    row = bounds.removeFromTop(52);
    const auto buttonWidth = row.getWidth() / 3;
    generateButton_.setBounds(row.removeFromLeft(buttonWidth).reduced(4));
    testC4Button_.setBounds(row.removeFromLeft(buttonWidth).reduced(4));
    saveMidiButton_.setBounds(row.reduced(4));

    bounds.removeFromTop(8);
    dragMidiButton_.setBounds(bounds.removeFromTop(54).reduced(4));
}

void KleadsAudioProcessorEditor::generatePattern() {
    std::uint32_t seed = 0;
    if (lockSeedToggle_.getToggleState()) {
        const auto seedText = seedEditor_.getText().toStdString();
        const auto parsed = std::from_chars(seedText.data(), seedText.data() + seedText.size(), seed);
        if (parsed.ec != std::errc{} || parsed.ptr != seedText.data() + seedText.size())
            seed = 0;
    } else {
        seed = static_cast<std::uint32_t>(juce::Random::getSystemRandom().nextInt());
        seedEditor_.setText(juce::String(static_cast<juce::int64>(seed)), juce::dontSendNotification);
    }

    kleads::core::GenerationParameters parameters;
    parameters.tonic = static_cast<std::uint8_t>(tonicCombo_.getSelectedId() - 1);
    parameters.scale = static_cast<kleads::core::Scale>(scaleCombo_.getSelectedId() - 1);
    parameters.measures = static_cast<std::uint8_t>(measuresCombo_.getSelectedId());
    parameters.density = densitySlider_.getValue();
    parameters.seed = seed;
    processor_.setPattern(kleads::core::generatePattern(parameters), seed);
}

void KleadsAudioProcessorEditor::saveMidiAs() {
    fileChooser_ = std::make_unique<juce::FileChooser>(
        localized(kleads::localization::StringId::saveMidi), juce::File{}, "*.mid");
    const auto safeThis = juce::Component::SafePointer<KleadsAudioProcessorEditor>(this);
    fileChooser_->launchAsync(juce::FileBrowserComponent::saveMode |
                                  juce::FileBrowserComponent::canSelectFiles |
                                  juce::FileBrowserComponent::warnAboutOverwriting,
                              [safeThis](const juce::FileChooser& chooser) {
                                  if (safeThis == nullptr)
                                      return;
                                  auto destination = chooser.getResult();
                                  if (destination == juce::File{})
                                      return;
                                  if (!destination.hasFileExtension("mid"))
                                      destination = destination.withFileExtension("mid");
                                  const auto pattern = safeThis->processor_.getPatternSnapshot();
                                  const auto data = kleads::core::makeMidiExportData(
                                      pattern.notes, safeThis->processor_.getTempoBpm());
                                  (void) kleads::plugin::writeMidiFile(destination, data);
                              });
}

void KleadsAudioProcessorEditor::startMidiDrag() {
    const auto pattern = processor_.getPatternSnapshot();
    const auto data = kleads::core::makeMidiExportData(pattern.notes, processor_.getTempoBpm());
    dragTempFile_ = juce::File::getSpecialLocation(juce::File::tempDirectory)
                        .getChildFile("Kleads_" + juce::String(static_cast<juce::int64>(processor_.getSeed())) +
                                      ".mid");
    if (!kleads::plugin::writeMidiFile(dragTempFile_, data))
        return;

    juce::StringArray files;
    files.add(dragTempFile_.getFullPathName());
    const auto safeThis = juce::Component::SafePointer<KleadsAudioProcessorEditor>(this);
    const auto tempFile = dragTempFile_;
    const bool started = juce::DragAndDropContainer::performExternalDragDropOfFiles(
        files, false, this, [safeThis, tempFile] {
            if (safeThis != nullptr)
                safeThis->dragTempFile_ = juce::File{};
            tempFile.deleteFile();
        });
    if (!started) {
        dragTempFile_.deleteFile();
        dragTempFile_ = juce::File{};
    }
}
