#include "PluginProcessor.h"
#include "PluginEditor.h"

MotionAudioProcessor::MotionAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", motion::createParameterLayout())
{
    displayHistory.resize(180);
    displayHistory.fill(0.0f);
}

void MotionAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    motionEngine.prepare(sampleRate);
}

void MotionAudioProcessor::releaseResources()
{
}

bool MotionAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void MotionAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const auto params = readParameters();
    const auto bpm = resolveHostTempo();
    const auto playing = isHostPlaying();
    const auto numSamples = buffer.getNumSamples();
    const auto numChannels = juce::jmin(2, buffer.getNumChannels());

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const auto frame = motionEngine.processSample(params, bpm, playing);

        for (int channel = 0; channel < numChannels; ++channel)
            buffer.getWritePointer(channel)[sample] *= frame.gainLinear;

        currentMovement.store(frame.movement, std::memory_order_relaxed);
        currentGainDb.store(frame.gainDb, std::memory_order_relaxed);

        if ((sample & 7) == 0)
            pushDisplaySample(frame.movement);
    }

    for (int channel = numChannels; channel < buffer.getNumChannels(); ++channel)
        buffer.clear(channel, 0, numSamples);
}

void MotionAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (const auto state = apvts.copyState(); state.isValid())
    {
        std::unique_ptr<juce::XmlElement> xml(state.createXml());
        copyXmlToBinary(*xml, destData);
    }
}

void MotionAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState != nullptr && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::String MotionAudioProcessor::getShapeName() const
{
    if (auto* raw = apvts.getRawParameterValue(motion::param::shape))
        return motion::choiceText(motion::getShapeNames(), raw->load());

    return {};
}

juce::String MotionAudioProcessor::getRateName() const
{
    if (auto* raw = apvts.getRawParameterValue(motion::param::rateSync))
        return motion::syncIndexToText(raw->load());

    return {};
}

float MotionAudioProcessor::getCurrentMovement() const noexcept
{
    return currentMovement.load(std::memory_order_relaxed);
}

float MotionAudioProcessor::getCurrentGainDb() const noexcept
{
    return currentGainDb.load(std::memory_order_relaxed);
}

juce::Array<float> MotionAudioProcessor::getDisplayHistory() const
{
    const juce::ScopedLock lock(historyLock);
    return displayHistory;
}

motion::EngineParameters MotionAudioProcessor::readParameters() const
{
    motion::EngineParameters params;
    params.shape = static_cast<motion::Shape>(juce::roundToInt(apvts.getRawParameterValue(motion::param::shape)->load()));
    params.rateMode = static_cast<motion::RateMode>(juce::roundToInt(apvts.getRawParameterValue(motion::param::rateMode)->load()));
    params.rateSyncIndex = juce::roundToInt(apvts.getRawParameterValue(motion::param::rateSync)->load());
    params.freeRateHz = apvts.getRawParameterValue(motion::param::freeRateHz)->load();
    params.depth = apvts.getRawParameterValue(motion::param::depth)->load();
    params.bias = apvts.getRawParameterValue(motion::param::bias)->load();
    params.smoothing = apvts.getRawParameterValue(motion::param::smoothing)->load();
    params.curve = apvts.getRawParameterValue(motion::param::curve)->load();
    params.randomAmount = apvts.getRawParameterValue(motion::param::random)->load();
    params.swing = apvts.getRawParameterValue(motion::param::swing)->load();
    params.floor = apvts.getRawParameterValue(motion::param::floor)->load();
    params.ceiling = apvts.getRawParameterValue(motion::param::ceiling)->load();
    params.rangeMode = static_cast<motion::RangeMode>(juce::roundToInt(apvts.getRawParameterValue(motion::param::rangeMode)->load()));
    params.targetMode = static_cast<motion::TargetMode>(juce::roundToInt(apvts.getRawParameterValue(motion::param::targetMode)->load()));
    return params;
}

double MotionAudioProcessor::resolveHostTempo() const noexcept
{
    if (const auto* currentPlayHead = getPlayHead())
        if (const auto position = currentPlayHead->getPosition())
            if (const auto bpm = position->getBpm())
                return *bpm;

    return 120.0;
}

bool MotionAudioProcessor::isHostPlaying() const noexcept
{
    if (const auto* currentPlayHead = getPlayHead())
        if (const auto position = currentPlayHead->getPosition())
            return position->getIsPlaying();

    return true;
}

void MotionAudioProcessor::pushDisplaySample(float movement)
{
    const juce::ScopedLock lock(historyLock);

    if (displayHistory.size() >= 180)
        displayHistory.remove(0);

    displayHistory.add(movement);
}

juce::AudioProcessorEditor* MotionAudioProcessor::createEditor()
{
    return new MotionAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MotionAudioProcessor();
}
