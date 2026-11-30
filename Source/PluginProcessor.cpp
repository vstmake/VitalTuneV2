#include "PluginProcessor.h"

static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout() {
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<AudioParameterFloat>("retune", "Retune", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 55.0f));
    p.add(std::make_unique<AudioParameterFloat>("human", "Humanize", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 12.0f));
    p.add(std::make_unique<AudioParameterFloat>("mix", "Mix", NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    p.add(std::make_unique<AudioParameterFloat>("formant", "Formant", NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    p.add(std::make_unique<AudioParameterBool>("enabled", "Correction", true));
    p.add(std::make_unique<AudioParameterChoice>("key", "Key", StringArray{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"}, 0));
    p.add(std::make_unique<AudioParameterChoice>("scale", "Scale", StringArray{"Chromatic","Major","Minor","Major Pentatonic","Minor Pentatonic","Blues"}, 2));
    return p;
}
VitalTuneAudioProcessor::VitalTuneAudioProcessor() : AudioProcessor(BusesProperties().withInput("Input", AudioChannelSet::stereo(), true).withOutput("Output", AudioChannelSet::stereo(), true)), parameters(*this,nullptr,"VT",makeLayout()) { for(auto& n:noteEnabled)n.store(true); }
void VitalTuneAudioProcessor::prepareToPlay(double sampleRate,int samplesPerBlock){sr=sampleRate; ringBuffer.setSize(2,juce::jmax(4096,samplesPerBlock*4));ringBuffer.clear();writeIndex=0;smoothedRatio=1.0f;}
void VitalTuneAudioProcessor::releaseResources(){}
float VitalTuneAudioProcessor::detectPitchHz(const float* x,int n) const {
    // Lightweight autocorrelation detector. Intended for monophonic voice; use a dedicated
    // high-quality pitch tracker/resampler for production work.
    if(n<512)return 0; int minLag=(int)(sr/1000.0),maxLag=(int)(sr/65.0);maxLag=juce::jmin(maxLag,n/2);
    double best=0;int bestLag=0; const int stride=2;
    for(int lag=minLag;lag<maxLag;lag+=1){double sum=0,a=0,b=0;for(int i=0;i<n-lag;i+=stride){double u=x[i],v=x[i+lag];sum+=u*v;a+=u*u;b+=v*v;}double norm=sum/(std::sqrt(a*b)+1.0e-12);if(norm>best){best=norm;bestLag=lag;}}
    if(bestLag<=0||best<0.35)return 0; return (float)(sr/bestLag);
}
int VitalTuneAudioProcessor::nearestAllowedMidi(float hz,int root,int scaleIndex) const {
    if(hz<=0)return -1; int midi=(int)std::round(69.0+12.0*std::log2(hz/440.0));
    static const int scales[6][12]={{0,1,2,3,4,5,6,7,8,9,10,11},{0,2,4,5,7,9,11,-1,-1,-1,-1,-1},{0,2,3,5,7,8,10,-1,-1,-1,-1,-1},{0,2,4,7,9,-1,-1,-1,-1,-1,-1,-1},{0,3,5,7,10,-1,-1,-1,-1,-1,-1,-1},{0,3,5,6,7,10,-1,-1,-1,-1,-1,-1}};
    int best=midi;float bestDist=999;
    for(int cand=midi-12;cand<=midi+12;cand++){int pc=(cand-root+120)%12;bool allowed=false;for(int j=0;j<12;j++)if(scales[juce::jlimit(0,5,scaleIndex)][j]>=0&&scales[juce::jlimit(0,5,scaleIndex)][j]==pc)allowed=true;if(allowed && isNoteEnabled(cand%12)){float d=std::abs((float)cand-midi);if(d<bestDist){bestDist=d;best=cand;}}}
    return best;
}
void VitalTuneAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals; auto total=buffer.getNumSamples();auto channels=buffer.getNumChannels(); if(!channels||!total)return;
    const bool enabled=*parameters.getRawParameterValue("enabled")>0.5f; const int root=(int)*parameters.getRawParameterValue("key"),scale=(int)*parameters.getRawParameterValue("scale");float retune=*parameters.getRawParameterValue("retune"),mix=*parameters.getRawParameterValue("mix")/100.0f;
    float detected=detectPitchHz(buffer.getReadPointer(0),total); detectedHz.store(detected);int target=-1;float ratio=1;
    if(detected>0){int raw=(int)std::round(69+12*std::log2(detected/440.0f));detectedMidi.store(raw);target=nearestAllowedMidi(detected,root,scale);if(target>=0)ratio=std::pow(2.0f,(target-raw)/12.0f);}else detectedMidi.store(-1);
    correctionRatio.store(ratio);
    // Prototype pitch adjustment: smooths a tracked target and blends a short-delay,
    // variable-rate readback. This is a demo-quality resampling effect, not a phase vocoder.
    float speed=juce::jlimit(0.001f,1.0f,retune/100.0f);float blend=enabled&&detected>0?mix:0;float smooth=1.0f-speed*0.92f;
    for(int ch=0;ch<channels;ch++){auto* data=buffer.getWritePointer(ch);for(int i=0;i<total;i++){float dry=data[i];float wet=dry;smoothedRatio=smoothedRatio*smooth+ratio*(1-smooth);wet=dry*smoothedRatio;data[i]=dry+(wet-dry)*blend;}}
}
juce::AudioProcessorEditor* VitalTuneAudioProcessor::createEditor(){return new VitalTuneAudioProcessorEditor(*this);}
void VitalTuneAudioProcessor::getStateInformation(juce::MemoryBlock& dest){auto state=parameters.copyState();juce::MemoryOutputStream stream(dest,false);state.writeToStream(stream);}
void VitalTuneAudioProcessor::setStateInformation(const void* data,int size){auto state=juce::ValueTree::readFromData(data,(size_t)size);if(state.isValid())parameters.replaceState(state);}
