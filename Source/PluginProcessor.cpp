#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::String valueText (const ParamSpec& s, float v)
{
    const float a = std::abs (v);
    return juce::String (v, a >= 100.0f ? 0 : (a >= 10.0f ? 1 : 2)) + s.unit;
}

juce::AudioProcessorValueTreeState::ParameterLayout DeathProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    for (int i = 0; i < kNumParams; ++i)
    {
        const ParamSpec& s = kSpecs[i];
        const ParameterID pid { s.id, 1 };
        if (s.kind == 0)
        {
            auto attrs = AudioParameterFloatAttributes().withStringFromValueFunction ([i] (float v, int) { return valueText (kSpecs[i], v); });
            l.add (std::make_unique<AudioParameterFloat> (pid, s.name, NormalisableRange<float> (s.lo, s.hi, s.step, s.skew), s.def, attrs));
        }
        else if (s.kind == 1)
            l.add (std::make_unique<AudioParameterChoice> (pid, s.name, StringArray::fromTokens (s.choices, "|", ""), (int) s.def));
        else
            l.add (std::make_unique<AudioParameterBool> (pid, s.name, s.def > 0.5f));
    }
    return l;
}

DeathProcessor::DeathProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    for (int i = 0; i < kNumParams; ++i) raw[i] = apvts.getRawParameterValue (kSpecs[i].id);
}

bool DeathProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto out = l.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono()) && out == l.getMainInputChannelSet();
}

void DeathProcessor::prepareToPlay (double sr, int) { chain.prepare ((float) sr); }

void DeathProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, kNumPresetDefs)) return;
    currentProgram = index;
    float v[kNumParams];
    for (int i = 0; i < kNumParams; ++i) v[i] = kSpecs[i].def;
    applyPresetData (kPresetDefs[index].data, v);
    for (int i = 0; i < kNumParams; ++i)
    {
        if (std::strcmp (kSpecs[i].id, "g_key") == 0 || std::strcmp (kSpecs[i].id, "g_scale") == 0) continue; // keep the user's key
        if (auto* prm = apvts.getParameter (kSpecs[i].id))
            prm->setValueNotifyingHost (prm->convertTo0to1 (v[i]));
    }
}

const juce::String DeathProcessor::getProgramName (int i) { return juce::isPositiveAndBelow (i, kNumPresetDefs) ? juce::String (kPresetDefs[i].name) : juce::String(); }
juce::String DeathProcessor::getPresetCategory (int i) const { return juce::isPositiveAndBelow (i, kNumPresetDefs) ? juce::String (kPresetDefs[i].cat) : juce::String(); }

void DeathProcessor::processBlock (juce::AudioBuffer<float>& buf, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buf.getNumSamples();
    for (int i = kNumParams; --i >= 0;) vals[i] = raw[i]->load();

    double bpm = 0, ppq = 0; bool havePpq = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (pos->getIsPlaying())
                if (auto q = pos->getPpqPosition()) { ppq = *q; havePpq = true; }
        }
    chain.beginBlock (vals, bpm, ppq, havePpq);

    float* L = buf.getWritePointer (0);
    float* R = buf.getNumChannels() > 1 ? buf.getWritePointer (1) : nullptr;
    float pin = 0, pout = 0;
    for (int i = 0; i < n; ++i)
    {
        float l = L[i], r = R ? R[i] : l;
        pin = std::max (pin, std::max (std::abs (l), std::abs (r)));
        chain.process (l, r, vals);
        pout = std::max (pout, std::max (std::abs (l), std::abs (r)));
        L[i] = l; if (R) R[i] = r;
    }
    inLevel.store (std::max (pin, inLevel.load() * 0.9f));
    outLevel.store (std::max (pout, outLevel.load() * 0.9f));
}

void DeathProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    state.setProperty ("program", currentProgram, nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, dest);
}

void DeathProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto st = juce::ValueTree::fromXml (*xml);
            currentProgram = juce::jlimit (0, kNumPresetDefs - 1, (int) st.getProperty ("program", 0));
            apvts.replaceState (st);
        }
}

juce::AudioProcessorEditor* DeathProcessor::createEditor() { return new DeathEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DeathProcessor(); }
