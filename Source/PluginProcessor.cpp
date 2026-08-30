#include "PluginProcessor.h"
#include "PluginEditor.h"
BeautyBufferAudioProcessor::BeautyBufferAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo()).withOutput("Output",juce::AudioChannelSet::stereo())),
      apvts(*this,nullptr,"Parameters",createParameterLayout()) {}
BeautyBufferAudioProcessor::~BeautyBufferAudioProcessor() {}
juce::AudioProcessorValueTreeState::ParameterLayout BeautyBufferAudioProcessor::createParameterLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("INPUT_GAIN","Input Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("OUTPUT_GAIN","Output Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("DELAY_DELAY_MS_3R4S","Delay Time",juce::NormalisableRange<float>(1.0f,2000.0f,0.01f),250.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("DELAY_FEEDBACK_3R4S","Delay Feedback",juce::NormalisableRange<float>(0.0f,95.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("DELAY_MIX_3R4S","Delay Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),30.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("REVERB_SIZE_LRLN","Reverb Size",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),60.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("REVERB_DAMP_LRLN","Reverb Damping",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("REVERB_MIX_LRLN","Reverb Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("DISTORTION_DRIVE_XSZT","Distortion Drive",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),30.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("DISTORTION_MIX_XSZT","Distortion Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),60.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MIX_CSVF","Supermassive Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_WIDTH_CSVF","Supermassive Width",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),70.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_PREDELAY_CSVF","Supermassive Pre-Delay",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),20.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_WARP_CSVF","Supermassive Warp",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_FEEDBACK_CSVF","Supermassive Feedback",juce::NormalisableRange<float>(0.0f,95.0f,0.01f),50.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_DENSITY_CSVF","Supermassive Density",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),60.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MODRATE_CSVF","Supermassive Mod Rate",juce::NormalisableRange<float>(0.1f,5.0f,1.0f,0.5f),0.5f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_MODDEPTH_CSVF","Supermassive Mod Depth",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),30.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_EQHIGH_CSVF","Supermassive EQ High",juce::NormalisableRange<float>(-12.0f,12.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("SUPERMASSIVE_EQLOW_CSVF","Supermassive EQ Low",juce::NormalisableRange<float>(-12.0f,12.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("STEREOWIDTH_WIDTH_LAWN","Width Width",juce::NormalisableRange<float>(0.0f,200.0f,0.01f),120.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("TAPEDELAY_TIME_JOR6","Tape Delay Time",juce::NormalisableRange<float>(50.0f,1000.0f,0.01f),300.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("TAPEDELAY_FEEDBACK_JOR6","Tape Delay Feedback",juce::NormalisableRange<float>(0.0f,95.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("TAPEDELAY_FLUTTER_JOR6","Tape Delay Flutter",juce::NormalisableRange<float>(0.0f,50.0f,0.01f),10.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("TAPEDELAY_MIX_JOR6","Tape Delay Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    return layout;
}
void BeautyBufferAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate=(uint32_t)sampleRate; spec.maximumBlockSize=(uint32_t)samplesPerBlock; spec.numChannels=(uint32_t)getTotalNumOutputChannels();
    inputGainDsp.prepare(spec); inputGainDsp.setGainDecibels(0.0f);
    outputGainDsp.prepare(spec); outputGainDsp.setGainDecibels(0.0f);
    delay_3R4S.prepare(spec); delay_3R4S.setMaximumDelayInSamples((int)(spec.sampleRate*2.0)); delayMix_3R4S.prepare(spec); delayMix_3R4S.setWetMixProportion(0.3f);
    { juce::dsp::Reverb::Parameters rp; rp.roomSize=0.6f; rp.damping=0.4f; rp.wetLevel=0.4f; rp.dryLevel=0.6f; reverb_LRLN.setParameters(rp); reverb_LRLN.prepare(spec); }
    // distortion_XSZT — no prepare
    smPreDelay_CSVF.prepare(spec); smPreDelay_CSVF.setMaximumDelayInSamples((int)(spec.sampleRate*0.15)); smPreDelay_CSVF.setDelay((float)(20.0f/1000.0*spec.sampleRate));
    smMod_CSVF.prepare(spec); smMod_CSVF.setRate(0.5f); smMod_CSVF.setDepth(0.3f); smMod_CSVF.setCentreDelay(7.0f); smMod_CSVF.setMix(1.0f);
    { juce::dsp::Reverb::Parameters rp; rp.roomSize=0.5f; rp.damping=0.5f; rp.wetLevel=1.0f; rp.dryLevel=0.0f; rp.freezeMode=0.0f; smReverb_CSVF.setParameters(rp); smReverb_CSVF.prepare(spec); }
    smDens_CSVF.prepare(spec); smDens_CSVF.setRate(0.3f); smDens_CSVF.setDepth(0.3f); smDens_CSVF.setCentreDelay(7.0f); smDens_CSVF.setMix(1.0f);
    *smEqH_CSVF.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(spec.sampleRate,8000.0,0.707,juce::Decibels::decibelsToGain(0.0f)); smEqH_CSVF.prepare(spec);
    *smEqL_CSVF.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(spec.sampleRate,200.0,0.707,juce::Decibels::decibelsToGain(0.0f)); smEqL_CSVF.prepare(spec);
    smWet_CSVF.prepare(spec); smWet_CSVF.setWetMixProportion(0.5f);
    // stereowidth_LAWN no prepare
    tapeDly_JOR6.prepare(spec); tapeDly_JOR6.setMaximumDelayInSamples((int)(spec.sampleRate*1.1));
    tapeFlutter_JOR6.prepare(spec); tapeFlutter_JOR6.setRate(5.0f); tapeFlutter_JOR6.setDepth(0.0018f); tapeFlutter_JOR6.setCentreDelay(7.0f); tapeFlutter_JOR6.setMix(1.0f);
    tapeMix_JOR6.prepare(spec); tapeMix_JOR6.setWetMixProportion(0.4f);
}
void BeautyBufferAudioProcessor::releaseResources() {}
bool BeautyBufferAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()&&l.getMainInputChannelSet()==juce::AudioChannelSet::stereo();
}
void BeautyBufferAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    inputGainDsp.setGainDecibels(*apvts.getRawParameterValue("INPUT_GAIN")); inputGainDsp.process(context);
    { delay_3R4S.setDelay((float)(*apvts.getRawParameterValue("DELAY_DELAY_MS_3R4S")*currentSampleRate/1000.0)); delayMix_3R4S.setWetMixProportion(*apvts.getRawParameterValue("DELAY_MIX_3R4S")/100.0f); delayMix_3R4S.pushDrySamples(block); delay_3R4S.process(context); delayMix_3R4S.mixWetSamples(block); }
    { juce::dsp::Reverb::Parameters rp; rp.roomSize=*apvts.getRawParameterValue("REVERB_SIZE_LRLN")/100.0f; rp.damping=*apvts.getRawParameterValue("REVERB_DAMP_LRLN")/100.0f; float rvMix=*apvts.getRawParameterValue("REVERB_MIX_LRLN")/100.0f; rp.wetLevel=rvMix; rp.dryLevel=1.0f-rvMix; reverb_LRLN.setParameters(rp); reverb_LRLN.process(context); }
    { float distDrv=*apvts.getRawParameterValue("DISTORTION_DRIVE_XSZT")/100.0f*9.0f+1.0f; float distMix=*apvts.getRawParameterValue("DISTORTION_MIX_XSZT")/100.0f; for(int ch=0;ch<buffer.getNumChannels();++ch){ auto* wd=buffer.getWritePointer(ch); for(int i=0;i<buffer.getNumSamples();++i){ float dr=wd[i]; float wet=std::tanh(dr*distDrv)/distDrv; wd[i]=dr*(1.0f-distMix)+wet*distMix; } } }
    { smWet_CSVF.pushDrySamples(block); smPreDelay_CSVF.setDelay(juce::jmax(0.0f,(float)(*apvts.getRawParameterValue("SUPERMASSIVE_PREDELAY_CSVF")*currentSampleRate/1000.0))); smPreDelay_CSVF.process(context); smMod_CSVF.setRate(*apvts.getRawParameterValue("SUPERMASSIVE_MODRATE_CSVF")); smMod_CSVF.setDepth(*apvts.getRawParameterValue("SUPERMASSIVE_MODDEPTH_CSVF")/100.0f); smMod_CSVF.process(context); { juce::dsp::Reverb::Parameters rp; rp.roomSize=*apvts.getRawParameterValue("SUPERMASSIVE_FEEDBACK_CSVF")/100.0f; rp.damping=1.0f-(*apvts.getRawParameterValue("SUPERMASSIVE_WARP_CSVF")/100.0f); rp.wetLevel=1.0f; rp.dryLevel=0.0f; rp.freezeMode=0.0f; smReverb_CSVF.setParameters(rp); } smReverb_CSVF.process(context); smDens_CSVF.setMix(*apvts.getRawParameterValue("SUPERMASSIVE_DENSITY_CSVF")/100.0f); smDens_CSVF.process(context); *smEqH_CSVF.state=*juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate,8000.0f,0.707f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("SUPERMASSIVE_EQHIGH_CSVF"))); smEqH_CSVF.process(context); *smEqL_CSVF.state=*juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate,200.0f,0.707f,juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("SUPERMASSIVE_EQLOW_CSVF"))); smEqL_CSVF.process(context); float smW=*apvts.getRawParameterValue("SUPERMASSIVE_WIDTH_CSVF")/100.0f; if(block.getNumChannels()>=2){for(int i=0;i<(int)block.getNumSamples();++i){float smL=block.getSample(0,i),smR=block.getSample(1,i),smMid=(smL+smR)*.5f,smSide=(smL-smR)*.5f*smW;block.setSample(0,i,smMid+smSide);block.setSample(1,i,smMid-smSide);}} smWet_CSVF.setWetMixProportion(*apvts.getRawParameterValue("SUPERMASSIVE_MIX_CSVF")/100.0f); smWet_CSVF.mixWetSamples(block); }
    { float swW=*apvts.getRawParameterValue("STEREOWIDTH_WIDTH_LAWN")/100.0f; if(block.getNumChannels()>=2){for(int i=0;i<(int)block.getNumSamples();++i){float swL=block.getSample(0,i),swR=block.getSample(1,i),swMid=(swL+swR)*.5f,swSide=(swL-swR)*.5f*swW;block.setSample(0,i,swMid+swSide);block.setSample(1,i,swMid-swSide);}} }
    { tapeMix_JOR6.pushDrySamples(block); tapeFlutter_JOR6.setDepth(*apvts.getRawParameterValue("TAPEDELAY_FLUTTER_JOR6")/100.0f*0.008f+0.001f); tapeFlutter_JOR6.process(context); tapeDly_JOR6.setDelay(juce::jmax(1.0f,(float)(*apvts.getRawParameterValue("TAPEDELAY_TIME_JOR6")*currentSampleRate/1000.0))); tapeDly_JOR6.process(context); float tdFb=*apvts.getRawParameterValue("TAPEDELAY_FEEDBACK_JOR6")/100.0f; tapeMix_JOR6.setWetMixProportion(juce::jmin(0.95f,*apvts.getRawParameterValue("TAPEDELAY_MIX_JOR6")/100.0f*(1.0f+tdFb*0.5f))); tapeMix_JOR6.mixWetSamples(block); }
    outputGainDsp.setGainDecibels(*apvts.getRawParameterValue("OUTPUT_GAIN")); outputGainDsp.process(context);
    { float _vr=0.0f; int _vc=buffer.getNumChannels(),_vs=buffer.getNumSamples(); for(int _c=0;_c<_vc;++_c){auto*_p=buffer.getReadPointer(_c);for(int _i=0;_i<_vs;++_i)_vr+=_p[_i]*_p[_i];} vuLevel=std::sqrt(_vr/float(_vc*_vs+1)); }
}
void BeautyBufferAudioProcessor::getStateInformation(juce::MemoryBlock& d) {
    auto s=apvts.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml,d);
}
void BeautyBufferAudioProcessor::setStateInformation(const void* d,int sz) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(d,sz));
    if(xml&&xml->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* BeautyBufferAudioProcessor::createEditor() { return new BeautyBufferAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BeautyBufferAudioProcessor(); }
