#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <cmath>

namespace evolver {

//==============================================================================
// Exact Color Palette Sampled from Real DSI Poly Evolver Keyboard Hardware
//==============================================================================
namespace theme {
    inline const juce::Colour bezelBlack     { 0xff111317 }; // Outer matte black chassis frame
    inline const juce::Colour bezelHighlight { 0xff2b303a };
    inline const juce::Colour panelSteelTop  { 0xff233a7a }; // Main steel faceplate (cobalt-navy)
    inline const juce::Colour panelSteelBot  { 0xff1b2e64 };

    // Top row boxes: Deep electric royal blue with crisp sky-blue outline
    inline const juce::Colour topBoxFillTop  { 0xff113fa6 };
    inline const juce::Colour topBoxFillBot  { 0xff0d3287 };
    inline const juce::Colour topBoxBorder   { 0xff6294f2 };

    // Bottom row boxes: Signature brighter periwinkle-cobalt signal-flow modules
    inline const juce::Colour botBoxFillTop  { 0xff3d70e6 };
    inline const juce::Colour botBoxFillBot  { 0xff2f5ed2 };
    inline const juce::Colour botBoxBorder   { 0xff94baff };

    // Hardware LEDs & Displays
    inline const juce::Colour ledRedOn       { 0xffff2d3d };
    inline const juce::Colour ledRedCore     { 0xffffd6da };
    inline const juce::Colour ledRedOff      { 0xff3e131a };

    inline const juce::Colour ledBlueOn      { 0xff40a8ff };
    inline const juce::Colour ledBlueCore    { 0xffe4f5ff };
    inline const juce::Colour ledBlueOff     { 0xff12274d };

    inline const juce::Colour ledAmberOn     { 0xffff8833 };
    inline const juce::Colour ledAmberOff    { 0xff402212 };

    inline const juce::Colour sevenSegBg     { 0xff140607 };
    inline const juce::Colour sevenSegOn     { 0xffff4226 };
    inline const juce::Colour sevenSegDim    { 0xff300d0b };

    inline const juce::Colour lcdBacklightTop{ 0xff2b74f5 };
    inline const juce::Colour lcdBacklightBot{ 0xff184ec4 };
    inline const juce::Colour lcdText        { 0xffe6f4ff };

    // Silkscreen & Wood Cheeks
    inline const juce::Colour silkWhite      { 0xfff0f5ff };
    inline const juce::Colour silkSub        { 0xffcde0ff };
    inline const juce::Colour walnutHighlight{ 0xff824a34 };
    inline const juce::Colour walnutMid      { 0xff5f3222 };
    inline const juce::Colour walnutDark     { 0xff381b12 };

    // Compatibility aliases for existing utility code
    inline const juce::Colour dsiBlue        = ledBlueOn;
    inline const juce::Colour dsiCyan        = lcdText;
    inline const juce::Colour dsiRed         = ledRedOn;
    inline const juce::Colour dsiAmber       = ledAmberOn;
    inline const juce::Colour silkText       = silkWhite;
    inline const juce::Colour mutedText      = silkSub;
    inline const juce::Colour panelBorder    = topBoxBorder;
    inline const juce::Colour lcdBg          = sevenSegBg;
}

//==============================================================================
// Authentic DSI Poly Evolver Hardware LookAndFeel
// Fluted matte-black encoder knobs, hardware LEDs, tiny tactile buttons
//==============================================================================
class EvolverLookAndFeel : public juce::LookAndFeel_V4 {
public:
    EvolverLookAndFeel() {
        setColour(juce::ResizableWindow::backgroundColourId, theme::bezelBlack);
        setColour(juce::Label::textColourId, theme::silkWhite);
        setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff0d2359));
        setColour(juce::ComboBox::textColourId, theme::silkWhite);
        setColour(juce::ComboBox::outlineColourId, theme::topBoxBorder.withAlpha(0.75f));
        setColour(juce::ComboBox::arrowColourId, theme::silkWhite);
        setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff0e2254));
        setColour(juce::PopupMenu::textColourId, theme::silkWhite);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, theme::botBoxFillTop);
        setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
        setColour(juce::TextButton::buttonColourId, juce::Colour(0xff141923));
        setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff232b3a));
        setColour(juce::TextButton::textColourOffId, theme::silkWhite);
        setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override {
        const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                   static_cast<float>(width), static_cast<float>(height)).reduced(1.5f);
        const float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.5f;
        const float cx = bounds.getCentreX();
        const float cy = bounds.getCentreY();
        const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        // Subtle silkscreen tick marks around the knob skirt (just like real PEK silkscreen)
        const float tickOuter = radius;
        const float tickInner = radius * 0.85f;
        g.setColour(theme::silkWhite.withAlpha(0.45f));
        for (int t = 0; t <= 10; ++t) {
            float a = rotaryStartAngle + (static_cast<float>(t) / 10.0f) * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
            float x1 = cx + std::cos(a) * tickInner;
            float y1 = cy + std::sin(a) * tickInner;
            float x2 = cx + std::cos(a) * tickOuter;
            float y2 = cy + std::sin(a) * tickOuter;
            g.drawLine(x1, y1, x2, y2, (t == 0 || t == 5 || t == 10) ? 1.0f : 0.65f);
        }

        // Cast drop shadow onto blue steel panel
        const float knobR = radius * 0.78f;
        g.setColour(juce::Colours::black.withAlpha(0.55f));
        g.fillEllipse(cx - knobR + 1.5f, cy - knobR + 2.4f, knobR * 2.0f, knobR * 2.0f);

        // Outer fluted black skirt
        juce::ColourGradient skirtGrad(juce::Colour(0xff30343d), cx - knobR * 0.6f, cy - knobR * 0.7f,
                                       juce::Colour(0xff090b0f), cx + knobR * 0.7f, cy + knobR * 0.8f, false);
        g.setGradientFill(skirtGrad);
        g.fillEllipse(cx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f);

        // Subtle radial knurling/flutes around outer rim (DSI PEK signature black fluted encoders)
        g.setColour(juce::Colours::white.withAlpha(0.09f));
        constexpr int kFlutes = 14;
        for (int f = 0; f < kFlutes; ++f) {
            float fa = angle + static_cast<float>(f) * (juce::MathConstants<float>::twoPi / kFlutes);
            float fx1 = cx + std::cos(fa) * (knobR * 0.74f);
            float fy1 = cy + std::sin(fa) * (knobR * 0.74f);
            float fx2 = cx + std::cos(fa) * (knobR * 0.96f);
            float fy2 = cy + std::sin(fa) * (knobR * 0.96f);
            g.drawLine(fx1, fy1, fx2, fy2, 0.9f);
        }

        // Recessed inner top cap
        const float capR = knobR * 0.72f;
        juce::ColourGradient capGrad(juce::Colour(0xff232730), cx - capR, cy - capR,
                                     juce::Colour(0xff0c0e13), cx + capR, cy + capR, false);
        g.setGradientFill(capGrad);
        g.fillEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

        // Metallic rim highlight (turns subtly cyan on mouse hover)
        bool hovered = slider.isMouseOverOrDragging();
        g.setColour(hovered ? theme::ledBlueOn.withAlpha(0.85f) : juce::Colours::white.withAlpha(0.22f));
        g.drawEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, hovered ? 1.25f : 0.8f);

        // Crisp white/warm-gold hardware pointer line
        juce::Path pointer;
        pointer.addRoundedRectangle(-1.05f, -knobR * 0.92f, 2.1f, knobR * 0.62f, 0.8f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
        g.setColour(hovered ? juce::Colours::white : juce::Colour(0xffeef2ff));
        g.fillPath(pointer);
    }

    void drawComboBox(juce::Graphics& g, int width, int height, bool /*isButtonDown*/,
                      int /*buttonX*/, int /*buttonY*/, int /*buttonW*/, int /*buttonH*/,
                      juce::ComboBox& box) override {
        auto b = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);
        g.setColour(juce::Colour(0xff0b1e4d));
        g.fillRoundedRectangle(b, 2.5f);
        g.setColour(box.hasKeyboardFocus(true) ? theme::silkWhite : theme::topBoxBorder.withAlpha(0.8f));
        g.drawRoundedRectangle(b, 2.5f, 0.9f);

        juce::Path arrow;
        const float ax = static_cast<float>(width) - 10.0f;
        const float ay = static_cast<float>(height) * 0.5f - 1.8f;
        arrow.addTriangle(ax, ay, ax + 5.5f, ay, ax + 2.75f, ay + 4.0f);
        g.setColour(theme::silkWhite.withAlpha(0.85f));
        g.fillPath(arrow);
    }

    juce::Font getComboBoxFont(juce::ComboBox&) override {
        return juce::FontOptions(8.5f, juce::Font::bold);
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& /*bg*/,
                              bool isHighlighted, bool isDown) override {
        auto b = button.getLocalBounds().toFloat().reduced(0.5f);
        bool on = button.getToggleState();

        // Hardware dark rubber/plastic tactile switch cap
        g.setColour(juce::Colours::black.withAlpha(0.5f));
        g.fillRoundedRectangle(b.translated(0.8f, 1.2f), 2.5f);

        juce::Colour fill = on ? juce::Colour(0xff522512)
                               : (isDown ? juce::Colour(0xff2c3342)
                                         : (isHighlighted ? juce::Colour(0xff252c3b) : juce::Colour(0xff171c26)));
        g.setColour(fill);
        g.fillRoundedRectangle(b, 2.5f);

        if (on) {
            // Warm backlit amber/red PEK keypad glow
            g.setColour(theme::ledAmberOn.withAlpha(0.35f));
            g.fillRoundedRectangle(b.reduced(1.5f), 2.0f);
        }

        g.setColour(on ? theme::ledAmberOn : juce::Colour(0xff4a5875));
        g.drawRoundedRectangle(b, 2.5f, on ? 1.2f : 0.8f);
    }

    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override {
        return juce::FontOptions(std::clamp(static_cast<float>(buttonHeight) * 0.52f, 8.0f, 10.5f), juce::Font::bold);
    }
};

//==============================================================================
// Hardware Visual Helpers (LEDs, Module Boxes, Signal-Flow Arrows, Screws)
//==============================================================================
inline void drawHardwareLed(juce::Graphics& g, float cx, float cy, float radius,
                            bool isOn, juce::Colour onCol = theme::ledRedOn,
                            juce::Colour coreCol = theme::ledRedCore) {
    // Chrome/dark bezel ring
    g.setColour(juce::Colour(0xff0b1324));
    g.fillEllipse(cx - radius - 1.0f, cy - radius - 1.0f, (radius + 1.0f) * 2.0f, (radius + 1.0f) * 2.0f);

    if (isOn) {
        // Authentic optical LED halo bloom
        g.setColour(onCol.withAlpha(0.28f));
        g.fillEllipse(cx - radius * 2.4f, cy - radius * 2.4f, radius * 4.8f, radius * 4.8f);
        g.setColour(onCol.withAlpha(0.55f));
        g.fillEllipse(cx - radius * 1.45f, cy - radius * 1.45f, radius * 2.9f, radius * 2.9f);
        g.setColour(onCol);
        g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
        g.setColour(coreCol.withAlpha(0.9f));
        g.fillEllipse(cx - radius * 0.45f, cy - radius * 0.55f, radius * 0.9f, radius * 0.9f);
    } else {
        g.setColour(onCol.withMultipliedBrightness(0.22f));
        g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    }
}

inline void drawTopModuleBox(juce::Graphics& g, juce::Rectangle<int> area, const juce::String& title) {
    auto f = area.toFloat().reduced(0.5f);
    juce::ColourGradient grad(theme::topBoxFillTop, f.getX(), f.getY(),
                              theme::topBoxFillBot, f.getX(), f.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(f, 3.0f);
    g.setColour(theme::topBoxBorder);
    g.drawRoundedRectangle(f, 3.0f, 1.0f);

    if (title.isNotEmpty()) {
        g.setColour(theme::silkWhite);
        g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
        g.drawText(title, f.reduced(5.0f, 1.5f).removeFromTop(11.0f), juce::Justification::centredLeft, false);
    }
}

inline void drawBottomModuleBox(juce::Graphics& g, juce::Rectangle<int> area, const juce::String& title) {
    auto f = area.toFloat().reduced(0.5f);
    juce::ColourGradient grad(theme::botBoxFillTop, f.getX(), f.getY(),
                              theme::botBoxFillBot, f.getX(), f.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(f, 3.0f);
    g.setColour(theme::botBoxBorder);
    g.drawRoundedRectangle(f, 3.0f, 1.1f);

    if (title.isNotEmpty()) {
        g.setColour(theme::silkWhite);
        g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
        g.drawText(title, f.reduced(5.0f, 1.5f).removeFromTop(11.0f), juce::Justification::centredLeft, false);
    }
}

inline void drawSignalConnector(juce::Graphics& g, float x1, float x2, float y) {
    g.setColour(theme::silkWhite.withAlpha(0.85f));
    g.drawLine(x1, y, x2, y, 1.25f);
    juce::Path tip;
    tip.addTriangle(x2 - 4.0f, y - 2.6f, x2 - 4.0f, y + 2.6f, x2, y);
    g.fillPath(tip);
}

inline void drawPanelScrew(juce::Graphics& g, float cx, float cy) {
    g.setColour(juce::Colour(0xff0b0e14));
    g.fillEllipse(cx - 3.2f, cy - 3.2f, 6.4f, 6.4f);
    g.setColour(juce::Colour(0xff3d475c));
    g.drawEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f, 0.7f);
    g.setColour(juce::Colour(0xff1e2430));
    g.drawLine(cx - 1.8f, cy - 1.2f, cx + 1.8f, cy + 1.2f, 0.9f);
}

} // namespace evolver
