#pragma once
#include <JuceHeader.h>
class BeautyBufferAudioProcessor : public juce::AudioProcessor {
public:
    BeautyBufferAudioProcessor();
    ~BeautyBufferAudioProcessor() override;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Beauty Buffer"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState apvts;
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    double currentSampleRate = 44100.0;
    juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> delay_3R4S { 96000 };
    juce::dsp::DryWetMixer<float> delayMix_3R4S;
    juce::dsp::Reverb reverb_LRLN;
    juce::dsp::DryWetMixer<float> reverbMix_LRLN;
    // distortion_XSZT — inline
    juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> smPreDelay_CSVF { 96000 };
    juce::dsp::Chorus<float> smMod_CSVF,smDens_CSVF;
    juce::dsp::Reverb smReverb_CSVF;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,juce::dsp::IIR::Coefficients<float>> smEqH_CSVF,smEqL_CSVF;
    juce::dsp::DryWetMixer<float> smWet_CSVF;
    // stereowidth_LAWN inline
    juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> tapeDly_JOR6 { 96000 };
    juce::dsp::Chorus<float> tapeFlutter_JOR6;
    juce::dsp::DryWetMixer<float> tapeMix_JOR6;
    juce::dsp::Gain<float> inputGainDsp, outputGainDsp;
    std::atomic<float> vuLevel { 0.0f };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BeautyBufferAudioProcessor)
};
