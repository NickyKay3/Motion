#include "PluginEditor.h"

MotionAudioProcessorEditor::MotionAudioProcessorEditor(MotionAudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      lookAndFeel(style),
      depthKnob(lookAndFeel, style, true),
      rateKnob(lookAndFeel, style, true),
      biasKnob(lookAndFeel, style, false),
      smoothingKnob(lookAndFeel, style, false),
      shapeTabs(style, processor.apvts, motion::param::shape),
      motionDisplay(style),
      statusReadout(style),
      depthAttachment(processor.apvts, motion::param::depth, depthKnob.slider),
      rateAttachment(processor.apvts, motion::param::rateSync, rateKnob.slider),
      biasAttachment(processor.apvts, motion::param::bias, biasKnob.slider),
      smoothingAttachment(processor.apvts, motion::param::smoothing, smoothingKnob.slider)
{
    setLookAndFeel(&lookAndFeel);

    configureKnob(depthKnob, "Depth", [] (float value) { return motion::percentText(value); });
    configureKnob(rateKnob, "Rate", [] (float value) { return motion::syncIndexToText(value); });
    configureKnob(biasKnob, "Bias", [] (float value) { return motion::biasText(value); });
    configureKnob(smoothingKnob, "Smoothing", [] (float value) { return motion::percentText(value); });

    for (auto* component : std::array<juce::Component*, 6> { &depthKnob, &rateKnob, &biasKnob, &smoothingKnob, &shapeTabs, &motionDisplay })
        addAndMakeVisible(*component);

    addAndMakeVisible(statusReadout);

    brandLabel.setText("MOTION", juce::dontSendNotification);
    brandLabel.setJustificationType(juce::Justification::centred);
    brandLabel.setFont(motion::ui::titleFont(37.0f));
    brandLabel.setColour(juce::Label::textColourId, style.textPrimary);
    addAndMakeVisible(brandLabel);

    taglineLabel.setText("Generate movement. Not automation.", juce::dontSendNotification);
    taglineLabel.setJustificationType(juce::Justification::centred);
    taglineLabel.setFont(motion::ui::bodyFont(12.0f));
    taglineLabel.setColour(juce::Label::textColourId, style.textSecondary);
    addAndMakeVisible(taglineLabel);

    signatureLabel.setText("COOLKALMCOLLECTIVE", juce::dontSendNotification);
    signatureLabel.setJustificationType(juce::Justification::centredRight);
    signatureLabel.setFont(motion::ui::bodyFont(10.0f));
    signatureLabel.setColour(juce::Label::textColourId, style.textMuted.withAlpha(0.42f));
    addAndMakeVisible(signatureLabel);

    sectionLabel.setText("Version 1 / Gain Movement", juce::dontSendNotification);
    sectionLabel.setJustificationType(juce::Justification::centredLeft);
    sectionLabel.setFont(motion::ui::titleFont(12.0f));
    sectionLabel.setColour(juce::Label::textColourId, style.textSecondary);
    addAndMakeVisible(sectionLabel);

    productNoteLabel.setText("Behavior shapes, tempo-synced feel, instant motion.", juce::dontSendNotification);
    productNoteLabel.setJustificationType(juce::Justification::centredRight);
    productNoteLabel.setFont(motion::ui::bodyFont(11.0f));
    productNoteLabel.setColour(juce::Label::textColourId, style.textMuted);
    addAndMakeVisible(productNoteLabel);

    setResizable(false, false);
    setSize(900, 620);
    startTimerHz(30);
    refreshTelemetry();
}

MotionAudioProcessorEditor::~MotionAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void MotionAudioProcessorEditor::paint(juce::Graphics& g)
{
    motion::ui::fillShellBackground(g, getLocalBounds(), style);

    auto topBar = juce::Rectangle<float>(34.0f, 30.0f, static_cast<float>(getWidth() - 68), 64.0f);
    g.setColour(style.surface.withAlpha(0.95f));
    g.fillRoundedRectangle(topBar, 18.0f);
    g.setColour(style.outline);
    g.drawRoundedRectangle(topBar.reduced(0.5f), 18.0f, 1.0f);

    auto accent = juce::Rectangle<float>(86.0f, 150.0f, 440.0f, 280.0f);
    g.setColour(style.accentPrimarySoft.withAlpha(0.08f));
    g.fillEllipse(accent);
    g.setColour(style.accentSecondarySoft.withAlpha(0.05f));
    g.fillEllipse(accent.translated(180.0f, 50.0f));
}

void MotionAudioProcessorEditor::resized()
{
    auto content = getLocalBounds().reduced(32, 28);
    auto header = content.removeFromTop(70);

    auto titleArea = header.withSizeKeepingCentre(320, 58);
    brandLabel.setBounds(titleArea.removeFromTop(38));
    taglineLabel.setBounds(titleArea);
    sectionLabel.setBounds(header.removeFromLeft(220));
    productNoteLabel.setBounds(header.removeFromRight(280));

    content.removeFromTop(10);
    auto topRow = content.removeFromTop(220);
    auto leftColumn = topRow.removeFromLeft(248);
    auto rightColumn = topRow.removeFromRight(248);
    auto centerColumn = topRow;

    depthKnob.setBounds(leftColumn.removeFromTop(206));
    rateKnob.setBounds(rightColumn.removeFromTop(206));
    motionDisplay.setBounds(centerColumn.reduced(8, 0));

    content.removeFromTop(12);
    auto bottomRow = content.removeFromTop(206);
    auto tabsArea = bottomRow.removeFromLeft(430);
    shapeTabs.setBounds(tabsArea.removeFromTop(76));
    tabsArea.removeFromTop(12);

    auto lowerKnobs = tabsArea.removeFromTop(118);
    biasKnob.setBounds(lowerKnobs.removeFromLeft(208));
    lowerKnobs.removeFromLeft(14);
    smoothingKnob.setBounds(lowerKnobs.removeFromLeft(208));

    bottomRow.removeFromLeft(16);
    statusReadout.setBounds(bottomRow);

    signatureLabel.setBounds(getLocalBounds().reduced(42, 22).removeFromBottom(6).removeFromRight(220));
}

void MotionAudioProcessorEditor::timerCallback()
{
    refreshTelemetry();
}

void MotionAudioProcessorEditor::configureKnob(motion::ui::MotionKnob& knob, const juce::String& titleText, std::function<juce::String(float)> formatter)
{
    knob.title.setText(titleText, juce::dontSendNotification);
    knob.slider.onValueChange = [&knob, formatter]
    {
        knob.value.setText(formatter(static_cast<float>(knob.slider.getValue())), juce::dontSendNotification);
    };
    knob.slider.onValueChange();
}

void MotionAudioProcessorEditor::refreshTelemetry()
{
    depthKnob.slider.onValueChange();
    rateKnob.slider.onValueChange();
    biasKnob.slider.onValueChange();
    smoothingKnob.slider.onValueChange();

    motionDisplay.setState(processor.getDisplayHistory(), processor.getCurrentMovement(), processor.getCurrentGainDb(), processor.getShapeName());

    statusReadout.setValues(
        { "Shape", "Sync Rate", "Depth", "Bias", "Smoothing" },
        {
            processor.getShapeName(),
            processor.getRateName(),
            motion::percentText(processor.apvts.getRawParameterValue(motion::param::depth)->load()),
            motion::biasText(processor.apvts.getRawParameterValue(motion::param::bias)->load()),
            motion::percentText(processor.apvts.getRawParameterValue(motion::param::smoothing)->load())
        });
}
