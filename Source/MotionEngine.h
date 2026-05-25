#pragma once

#include "MotionParameters.h"

namespace motion
{
struct EngineParameters
{
    Shape shape = Shape::push;
    RateMode rateMode = RateMode::sync;
    int rateSyncIndex = 2;
    float freeRateHz = 1.0f;
    float depth = 0.5f;
    float bias = 0.0f;
    float smoothing = 0.2f;
    float curve = 0.0f;
    float randomAmount = 0.1f;
    float swing = 0.0f;
    float floor = 0.0f;
    float ceiling = 1.0f;
    RangeMode rangeMode = RangeMode::normal;
    TargetMode targetMode = TargetMode::gain;
};

struct EngineFrame
{
    float movement = 0.0f;
    float shaped = 0.0f;
    float normalized = 0.0f;
    float gainLinear = 1.0f;
    float gainDb = 0.0f;
};

class MotionEngine
{
public:
    void prepare(double sampleRate) noexcept;
    void reset() noexcept;
    EngineFrame processSample(const EngineParameters&, double bpm, bool isPlaying) noexcept;

private:
    float resolveCycleHz(const EngineParameters&, double bpm) const noexcept;
    float advancePhase(float cycleHz, float swingAmount) noexcept;
    float computeShapeValue(const EngineParameters&, float localPhase) noexcept;
    float applyCurve(float value, float curve) const noexcept;
    float applyRange(const EngineParameters&, float value) const noexcept;
    void updateSmoothing(float amount) noexcept;

    double sampleRate = 44100.0;
    float phase = 0.0f;
    float driftState = 0.0f;
    float randomState = 0.0f;
    float currentSmoothingAmount = -1.0f;
    juce::Random random;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> outputSmoother;
};
}
