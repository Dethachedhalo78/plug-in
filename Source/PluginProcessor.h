#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

/*
   RECENTER
   --------
   Non converte il segnale in mono: misura il livello medio (RMS, con costante
   di tempo lenta e regolabile) dei canali L e R e applica un guadagno
   correttivo continuo per riportare l'energia media sempre bilanciata al
   centro. La larghezza/differenza stereo (side signal) resta intatta:
   corregge solo lo sbilanciamento di livello "incorporato" nel sample,
   in modo che il pan applicato dopo (nella tua DAW) parta sempre da zero
   reale.

   Parametri:
   - Strength (0-100%): quanta correzione applicare (100% = ricentraggio pieno)
   - Speed (ms): costante di tempo dell'envelope follower. Valori alti (es. 1000-3000ms)
     = correzione molto lenta e stabile, adatta a un bias di panning statico
     tipico dei sample. Valori bassi = reagisce più in fretta ma rischia di
     "seguire" il pan intenzionale del suono, quindi per melodie tienilo alto.
   - Bypass
*/

class RecenterAudioProcessor : public juce::AudioProcessor
{
public:
    RecenterAudioProcessor();
    ~RecenterAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // Meter values esposti per l'editor (gain applicato in dB, per canale)
    std::atomic<float> meterGainL { 0.0f };
    std::atomic<float> meterGainR { 0.0f };

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    double currentSampleRate = 44100.0;

    // envelope follower (potenza media, non ancora sqrt)
    float envPowerL = 0.0f;
    float envPowerR = 0.0f;

    // guadagni correttivi, smoothati per evitare zipper noise
    float smoothedGainL = 1.0f;
    float smoothedGainR = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RecenterAudioProcessor)
};
