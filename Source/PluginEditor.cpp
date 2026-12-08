#include "PluginEditor.h"
#include <cstring>

namespace
{
    const juce::Colour kCream (0xffd9e0e8), kMuted (0xff7b8591), kPanelA (0xff2b3038), kPanelB (0xff15171a);
    struct ModDef { char key; const char* title; const char* sub; int col, row, span; };
    const ModDef kMods[] = {
        { 'f', "IMPERIAL LADDER FILTER", "4-POLE RESONANT CORE", 0, 0, 1 },
        { 'd', "IMPERIAL DRIVE", "FUZZ / TUBE / CRUSH", 1, 0, 1 },
        { 'm', "RING MOD / OPTICAL TREMOLO", "METAL AND PULSE", 2, 0, 1 },
        { 'p', "REACTOR PHASER", "12-STAGE / UNI-VIBE", 3, 0, 1 },
        { 'c', "ANALOG CHORUS RACK", "CHORUS FLANGE VIBRATO ROTARY", 0, 1, 1 },
        { 'h', "KYBER HARMONIZER ENGINE", "4-VOICE / SITH CHAOS ARP", 1, 1, 2 },
        { 'r', "TRACTOR BEAM RESAMPLER", "STUTTER / REVERSE / PITCH", 3, 1, 1 },
        { 'y', "HYPERSPACE DELAY", "BBD / TAPE ECHO / PING-PONG", 0, 2, 1 },
        { 'v', "DEATHSTAR CORE REVERB", "HALL / SPRING / CORRIDOR", 1, 2, 1 },
        { 'o', "OPTICAL SUSTAINER", "INFINITE SUSTAIN COMP", 2, 2, 1 },
        { 'g', "COMMAND DECK", "KEY / SCALE / LEVELS", 3, 2, 1 } };
}

// --------------------------------------------------------------- look and feel
DeathLook::DeathLook()
{
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff23262b));
    setColour (juce::ComboBox::textColourId, kCream);
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff4a525d));
    setColour (juce::ComboBox::arrowColourId, kMuted);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1a1c20));
    setColour (juce::PopupMenu::textColourId, kCream);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xff8a1d1d));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::Slider::textBoxTextColourId, kMuted);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, kMuted);
    setColour (juce::TextButton::buttonColourId, juce::Colour (0xff2b3038));
    setColour (juce::TextButton::textColourOffId, kCream);
    setColour (juce::TextButton::textColourOnId, juce::Colours::white);
}

void DeathLook::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&)
{
    auto b = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (3.0f);
    const float r = std::min (b.getWidth(), b.getHeight()) * 0.5f;
    const auto c = b.getCentre();
    const float angle = start + pos * (end - start);

    juce::Path track, val;
    track.addCentredArc (c.x, c.y, r, r, 0.0f, start, end, true);
    val.addCentredArc (c.x, c.y, r, r, 0.0f, start, angle, true);
    g.setColour (juce::Colour (0xff0b0c0e)); g.strokePath (track, juce::PathStrokeType (3.5f));
    g.setColour (accent.withAlpha (0.35f));  g.strokePath (val, juce::PathStrokeType (7.0f));
    g.setColour (accent);                    g.strokePath (val, juce::PathStrokeType (3.0f));

    const float br = r - 5.0f;
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillEllipse (c.x - br + 1, c.y - br + 3, br * 2, br * 2);
    juce::ColourGradient grad (juce::Colour (0xff5a626d), c.x - br * 0.5f, c.y - br * 0.7f, juce::Colour (0xff0f1012), c.x + br * 0.5f, c.y + br, true);
    g.setGradientFill (grad); g.fillEllipse (c.x - br, c.y - br, br * 2, br * 2);
    g.setColour (juce::Colour (0xff9aa3af)); g.drawEllipse (c.x - br, c.y - br, br * 2, br * 2, 1.2f);
    juce::Path p; p.addRoundedRectangle (-1.6f, -br + 2.0f, 3.2f, br * 0.5f, 1.5f);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (c.x, c.y));
    g.setColour (juce::Colours::white); g.fillPath (p);
}

void DeathLook::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool hl, bool)
{
    auto r = b.getLocalBounds().toFloat();
    const bool on = b.getToggleState();
    const float rad = std::min (r.getHeight() * 0.5f - 2.0f, 9.0f);
    const juce::Point<float> c (r.getX() + rad + 3.0f, r.getCentreY());
    const float pulse = on ? 0.75f + 0.25f * std::sin ((float) juce::Time::getMillisecondCounter() * 0.005f) : 0.0f;
    if (on) { g.setColour (accent.withAlpha (0.30f * pulse)); g.fillEllipse (c.x - rad * 1.9f, c.y - rad * 1.9f, rad * 3.8f, rad * 3.8f); }
    g.setColour (on ? accent.withAlpha (pulse + 0.2f) : juce::Colour (0xff2a1010));
    g.fillEllipse (c.x - rad, c.y - rad, rad * 2, rad * 2);
    g.setColour (hl ? juce::Colours::white : juce::Colour (0xff0b0c0e));
    g.drawEllipse (c.x - rad, c.y - rad, rad * 2, rad * 2, 1.4f);
    if (b.getButtonText().isNotEmpty())
    {
        g.setColour (on ? kCream : kMuted);
        g.setFont (juce::FontOptions (11.5f));
        g.drawText (b.getButtonText(), b.getLocalBounds().withTrimmedLeft ((int) (rad * 2 + 8)), juce::Justification::centredLeft);
    }
}

// ---------------------------------------------------------------------- editor
DeathEditor::DeathEditor (DeathProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&look);
    for (const auto& d : kMods)
    {
        auto m = std::make_unique<Mod>();
        m->key = d.key; m->title = d.title; m->sub = d.sub; m->col = d.col; m->row = d.row; m->span = d.span;
        m->hasOn = d.key != 'g';
        if (m->hasOn)
        {
            const juce::String onId = juce::String::charToString ((juce::juce_wchar) d.key) + "_on";
            addAndMakeVisible (m->led);
            m->ledAtt = std::make_unique<APVTS::ButtonAttachment> (proc.apvts, onId, m->led);
        }
        for (int i = 0; i < kNumParams; ++i)
        {
            const ParamSpec& s = kSpecs[i];
            if (s.group[0] != d.key) continue;
            if (std::strlen (s.id) == 4 && std::strcmp (s.id + 1, "_on") == 0) continue;
            auto c = std::make_unique<Ctl>();
            c->spec = i;
            c->l.setText (s.name, juce::dontSendNotification);
            c->l.setJustificationType (juce::Justification::centred);
            c->l.setFont (juce::FontOptions (10.5f));
            addAndMakeVisible (c->l);
            if (s.kind == 0)
            {
                c->s.setSliderStyle (juce::Slider::RotaryVerticalDrag);
                c->s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 15);
                c->s.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
                addAndMakeVisible (c->s);
                c->sa = std::make_unique<APVTS::SliderAttachment> (proc.apvts, s.id, c->s);
            }
            else if (s.kind == 1)
            {
                c->c.addItemList (juce::StringArray::fromTokens (s.choices, "|", ""), 1);
                addAndMakeVisible (c->c);
                c->ca = std::make_unique<APVTS::ComboBoxAttachment> (proc.apvts, s.id, c->c);
            }
            else
            {
                c->t.setButtonText (s.name);
                addAndMakeVisible (c->t);
                c->ba = std::make_unique<APVTS::ButtonAttachment> (proc.apvts, s.id, c->t);
                c->l.setVisible (false);
            }
            m->ctls.push_back (std::move (c));
        }
        mods.push_back (std::move (m));
    }
    addAndMakeVisible (prevBtn); addAndMakeVisible (nextBtn); addAndMakeVisible (presetBtn);
    addAndMakeVisible (sithBtn); addAndMakeVisible (jediBtn); addAndMakeVisible (kyberBtn);
    prevBtn.onClick = [this] { const int n = proc.getNumPrograms(); proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); };
    nextBtn.onClick = [this] { proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % proc.getNumPrograms()); };
    presetBtn.onClick = [this] { showPresetMenu(); };
    sithBtn.onClick = [this] { setMode (0); };
    jediBtn.onClick = [this] { setMode (1); };
    kyberBtn.onClick = [this] { setMode (2); };
    setMode (0);
    setResizable (true, true);
    setResizeLimits (1000, 640, 1800, 1100);
    setSize (1280, 780);
    startTimerHz (30);
}

DeathEditor::~DeathEditor() { stopTimer(); setLookAndFeel (nullptr); }

void DeathEditor::setMode (int m)
{
    mode = m;
    static const juce::uint32 cols[3] = { 0xffff2a2a, 0xff2bff6e, 0xffb24bff };
    look.accent = juce::Colour (cols[m]);
    sithBtn.setToggleState (m == 0, juce::dontSendNotification);
    jediBtn.setToggleState (m == 1, juce::dontSendNotification);
    kyberBtn.setToggleState (m == 2, juce::dontSendNotification);
    for (auto* b : { &sithBtn, &jediBtn, &kyberBtn })
        b->setColour (juce::TextButton::buttonColourId, b->getToggleState() ? juce::Colour (cols[m]).darker (0.4f) : juce::Colour (0xff2b3038));
    repaint();
}

void DeathEditor::showPresetMenu()
{
    juce::PopupMenu menu;
    std::vector<std::pair<juce::String, juce::PopupMenu>> subs;
    const int n = proc.getNumPrograms(), cur = proc.getCurrentProgram();
    for (int i = 0; i < n; ++i)
    {
        const auto cat = proc.getPresetCategory (i);
        auto it = std::find_if (subs.begin(), subs.end(), [&] (const auto& s) { return s.first == cat; });
        if (it == subs.end()) { subs.emplace_back (cat, juce::PopupMenu()); it = subs.end() - 1; }
        it->second.addItem (i + 1, proc.getProgramName (i), true, i == cur);
    }
    for (auto& s : subs) menu.addSubMenu (s.first, s.second);
    juce::Component::SafePointer<DeathEditor> safe (this);
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetBtn), [safe] (int r)
    {
        if (safe != nullptr && r > 0) safe->proc.setCurrentProgram (r - 1);
    });
}

void DeathEditor::timerCallback()
{
    const float drvOn = proc.apvts.getRawParameterValue ("d_on")->load() > 0.5f ? proc.apvts.getRawParameterValue ("d_drv")->load() : 0.0f;
    const float tgt[3] = { std::min (1.0f, proc.inLevel.load() * 2.5f), std::min (1.0f, proc.outLevel.load() * 2.5f), std::min (1.0f, proc.outLevel.load() * 2.5f * (0.2f + drvOn)) };
    for (int i = 0; i < 3; ++i)
    {
        bv[i] = (bv[i] + (tgt[i] * 190.0f - bl[i]) * 0.14f) * 0.78f;   // spring: blades ignite and retract with a little overshoot
        bl[i] = juce::jlimit (0.0f, 200.0f, bl[i] + bv[i]);
    }
    proc.inLevel.store (proc.inLevel.load() * 0.85f);
    proc.outLevel.store (proc.outLevel.load() * 0.85f);
    if (proc.getCurrentProgram() != lastProg)
    {
        lastProg = proc.getCurrentProgram();
        presetBtn.setButtonText (proc.getProgramName (lastProg));
        bl[0] = bl[1] = bl[2] = 0;
    }
    repaint();
}

void DeathEditor::drawBlade (juce::Graphics& g, juce::Rectangle<int> r, float len, juce::Colour c, const char* label)
{
    const float cy = (float) r.getCentreY();
    const float x0 = (float) r.getX() + 44.0f;
    for (int k = 3; k >= 1; --k)
    {
        g.setColour (c.withAlpha (0.10f * (float) (4 - k)));
        g.fillRoundedRectangle (x0, cy - 2.0f - (float) k * 2.0f, len, 4.0f + (float) k * 4.0f, 4.0f);
    }
    g.setColour (c); g.fillRoundedRectangle (x0, cy - 3.0f, len, 6.0f, 3.0f);
    g.setColour (juce::Colours::white); g.fillRoundedRectangle (x0, cy - 1.5f, len, 3.0f, 1.5f);
    if (len > 150.0f && rnd.nextFloat() < 0.5f)
    {
        g.setColour (juce::Colours::white);
        const float tx = x0 + len;
        g.drawLine (tx, cy, tx + rnd.nextFloat() * 8.0f, cy + rnd.nextFloat() * 10.0f - 5.0f, 1.2f);
    }
    auto hilt = juce::Rectangle<float> ((float) r.getX(), cy - 6.0f, 42.0f, 12.0f);
    g.setColour (juce::Colour (0xff1a1c20)); g.fillRoundedRectangle (hilt, 2.0f);
    for (int i = 0; i < 6; ++i) { g.setColour (juce::Colour (0xffb9c1cc)); g.fillRect (hilt.getX() + 3.0f + (float) i * 5.0f, hilt.getY() + 1.5f, 2.5f, 9.0f); }
    g.setColour (kMuted); g.setFont (juce::FontOptions (9.0f));
    g.drawText (label, r.getX(), r.getY() - 2, 42, 10, juce::Justification::centred);
}

void DeathEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff0b0c0e));
    g.setColour (juce::Colour (0x08ffffff));
    for (int x = 0; x < getWidth(); x += 72) g.fillRect (x, 0, 2, getHeight());

    // header
    auto head = juce::Rectangle<int> (0, 0, getWidth(), 92);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2e343d), 0, 0, juce::Colour (0xff15171a), 0, 92, false));
    g.fillRect (head);
    g.setColour (juce::Colours::black); g.fillRect (0, 90, getWidth(), 3);
    for (int x = 700; x < getWidth() - 320; x += 9) { g.setColour (juce::Colour (0xff000000)); g.fillRect (x, 24, 4, 44); }

    // rotating Death Star sphere with converging beams
    const float t = (float) juce::Time::getMillisecondCounter() * 0.001f;
    const juce::Point<float> sc (52.0f, 46.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff8a929d), sc.x - 14, sc.y - 14, juce::Colour (0xff16181c), sc.x + 22, sc.y + 24, true));
    g.fillEllipse (sc.x - 30, sc.y - 30, 60, 60);
    g.setColour (juce::Colour (0x66000000));
    for (int k = 0; k < 5; ++k)
    {
        const float a = (t * 0.4f + (float) k / 5.0f) * juce::MathConstants<float>::pi;
        juce::Path e; e.addEllipse (sc.x - 30.0f * std::abs (std::cos (a)), sc.y - 30.0f, 60.0f * std::abs (std::cos (a)), 60.0f);
        g.strokePath (e, juce::PathStrokeType (1.0f));
    }
    g.fillRect (sc.x - 30, sc.y - 1.5f, 60.0f, 3.0f);
    g.setColour (juce::Colour (0xff0b0d10)); g.fillEllipse (sc.x + 6, sc.y - 22, 20, 20);
    const float lv = std::min (1.0f, proc.outLevel.load() * 3.0f);
    g.setColour (look.accent.withAlpha (0.2f + lv * 0.8f));
    for (int k = 0; k < 8; ++k)
    {
        const float a = (float) k / 8.0f * juce::MathConstants<float>::twoPi + t * 1.1f;
        g.drawLine (sc.x + 16 + std::cos (a) * (15.0f - lv * 5.0f), sc.y - 12 + std::sin (a) * (15.0f - lv * 5.0f), sc.x + 16, sc.y - 12, 1.2f);
    }

    g.setColour (kCream); g.setFont (juce::FontOptions ("Impact", 34.0f, juce::Font::plain));
    g.drawText ("DEATHSTAR", 100, 8, 230, 44, juce::Justification::centredLeft);
    g.setColour (kMuted); g.setFont (juce::FontOptions (10.0f));
    g.drawText ("IMPERIAL MULTI-FX  /  SECTOR DS-1  /  SUPERLASER ARRAY", 100, 52, 420, 14, juce::Justification::centredLeft);

    // lightsaber meters
    const int bx = getWidth() - 270;
    drawBlade (g, { bx, 14, 250, 20 }, bl[0], juce::Colour (0xff2bff6e), "IN");
    drawBlade (g, { bx, 40, 250, 20 }, bl[1], juce::Colour (0xff3b8bff), "OUT");
    drawBlade (g, { bx, 66, 250, 20 }, bl[2], juce::Colour (0xffff2a2a), "DRIVE");

    // module panels
    for (auto& m : mods)
    {
        auto r = m->rect.toFloat();
        g.setGradientFill (juce::ColourGradient (kPanelA, r.getX(), r.getY(), kPanelB, r.getRight(), r.getBottom(), false));
        g.fillRoundedRectangle (r, 5.0f);
        g.setColour (juce::Colours::black); g.drawRoundedRectangle (r, 5.0f, 1.5f);
        g.setColour (juce::Colour (0x22ffffff)); g.drawLine (r.getX() + 5, r.getY() + 1.5f, r.getRight() - 5, r.getY() + 1.5f);
        g.setColour (juce::Colour (0xff6a7380));
        for (auto p : { juce::Point<float> (r.getX() + 8, r.getY() + 8), juce::Point<float> (r.getRight() - 8, r.getY() + 8),
                        juce::Point<float> (r.getX() + 8, r.getBottom() - 8), juce::Point<float> (r.getRight() - 8, r.getBottom() - 8) })
            g.fillEllipse (p.x - 2.5f, p.y - 2.5f, 5.0f, 5.0f);
        g.setColour (kCream); g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
        g.drawText (m->title, m->rect.getX() + (m->hasOn ? 40 : 18), m->rect.getY() + 8, m->rect.getWidth() - 60, 15, juce::Justification::centredLeft);
        g.setColour (kMuted); g.setFont (juce::FontOptions (8.5f));
        g.drawText (m->sub, m->rect.getX() + (m->hasOn ? 40 : 18), m->rect.getY() + 22, m->rect.getWidth() - 60, 11, juce::Justification::centredLeft);
    }
}

void DeathEditor::resized()
{
    auto area = getLocalBounds().reduced (12);
    area.removeFromTop (92 - 12);
    prevBtn.setBounds (330, 14, 34, 30);
    presetBtn.setBounds (368, 14, 330, 30);
    nextBtn.setBounds (702, 14, 34, 30);
    sithBtn.setBounds (330, 52, 80, 26); jediBtn.setBounds (414, 52, 80, 26); kyberBtn.setBounds (498, 52, 80, 26);
    area.removeFromTop (8);

    const int cw = area.getWidth() / 4, rh = area.getHeight() / 3;
    for (auto& m : mods)
    {
        m->rect = juce::Rectangle<int> (area.getX() + m->col * cw, area.getY() + m->row * rh, cw * m->span, rh).reduced (5);
        if (m->hasOn) m->led.setBounds (m->rect.getX() + 8, m->rect.getY() + 8, 28, 26);
        auto inner = m->rect.withTrimmedTop (40).reduced (8, 2);
        const int n = (int) m->ctls.size();
        const int cols = m->key == 'h' ? 8 : 4;
        const int rows = std::max (1, (n + cols - 1) / cols);
        const int cellW = inner.getWidth() / cols, cellH = inner.getHeight() / std::max (2, rows);
        for (int i = 0; i < n; ++i)
        {
            auto& c = *m->ctls[(size_t) i];
            juce::Rectangle<int> cell (inner.getX() + (i % cols) * cellW, inner.getY() + (i / cols) * cellH, cellW, cellH);
            if (kSpecs[c.spec].kind == 0)
            {
                c.l.setBounds (cell.removeFromTop (14));
                c.s.setBounds (cell);
            }
            else if (kSpecs[c.spec].kind == 1)
            {
                c.l.setBounds (cell.removeFromTop (14));
                c.c.setBounds (cell.withSizeKeepingCentre (cell.getWidth() - 8, 24));
            }
            else
                c.t.setBounds (cell.withSizeKeepingCentre (cell.getWidth() - 4, 26));
        }
    }
}
