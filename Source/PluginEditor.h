#pragma once

#include "PluginProcessor.h"
#include "UI/MotionControls.h"

class MotionAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit MotionAudioProcessorEditor(MotionAudioProcessor&);
    ~MotionAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureKnob(motion::ui::MotionKnob&, const juce::String& titleText, std::function<juce::String(float)> formatter);
    void refreshTelemetry();

    MotionAudioProcessor& processor;
    motion::ui::Style style;
    motion::ui::MotionLookAndFeel lookAndFeel;

    motion::ui::MotionKnob depthKnob;
    motion::ui::MotionKnob rateKnob;
    motion::ui::MotionKnob biasKnob;
    motion::ui::MotionKnob smoothingKnob;
    motion::ui::ChoiceTabs shapeTabs;
    motion::ui::MotionDisplay motionDisplay;
    motion::ui::StatusReadout statusReadout;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    SliderAttachment depthAttachment;
    SliderAttachment rateAttachment;
    SliderAttachment biasAttachment;
    SliderAttachment smoothingAttachment;

    juce::Label brandLabel;
    juce::Label taglineLabel;
    juce::Label signatureLabel;
    juce::Label sectionLabel;
    juce::Label productNoteLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MotionAudioProcessorEditor)
};
