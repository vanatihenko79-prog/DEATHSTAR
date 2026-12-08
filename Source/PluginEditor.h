#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>

struct DeathLook : public juce::LookAndFeel_V4
{
    juce::Colour accent { 0xffff2a2a };
    DeathLook();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;
};

class DeathEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DeathEditor (DeathProcessor&);
    ~DeathEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using APVTS = juce::AudioProcessorValueTreeState;
    struct Ctl
    {
        int spec = 0;
        juce::Slider s; juce::ComboBox c; juce::ToggleButton t; juce::Label l;
        std::unique_ptr<APVTS::SliderAttachment> sa;
        std::unique_ptr<APVTS::ComboBoxAttachment> ca;
        std::unique_ptr<APVTS::ButtonAttachment> ba;
    };
    struct Mod
    {
        char key = 'f'; const char* title = ""; const char* sub = ""; int col = 0, row = 0, span = 1;
        bool hasOn = true;
        juce::ToggleButton led;
        std::unique_ptr<APVTS::ButtonAttachment> ledAtt;
        std::vector<std::unique_ptr<Ctl>> ctls;
        juce::Rectangle<int> rect;
    };

    void timerCallback() override;
    void showPresetMenu();
    void setMode (int m);
    void drawBlade (juce::Graphics&, juce::Rectangle<int> r, float len, juce::Colour c, const char* label);

    DeathProcessor& proc;
    DeathLook look;
    std::vector<std::unique_ptr<Mod>> mods;
    juce::TextButton prevBtn { "<" }, nextBtn { ">" }, presetBtn, sithBtn { "SITH" }, jediBtn { "JEDI" }, kyberBtn { "KYBER" };
    float bl[3] = { 0, 0, 0 }, bv[3] = { 0, 0, 0 };
    int mode = 0, lastProg = -1;
    juce::Random rnd;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DeathEditor)
};
