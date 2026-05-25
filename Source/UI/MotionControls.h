#pragma once

#include "../MotionParameters.h"
#include "MotionStyle.h"

namespace motion::ui
{
class MotionLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    explicit MotionLookAndFeel(Style&);

    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider&) override;
    juce::Slider::SliderLayout getSliderLayout(juce::Slider&) override;
    void drawLabel(juce::Graphics&, juce::Label&) override;

private:
    Style& style;
};

class MotionKnob final : public juce::Component
{
public:
    MotionKnob(juce::LookAndFeel&, const Style&, bool largeStyle);

    void paint(juce::Graphics&) override;
    void resized() override;

    juce::Slider slider;
    juce::Label title;
    juce::Label value;
    const bool isLarge;

private:
    const Style& style;
};

class ChoiceTabs final : public juce::Component
{
public:
    ChoiceTabs(const Style&, juce::AudioProcessorValueTreeState&, const juce::String& paramId);

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    class ShapeButton final : public juce::TextButton
    {
    public:
        ShapeButton(const juce::String& text, const Style& styleRef);
        void paintButton(juce::Graphics&, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

        bool selected = false;

    private:
        const Style& style;
    };

    void refreshButtonStyles();
    void syncFromParameter();
    void syncFromParameterValue(float newValue);
    void selectIndex(int newIndex);

    const Style& style;
    juce::AudioProcessorValueTreeState& apvts;
    juce::String parameterId;
    juce::OwnedArray<ShapeButton> buttons;
    std::unique_ptr<juce::ParameterAttachment> attachment;
    int selectedIndex = 0;
};

class MotionDisplay final : public juce::Component
{
public:
    explicit MotionDisplay(const Style&);

    void setState(const juce::Array<float>& historyValues, float movementValue, float gainDbValue, const juce::String& shapeText);
    void paint(juce::Graphics&) override;

private:
    const Style& style;
    juce::Array<float> history;
    float movement = 0.0f;
    float gainDb = 0.0f;
    juce::String shape;
};

class StatusReadout final : public juce::Component
{
public:
    explicit StatusReadout(const Style&);

    void setValues(const juce::StringArray& labels, const juce::StringArray& values);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    const Style& style;
    juce::OwnedArray<juce::Label> labelComponents;
    juce::OwnedArray<juce::Label> valueComponents;
};
}
