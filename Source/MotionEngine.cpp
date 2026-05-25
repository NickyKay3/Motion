#include "MotionEngine.h"

namespace motion
{
namespace
{
constexpr float minGainDb = -24.0f;
constexpr float maxGainDb = 6.0f;

float triangleBipolar(float phase) noexcept
{
    const auto wrapped = phase - std::floor(phase);
    return 1.0f - 4.0f * std::abs(wrapped - 0.5f);
}

float smoothStep(float x) noexcept
{
    return x * x * (3.0f - 2.0f * x);
}
}

void MotionEngine::prepare(double newSampleRate) noexcept
{
    sampleRate = juce::jmax(1.0, newSampleRate);
    currentSmoothingAmount = -1.0f;
    updateSmoothing(0.2f);
    reset();
}

void MotionEngine::reset() noexcept
{
    phase = 0.0f;
    driftState = 0.0f;
    randomState = 0.0f;
    outputSmoother.setCurrentAndTargetValue(1.0f);
}

EngineFrame MotionEngine::processSample(const EngineParameters& params, double bpm, bool isPlaying) noexcept
{
    const auto cycleHz = resolveCycleHz(params, bpm);
    const auto localPhase = advancePhase(cycleHz, params.swing);
    const auto shapeValue = computeShapeValue(params, localPhase);

    auto normalized = 0.5f + 0.5f * shapeValue;
    normalized = juce::jlimit(0.0f, 1.0f, normalized);
    normalized = std::pow(normalized, juce::jmap(params.bias, -1.0f, 1.0f, 0.65f, 1.65f));

    auto movement = (normalized - 0.5f) * 2.0f * params.depth;
    movement = juce::jlimit(-1.0f, 1.0f, movement + params.bias * 0.35f);

    const auto ranged = applyRange(params, 0.5f + 0.5f * movement);
    const auto gainDb = juce::jmap(ranged, 0.0f, 1.0f, minGainDb, maxGainDb);
    const auto gainLinearTarget = juce::Decibels::decibelsToGain(gainDb);

    updateSmoothing(params.smoothing);
    outputSmoother.setTargetValue(isPlaying ? gainLinearTarget : 1.0f);

    EngineFrame frame;
    frame.movement = movement;
    frame.shaped = shapeValue;
    frame.normalized = ranged;
    frame.gainLinear = outputSmoother.getNextValue();
    frame.gainDb = juce::Decibels::gainToDecibels(frame.gainLinear, minGainDb);
    return frame;
}

float MotionEngine::resolveCycleHz(const EngineParameters& params, double bpm) const noexcept
{
    if (params.rateMode == RateMode::free)
        return juce::jlimit(0.05f, 20.0f, params.freeRateHz);

    const auto safeBpm = static_cast<float>(juce::jlimit(20.0, 300.0, bpm > 0.0 ? bpm : 120.0));
    const auto quarterNotes = syncIndexToNoteLength(params.rateSyncIndex) * 4.0f;
    const auto cycleSeconds = (60.0f / safeBpm) * quarterNotes;
    return 1.0f / juce::jmax(0.0001f, cycleSeconds);
}

float MotionEngine::advancePhase(float cycleHz, float swingAmount) noexcept
{
    const auto baseIncrement = cycleHz / static_cast<float>(sampleRate);
    const auto cycleProgress = phase - std::floor(phase);
    const auto swingPolarity = cycleProgress < 0.5f ? -1.0f : 1.0f;
    const auto swungIncrement = baseIncrement * (1.0f + swingPolarity * swingAmount * 0.3f);
    phase += swungIncrement;
    phase -= std::floor(phase);
    return phase;
}

float MotionEngine::computeShapeValue(const EngineParameters& params, float localPhase) noexcept
{
    switch (params.shape)
    {
        case Shape::push:
        {
            auto x = smoothStep(localPhase);
            x = std::pow(x, 0.72f);
            return juce::jlimit(-1.0f, 1.0f, x * 2.0f - 1.0f);
        }

        case Shape::pull:
        {
            const auto fastDrop = std::exp(-localPhase * 6.5f);
            const auto recovered = 1.0f - fastDrop;
            return juce::jlimit(-1.0f, 1.0f, recovered * 2.0f - 1.0f);
        }

        case Shape::drift:
        {
            const auto target = std::sin(juce::MathConstants<float>::twoPi * localPhase)
                              + 0.35f * std::sin(juce::MathConstants<float>::twoPi * localPhase * 0.37f + 1.2f);
            driftState += (target - driftState) * 0.016f;
            return juce::jlimit(-1.0f, 1.0f, driftState);
        }

        case Shape::snap:
        {
            const auto snapped = triangleBipolar(localPhase);
            return applyCurve(snapped, 0.65f);
        }

        case Shape::surge:
        {
            const auto attack = juce::jlimit(0.0f, 1.0f, localPhase / 0.42f);
            const auto release = juce::jlimit(0.0f, 1.0f, (localPhase - 0.42f) / 0.58f);
            const auto hold = localPhase < 0.42f ? smoothStep(attack) : 1.0f - smoothStep(release);
            return juce::jlimit(-1.0f, 1.0f, hold * 2.0f - 1.0f);
        }

        case Shape::human:
        {
            const auto base = std::sin(juce::MathConstants<float>::twoPi * localPhase);
            if (localPhase < 0.02f)
                randomState = juce::jmap(random.nextFloat(), -1.0f, 1.0f);

            return juce::jlimit(-1.0f, 1.0f, base + randomState * 0.14f);
        }
    }

    return 0.0f;
}

float MotionEngine::applyCurve(float value, float curve) const noexcept
{
    const auto sign = value < 0.0f ? -1.0f : 1.0f;
    const auto exponent = juce::jmap(curve, -1.0f, 1.0f, 1.8f, 0.45f);
    return sign * std::pow(std::abs(value), exponent);
}

float MotionEngine::applyRange(const EngineParameters& params, float value) const noexcept
{
    auto ranged = juce::jmap(value, 0.0f, 1.0f, params.floor, params.ceiling);
    ranged = juce::jlimit(0.0f, 1.0f, ranged);

    if (params.rangeMode == RangeMode::axisRemap)
        ranged = smoothStep(ranged);

    return ranged;
}

void MotionEngine::updateSmoothing(float amount) noexcept
{
    if (std::abs(amount - currentSmoothingAmount) < 0.0005f)
        return;

    currentSmoothingAmount = amount;
    const auto currentValue = outputSmoother.getCurrentValue();
    outputSmoother.reset(sampleRate, 0.008 + amount * 0.16);
    outputSmoother.setCurrentAndTargetValue(currentValue);
}
}
