#pragma once

#include <JuceHeader.h>

namespace motion
{
enum class Shape
{
    push = 0,
    pull,
    drift,
    snap,
    surge,
    human
};

enum class RateMode
{
    sync = 0,
    free
};

enum class RangeMode
{
    normal = 0,
    axisRemap
};

enum class TargetMode
{
    gain = 0,
    filter,
    send,
    pan
};

namespace param
{
static constexpr auto shape = "shape";
static constexpr auto rateSync = "rateSync";
static constexpr auto depth = "depth";
static constexpr auto bias = "bias";
static constexpr auto smoothing = "smoothing";
static constexpr auto rateMode = "rateMode";
static constexpr auto freeRateHz = "freeRateHz";
static constexpr auto curve = "curve";
static constexpr auto random = "random";
static constexpr auto swing = "swing";
static constexpr auto floor = "floor";
static constexpr auto ceiling = "ceiling";
static constexpr auto rangeMode = "rangeMode";
static constexpr auto targetMode = "targetMode";
}

inline const juce::StringArray& getShapeNames()
{
    static const juce::StringArray names { "Push", "Pull", "Drift", "Snap", "Surge", "Human" };
    return names;
}

inline const juce::StringArray& getV1ShapeNames()
{
    static const juce::StringArray names { "Push", "Pull", "Drift", "Snap" };
    return names;
}

inline const juce::StringArray& getRateSyncNames()
{
    static const juce::StringArray names { "1/1", "1/2", "1/4", "1/8", "1/16", "1/32", "1/64" };
    return names;
}

inline const juce::StringArray& getRateModeNames()
{
    static const juce::StringArray names { "Sync", "Free" };
    return names;
}

inline const juce::StringArray& getRangeModeNames()
{
    static const juce::StringArray names { "Normal", "AXIS Remap" };
    return names;
}

inline const juce::StringArray& getTargetModeNames()
{
    static const juce::StringArray names { "Gain", "Filter", "Send", "Pan" };
    return names;
}

inline juce::String percentText(float value)
{
    return juce::String(juce::roundToInt(value * 100.0f)) + "%";
}

inline juce::String biasText(float value)
{
    if (std::abs(value) < 0.005f)
        value = 0.0f;

    return juce::String(value, 2, false).trimCharactersAtEnd("0").trimCharactersAtEnd(".");
}

inline juce::String hertzText(float value)
{
    return juce::String(value, value < 1.0f ? 2 : 1) + " Hz";
}

inline juce::String syncIndexToText(float index)
{
    const auto idx = juce::jlimit(0, getRateSyncNames().size() - 1, juce::roundToInt(index));
    return getRateSyncNames()[idx];
}

inline juce::String choiceText(const juce::StringArray& names, float index)
{
    const auto idx = juce::jlimit(0, names.size() - 1, juce::roundToInt(index));
    return names[idx];
}

inline float syncIndexToNoteLength(int index)
{
    static constexpr std::array<float, 7> noteLengths { 1.0f, 0.5f, 0.25f, 0.125f, 0.0625f, 0.03125f, 0.015625f };
    return noteLengths[static_cast<size_t>(juce::jlimit(0, 6, index))];
}

inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    using Choice = juce::AudioParameterChoice;
    using Float = juce::AudioParameterFloat;

    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<Choice>(
        juce::ParameterID { param::shape, 1 }, "Shape", getShapeNames(), 0));

    params.push_back(std::make_unique<Choice>(
        juce::ParameterID { param::rateSync, 1 }, "Rate Sync", getRateSyncNames(), 2));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::depth, 1 }, "Depth",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.5f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::bias, 1 }, "Bias",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return biasText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::smoothing, 1 }, "Smoothing",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.2f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Choice>(
        juce::ParameterID { param::rateMode, 1 }, "Rate Mode", getRateModeNames(), 0));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::freeRateHz, 1 }, "Free Rate",
        juce::NormalisableRange<float>(0.05f, 20.0f, 0.001f, 0.45f), 1.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return hertzText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::curve, 1 }, "Curve",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return biasText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::random, 1 }, "Random",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.1f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::swing, 1 }, "Swing",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::floor, 1 }, "Floor",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Float>(
        juce::ParameterID { param::ceiling, 1 }, "Ceiling",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 1.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(
            [] (float value, int) { return percentText(value); })));

    params.push_back(std::make_unique<Choice>(
        juce::ParameterID { param::rangeMode, 1 }, "Range Mode", getRangeModeNames(), 0));

    params.push_back(std::make_unique<Choice>(
        juce::ParameterID { param::targetMode, 1 }, "Target Mode", getTargetModeNames(), 0));

    return { params.begin(), params.end() };
}
}
