#include "PluginProcessor.h"
#include "PluginEditor.h"

RecenterAudioProcessor::RecenterAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

RecenterAudioProcessor::~RecenterAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout RecenterAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "strength", 1 }, "Strength",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 100.0f, "%"));

    params.push_back (std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "speed", 1 }, "Speed",
        juce::NormalisableRange<float> (20.0f, 5000.0f, 1.0f, 0.4f), 1200.0f, "ms"));

    params.push_back (std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { "bypass", 1 }, "Bypass", false));

    return { params.begin(), params.end() };
}

void RecenterAudioProcessor::prepareToPlay (double sampleRate, int /*samplesPerBlock*/)
{
    currentSampleRate = sampleRate;
    envPowerL = envPowerR = 0.0f;
    smoothedGainL = smoothedGainR = 1.0f;
}

void RecenterAudioProcessor::releaseResources() {}

bool RecenterAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

void RecenterAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    if (buffer.getNumChannels() < 2)
        return;

    auto* left  = buffer.getWritePointer (0);
    auto* right = buffer.getWritePointer (1);
    const int numSamples = buffer.getNumSamples();

    const float strength = apvts.getRawParameterValue ("strength")->load() / 100.0f;
    const float speedMs   = apvts.getRawParameterValue ("speed")->load();
    const bool  bypass    = apvts.getRawParameterValue ("bypass")->load() > 0.5f;

    // costante di tempo dell'envelope follower (lenta, regolabile)
    const float tauSeconds = juce::jmax (0.005f, speedMs / 1000.0f);
    const float envCoeff = std::exp (-1.0f / (float) (currentSampleRate * tauSeconds));

    // smoothing veloce del guadagno applicato (5 ms) per evitare artefatti
    const float gainCoeff = std::exp (-1.0f / (float) (currentSampleRate * 0.005));

    for (int i = 0; i < numSamples; ++i)
    {
        const float l = left[i];
        const float r = right[i];

        envPowerL = envCoeff * envPowerL + (1.0f - envCoeff) * (l * l);
        envPowerR = envCoeff * envPowerR + (1.0f - envCoeff) * (r * r);

        const float envL = std::sqrt (envPowerL) + 1.0e-9f;
        const float envR = std::sqrt (envPowerR) + 1.0e-9f;

        float targetGainL = 1.0f;
        float targetGainR = 1.0f;

        const float total = envL + envR;
        if (total > 1.0e-7f)
        {
            const float avg = total * 0.5f;
            targetGainL = juce::jlimit (0.1f, 4.0f, avg / envL);
            targetGainR = juce::jlimit (0.1f, 4.0f, avg / envR);
        }

        smoothedGainL = gainCoeff * smoothedGainL + (1.0f - gainCoeff) * targetGainL;
        smoothedGainR = gainCoeff * smoothedGainR + (1.0f - gainCoeff) * targetGainR;

        const float appliedGainL = 1.0f + strength * (smoothedGainL - 1.0f);
        const float appliedGainR = 1.0f + strength * (smoothedGainR - 1.0f);

        if (! bypass)
        {
            left[i]  = l * appliedGainL;
            right[i] = r * appliedGainR;
        }
    }

    meterGainL.store (juce::Decibels::gainToDecibels (smoothedGainL, -60.0f));
    meterGainR.store (juce::Decibels::gainToDecibels (smoothedGainR, -60.0f));
}

juce::AudioProcessorEditor* RecenterAudioProcessor::createEditor()
{
    return new RecenterAudioProcessorEditor (*this);
}

bool RecenterAudioProcessor::hasEditor() const { return true; }

const juce::String RecenterAudioProcessor::getName() const { return "Recenter"; }

bool RecenterAudioProcessor::acceptsMidi() const { return false; }
bool RecenterAudioProcessor::producesMidi() const { return false; }
bool RecenterAudioProcessor::isMidiEffect() const { return false; }
double RecenterAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int RecenterAudioProcessor::getNumPrograms() { return 1; }
int RecenterAudioProcessor::getCurrentProgram() { return 0; }
void RecenterAudioProcessor::setCurrentProgram (int) {}
const juce::String RecenterAudioProcessor::getProgramName (int) { return {}; }
void RecenterAudioProcessor::changeProgramName (int, const juce::String&) {}

void RecenterAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void RecenterAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RecenterAudioProcessor();
}
