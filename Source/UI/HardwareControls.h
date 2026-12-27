#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>
#include <memory>
#include <array>
#include "EvolverLookAndFeel.h"

namespace evolver {

using ParamTouchCallback = std::function<void(const juce::String&, const juce::String&)>;

//==============================================================================
// Compact Hardware Fluted Knob with Silkscreen Legend Below (PEK Style)
//==============================================================================
class HardwareKnob : public juce::Component {
public:
    HardwareKnob(const juce::String& shortLabel, ParamTouchCallback onTouch = nullptr)
        : labelText_(shortLabel), onTouch_(std::move(onTouch))
    {
        slider_.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider_.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        slider_.setVelocityBasedMode(false);
        slider_.setMouseDragSensitivity(130);
        slider_.onValueChange = [this]() {
            if (onTouch_ && !suppressNotify_)
                onTouch_(labelText_, formatValue());
        };
        addAndMakeVisible(slider_);
    }

    void bindToParam(juce::AudioProcessorValueTreeState& apvts, const juce::String& paramId) {
        suppressNotify_ = true;
        attachment_.reset();
        paramId_ = paramId;
        if (apvts.getParameter(paramId) != nullptr)
            attachment_ = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, slider_);
        suppressNotify_ = false;
    }

    void setLabel(const juce::String& text) {
        labelText_ = text;
        repaint();
    }

    juce::Slider& getSlider() noexcept { return slider_; }

    void paint(juce::Graphics& g) override {
        auto r = getLocalBounds();
        auto lblArea = r.removeFromBottom(11);
        g.setColour(theme::silkWhite.withAlpha(0.92f));
        g.setFont(juce::FontOptions(7.8f, juce::Font::bold));
        g.drawText(labelText_, lblArea, juce::Justification::centred, false);
    }

    void resized() override {
        auto r = getLocalBounds();
        r.removeFromBottom(10);
        slider_.setBounds(r);
    }

private:
    juce::String formatValue() const {
        double v = slider_.getValue();
        if (std::abs(v) >= 100.0) return juce::String(static_cast<int>(std::round(v)));
        if (std::abs(v) >= 10.0)  return juce::String(v, 1);
        return juce::String(v, 2);
    }

    juce::String paramId_;
    juce::String labelText_;
    ParamTouchCallback onTouch_;
    bool suppressNotify_ = false;
    juce::Slider slider_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment_;
};

//==============================================================================
// Tiny Hardware Tactile Switch with Red/Blue LED (e.g. LFO 1-4, SEQ 1-4, SYNC)
//==============================================================================
class HardwareLedButton : public juce::Component {
public:
    HardwareLedButton(const juce::String& text, juce::Colour ledCol = theme::ledRedOn)
        : text_(text), ledColour_(ledCol) {}

    void setActive(bool active) {
        if (active_ != active) {
            active_ = active;
            repaint();
        }
    }
    bool isActive() const noexcept { return active_; }

    std::function<void()> onClick;

    void mouseDown(const juce::MouseEvent&) override {
        if (onClick) onClick();
    }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat();
        float ledR = 3.2f;
        float ledX = b.getX() + 6.0f;
        float ledY = b.getCentreY();
        drawHardwareLed(g, ledX, ledY, ledR, active_, ledColour_,
                        ledColour_ == theme::ledBlueOn ? theme::ledBlueCore : theme::ledRedCore);

        g.setColour(active_ ? juce::Colours::white : theme::silkSub.withAlpha(0.82f));
        g.setFont(juce::FontOptions(7.8f, juce::Font::bold));
        g.drawText(text_, b.withTrimmedLeft(13.0f), juce::Justification::centredLeft, false);
    }

private:
    juce::String text_;
    juce::Colour ledColour_;
    bool active_ = false;
};

//==============================================================================
// Hardware Bool Parameter Toggle with Glowing Red LED
//==============================================================================
class HardwareParamLedToggle : public juce::Component {
public:
    HardwareParamLedToggle(juce::AudioProcessorValueTreeState& apvts,
                           const juce::String& paramId,
                           const juce::String& text,
                           juce::Colour ledCol = theme::ledRedOn)
        : text_(text), ledColour_(ledCol)
    {
        button_.setClickingTogglesState(true);
        button_.setAlpha(0.0f); // Invisible hit target; we custom-paint authentic LED
        button_.onStateChange = [this]() { repaint(); };
        addAndMakeVisible(button_);
        attachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, button_);
    }

    void resized() override { button_.setBounds(getLocalBounds()); }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat();
        bool on = button_.getToggleState();
        drawHardwareLed(g, b.getX() + 6.0f, b.getCentreY(), 3.2f, on, ledColour_,
                        ledColour_ == theme::ledBlueOn ? theme::ledBlueCore : theme::ledRedCore);
        g.setColour(on ? juce::Colours::white : theme::silkSub.withAlpha(0.85f));
        g.setFont(juce::FontOptions(7.6f, juce::Font::bold));
        g.drawText(text_, b.withTrimmedLeft(13.0f), juce::Justification::centredLeft, false);
    }

private:
    juce::String text_;
    juce::Colour ledColour_;
    juce::ToggleButton button_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment_;
};

//==============================================================================
// Authentic Glowing Red 3-Digit 7-Segment LED Display (e.g. "001", "125")
//==============================================================================
class SevenSegmentDisplay : public juce::Component {
public:
    void setValue(int number) {
        number = std::clamp(number, 0, 999);
        if (value_ != number) {
            value_ = number;
            repaint();
        }
    }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat().reduced(0.5f);
        g.setColour(theme::sevenSegBg);
        g.fillRoundedRectangle(b, 3.0f);
        g.setColour(juce::Colour(0xff090d1a));
        g.drawRoundedRectangle(b, 3.0f, 1.2f);

        int d0 = (value_ / 100) % 10;
        int d1 = (value_ / 10) % 10;
        int d2 = value_ % 10;
        int digits[3] = { d0, d1, d2 };

        auto inner = b.reduced(5.0f, 4.0f);
        float w = inner.getWidth() / 3.0f;
        for (int i = 0; i < 3; ++i) {
            auto cell = juce::Rectangle<float>(inner.getX() + i * w, inner.getY(), w, inner.getHeight()).reduced(2.2f, 0.5f);
            drawDigit(g, cell, digits[i]);
        }
    }

private:
    // Segment bitmask: 0=A(top),1=B(tr),2=C(br),3=D(bot),4=E(bl),5=F(tl),6=G(mid)
    static constexpr uint8_t kMasks[10] = {
        0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
    };

    void drawDigit(juce::Graphics& g, juce::Rectangle<float> r, int digit) {
        uint8_t mask = kMasks[std::clamp(digit, 0, 9)];
        float t = std::max(2.0f, r.getWidth() * 0.17f);
        float x = r.getX(), y = r.getY(), w = r.getWidth(), h = r.getHeight();
        float halfH = h * 0.5f;

        auto drawSeg = [&](bool on, juce::Rectangle<float> seg) {
            if (on) {
                g.setColour(theme::sevenSegOn.withAlpha(0.30f));
                g.fillRoundedRectangle(seg.expanded(1.4f), 1.5f);
                g.setColour(theme::sevenSegOn);
                g.fillRoundedRectangle(seg, 1.0f);
            } else {
                g.setColour(theme::sevenSegDim);
                g.fillRoundedRectangle(seg, 1.0f);
            }
        };

        drawSeg((mask & 0x01) != 0, { x + t * 0.8f, y, w - t * 1.6f, t });                         // A
        drawSeg((mask & 0x02) != 0, { x + w - t, y + t * 0.7f, t, halfH - t });                    // B
        drawSeg((mask & 0x04) != 0, { x + w - t, y + halfH + t * 0.3f, t, halfH - t });            // C
        drawSeg((mask & 0x08) != 0, { x + t * 0.8f, y + h - t, w - t * 1.6f, t });                 // D
        drawSeg((mask & 0x10) != 0, { x, y + halfH + t * 0.3f, t, halfH - t });                    // E
        drawSeg((mask & 0x20) != 0, { x, y + t * 0.7f, t, halfH - t });                            // F
        drawSeg((mask & 0x40) != 0, { x + t * 0.8f, y + halfH - t * 0.5f, w - t * 1.6f, t });      // G
    }

    int value_ = 1;
};

//==============================================================================
// Authentic Backlit Cobalt-Blue 2x16 Hardware LCD Screen
//==============================================================================
class HardwareBlueLCD : public juce::Component {
public:
    void setLines(const juce::String& line1, const juce::String& line2) {
        if (line1_ != line1 || line2_ != line2) {
            line1_ = line1;
            line2_ = line2;
            repaint();
        }
    }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat().reduced(0.5f);
        // Dark bezel around blue backlit glass
        g.setColour(juce::Colour(0xff080f20));
        g.fillRoundedRectangle(b, 3.0f);

        auto glass = b.reduced(2.5f);
        juce::ColourGradient glow(theme::lcdBacklightTop, glass.getCentreX(), glass.getY(),
                                  theme::lcdBacklightBot, glass.getCentreX(), glass.getBottom(), false);
        g.setGradientFill(glow);
        g.fillRoundedRectangle(glass, 2.0f);

        // Subtle pixel-matrix grid sheen
        g.setColour(juce::Colours::white.withAlpha(0.08f));
        g.drawHorizontalLine(static_cast<int>(glass.getCentreY()), glass.getX() + 2.0f, glass.getRight() - 2.0f);

        auto inner = glass.reduced(5.0f, 2.0f);
        g.setColour(theme::lcdText);
        g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 11.0f, juce::Font::bold));
        g.drawText(line1_, inner.removeFromTop(inner.getHeight() * 0.52f), juce::Justification::centredLeft, true);

        g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 9.5f, juce::Font::plain));
        g.setColour(theme::lcdText.withAlpha(0.92f));
        g.drawText(line2_, inner, juce::Justification::centredLeft, true);
    }

private:
    juce::String line1_ = "GJ 01 Lost&Found";
    juce::String line2_ = "SEQ:16/12 GUY J";
};

//==============================================================================
// Iconic Glowing Electric-Blue Translucent Poly Evolver Pitch & Mod Wheel!
//==============================================================================
class GlowingBlueWheel : public juce::Component {
public:
    GlowingBlueWheel(const juce::String& name, bool springReturn)
        : name_(name), springReturn_(springReturn) {}

    void setValue(float v, bool notify = false) {
        value_ = springReturn_ ? std::clamp(v, -1.0f, 1.0f) : std::clamp(v, 0.0f, 1.0f);
        repaint();
        if (notify && onValueChanged) onValueChanged(value_);
    }

    float getValue() const noexcept { return value_; }

    std::function<void(float)> onValueChanged;

    void mouseDown(const juce::MouseEvent& e) override { updateFromY(e.position.y); }
    void mouseDrag(const juce::MouseEvent& e) override { updateFromY(e.position.y); }
    void mouseUp(const juce::MouseEvent&) override {
        if (springReturn_) setValue(0.0f, true);
    }

    void paint(juce::Graphics& g) override {
        auto b = getLocalBounds().toFloat();
        auto slot = b.reduced(3.0f, 4.0f);

        // Recessed black wheel well
        g.setColour(juce::Colour(0xff050608));
        g.fillRoundedRectangle(slot, 4.0f);
        g.setColour(juce::Colour(0xff232a36));
        g.drawRoundedRectangle(slot, 4.0f, 1.0f);

        // Translucent illuminated electric-blue wheel cylinder
        auto wheel = slot.reduced(3.5f, 3.0f);
        float intensity = springReturn_ ? (0.72f + 0.28f * std::abs(value_)) : (0.65f + 0.35f * value_);

        // Outer electric-blue halo glow inside the black recess (signature PEK look!)
        g.setColour(juce::Colour(0xff1a68ff).withAlpha(0.45f * intensity));
        g.fillRoundedRectangle(wheel.expanded(3.0f, 2.0f), 6.0f);

        // Vertical cylindrical blue illumination gradient
        juce::ColourGradient cylGrad(
            juce::Colour(0xff0d3599), wheel.getX(), wheel.getY(),
            juce::Colour(0xff0d3599), wheel.getX(), wheel.getBottom(), false);
        cylGrad.addColour(0.28, juce::Colour(0xff3888ff));
        cylGrad.addColour(0.50, juce::Colour(0xffa6e1ff)); // Bright translucent core glow
        cylGrad.addColour(0.72, juce::Colour(0xff2e78ff));
        g.setGradientFill(cylGrad);
        g.fillRoundedRectangle(wheel, 4.0f);

        // Horizontal 3D glossy edge bevel
        juce::ColourGradient edgeGrad(
            juce::Colours::black.withAlpha(0.45f), wheel.getX(), wheel.getCentreY(),
            juce::Colours::black.withAlpha(0.45f), wheel.getRight(), wheel.getCentreY(), false);
        edgeGrad.addColour(0.35, juce::Colours::white.withAlpha(0.25f));
        edgeGrad.addColour(0.65, juce::Colours::transparentWhite);
        g.setGradientFill(edgeGrad);
        g.fillRoundedRectangle(wheel, 4.0f);

        // Finger notch indicator position
        float normY = springReturn_ ? (0.5f - 0.42f * value_) : (0.88f - 0.76f * value_);
        float notchY = wheel.getY() + normY * wheel.getHeight();
        auto notch = juce::Rectangle<float>(wheel.getX() + 1.5f, notchY - 4.0f, wheel.getWidth() - 3.0f, 8.0f);
        g.setColour(juce::Colour(0xff071e5c).withAlpha(0.75f));
        g.fillRoundedRectangle(notch, 2.0f);
        g.setColour(juce::Colour(0xffd4f0ff));
        g.drawHorizontalLine(static_cast<int>(notchY), notch.getX() + 1.0f, notch.getRight() - 1.0f);
    }

private:
    void updateFromY(float y) {
        auto slot = getLocalBounds().toFloat().reduced(3.0f, 7.0f);
        float norm = 1.0f - std::clamp((y - slot.getY()) / std::max(1.0f, slot.getHeight()), 0.0f, 1.0f);
        if (springReturn_) setValue(norm * 2.0f - 1.0f, true);
        else setValue(norm, true);
    }

    juce::String name_;
    bool springReturn_ = false;
    float value_ = 0.0f;
};

//==============================================================================
// Stylized "POLY Evolver" Hardware Vector Logo (Red-Orange POLY + Bubble Evolver)
//==============================================================================
inline void drawPolyEvolverLogo(juce::Graphics& g, juce::Rectangle<float> area) {
    // "POLY" in fiery orange-red above left of "Evolver"
    g.setColour(juce::Colour(0xffff5d2e));
    g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
    g.drawText("POLY", area.getX() + 4.0f, area.getY() + 1.0f, 60.0f, 13.0f, juce::Justification::centredLeft);

    // "Evolver" in stylized chunky outlined bubble typography (classic DSI PEK graphic!)
    auto mainRect = area.withTrimmedTop(11.0f);
    juce::Font logoFont(juce::FontOptions(27.0f, juce::Font::bold));
    logoFont.setHorizontalScale(0.86f);
    g.setFont(logoFont);

    // Drop shadow
    g.setColour(juce::Colour(0xff091330).withAlpha(0.80f));
    g.drawText("Evolver", mainRect.translated(1.6f, 2.0f), juce::Justification::centredLeft, false);

    // Crisp white silkscreen outline
    g.setColour(theme::silkWhite);
    for (auto off : { juce::Point<float>(-1.4f, 0), juce::Point<float>(1.4f, 0),
                      juce::Point<float>(0, -1.4f), juce::Point<float>(0, 1.4f),
                      juce::Point<float>(-1.0f, -1.0f), juce::Point<float>(1.0f, 1.0f),
                      juce::Point<float>(-1.0f, 1.0f), juce::Point<float>(1.0f, -1.0f) }) {
        g.drawText("Evolver", mainRect.translated(off.x, off.y), juce::Justification::centredLeft, false);
    }

    // Electric cobalt fill inside the white outline
    g.setColour(juce::Colour(0xff1e50cc));
    g.drawText("Evolver", mainRect, juce::Justification::centredLeft, false);
}

//==============================================================================
// Realistic 49-Key Ivory/Ebony Poly Evolver Keyboard (with subtle key shading)
//==============================================================================
class HardwareKeyboard : public juce::MidiKeyboardComponent {
public:
    explicit HardwareKeyboard(juce::MidiKeyboardState& kbState)
        : juce::MidiKeyboardComponent(kbState, juce::MidiKeyboardComponent::horizontalKeyboard)
    {
        setAvailableRange(36, 84); // Authentic 49 keys (C2 -> C6, 4 full octaves!)
        setLowestVisibleKey(36);   // Show full C2..C6 49-key span immediately!
        setScrollButtonsVisible(false);
        setColour(whiteNoteColourId, juce::Colour(0xfff9fafc));
        setColour(blackNoteColourId, juce::Colour(0xff111318));
        setColour(keySeparatorLineColourId, juce::Colour(0xffbfc6d2));
        setColour(keyDownOverlayColourId, theme::ledBlueOn.withAlpha(0.68f));
        setColour(mouseOverKeyOverlayColourId, theme::ledBlueOn.withAlpha(0.24f));
    }

    void resized() override {
        // Fit all 29 white keys (C2..C6 = 49 keys) cleanly across exact width!
        float w = static_cast<float>(getWidth()) / 29.0f;
        setKeyWidth(std::max(10.0f, w));
        juce::MidiKeyboardComponent::resized();
    }

    void drawWhiteNote(int /*midiNoteNumber*/, juce::Graphics& g, juce::Rectangle<float> area,
                       bool isDown, bool isOver, juce::Colour lineColour, juce::Colour /*textColour*/) override {
        // Subtle 3D ivory gradient with red felt strip shadow at very top of keybed!
        juce::ColourGradient grad(isDown ? juce::Colour(0xffc9e4ff) : juce::Colour(0xffe6e9ef),
                                  area.getX(), area.getY(),
                                  isDown ? juce::Colour(0xff99ceff) : juce::Colour(0xffffffff),
                                  area.getX(), area.getBottom(), false);
        grad.addColour(0.08, isDown ? juce::Colour(0xffb8dcff) : juce::Colour(0xfffafbfd));
        g.setGradientFill(grad);
        g.fillRect(area);

        // Shadow cast by top chassis overhang onto keys
        g.setColour(juce::Colours::black.withAlpha(0.25f));
        g.fillRect(area.getX(), area.getY(), area.getWidth(), 5.0f);

        if (isOver && !isDown) {
            g.setColour(theme::ledBlueOn.withAlpha(0.16f));
            g.fillRect(area);
        }

        // Bottom bevel lip
        g.setColour(juce::Colour(0xffcfd5df));
        g.fillRect(area.getX(), area.getBottom() - 3.0f, area.getWidth(), 3.0f);

        g.setColour(lineColour);
        g.drawRect(area, 0.7f);
    }

    void drawBlackNote(int /*midiNoteNumber*/, juce::Graphics& g, juce::Rectangle<float> area,
                       bool isDown, bool isOver, juce::Colour /*noteFillColour*/) override {
        // Cast shadow to the right on white key
        g.setColour(juce::Colours::black.withAlpha(0.28f));
        g.fillRect(area.translated(2.0f, 2.0f));

        // Glossy beveled ebony key
        juce::ColourGradient grad(isDown ? juce::Colour(0xff1e4da8) : juce::Colour(0xff2c303a),
                                  area.getX(), area.getY(),
                                  isDown ? juce::Colour(0xff0c2459) : juce::Colour(0xff0b0d11),
                                  area.getRight(), area.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(area, 1.5f);

        // Top glossy highlight strip
        auto topFace = area.reduced(2.0f, 2.0f).withTrimmedBottom(6.0f);
        g.setColour(isOver ? theme::ledBlueOn.withAlpha(0.35f) : juce::Colours::white.withAlpha(0.10f));
        g.fillRoundedRectangle(topFace, 1.0f);

        g.setColour(juce::Colours::black);
        g.drawRoundedRectangle(area, 1.5f, 0.8f);
    }
};

} // namespace evolver
