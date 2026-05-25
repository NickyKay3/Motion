#pragma once

#include <JuceHeader.h>

namespace motion::ui
{
struct Style
{
    juce::Colour background = juce::Colour::fromRGB(11, 12, 16);
    juce::Colour backgroundHighlight = juce::Colour::fromRGB(26, 27, 34);
    juce::Colour frame = juce::Colour::fromRGB(37, 40, 48);
    juce::Colour surface = juce::Colour::fromRGB(18, 21, 28);
    juce::Colour surfaceRaised = juce::Colour::fromRGB(28, 31, 39);
    juce::Colour outline = juce::Colour::fromRGB(61, 66, 79);
    juce::Colour accentPrimary = juce::Colour::fromRGB(188, 165, 255);
    juce::Colour accentPrimarySoft = juce::Colour::fromRGBA(188, 165, 255, 62);
    juce::Colour accentSecondary = juce::Colour::fromRGB(116, 238, 255);
    juce::Colour accentSecondarySoft = juce::Colour::fromRGBA(116, 238, 255, 48);
    juce::Colour textPrimary = juce::Colour::fromRGB(240, 241, 246);
    juce::Colour textSecondary = juce::Colour::fromRGB(152, 156, 171);
    juce::Colour textMuted = juce::Colour::fromRGB(103, 108, 122);

    static constexpr int outerMargin = 18;
    static constexpr int innerMargin = 16;
    static constexpr float shellRadius = 28.0f;
};

inline void fillShellBackground(juce::Graphics& g, juce::Rectangle<int> bounds, const Style& style)
{
    g.fillAll(style.background);

    juce::ColourGradient bg(style.backgroundHighlight, 0.0f, 0.0f,
                            style.background, 0.0f, static_cast<float>(bounds.getBottom()), false);
    bg.addColour(0.42, juce::Colour::fromRGB(10, 14, 18));
    g.setGradientFill(bg);
    g.fillAll();

    auto outer = bounds.toFloat().reduced(static_cast<float>(Style::outerMargin), static_cast<float>(Style::innerMargin));
    juce::ColourGradient shell(style.frame.brighter(0.04f), outer.getCentreX(), outer.getY(),
                               style.frame.darker(0.12f), outer.getCentreX(), outer.getBottom(), false);
    g.setGradientFill(shell);
    g.fillRoundedRectangle(outer, Style::shellRadius);
    g.setColour(style.outline);
    g.drawRoundedRectangle(outer.reduced(0.5f), Style::shellRadius, 1.0f);
}

inline void drawPanel(juce::Graphics& g, juce::Rectangle<float> bounds, const Style& style,
                      float radius, bool highlightTop = true)
{
    juce::ColourGradient fill(style.surfaceRaised.brighter(highlightTop ? 0.04f : 0.02f), bounds.getCentreX(), bounds.getY(),
                              style.surface, bounds.getCentreX(), bounds.getBottom(), false);
    g.setGradientFill(fill);
    g.fillRoundedRectangle(bounds, radius);
    g.setColour(style.outline);
    g.drawRoundedRectangle(bounds.reduced(0.5f), radius, 1.0f);

    if (highlightTop)
    {
        g.setColour(juce::Colours::white.withAlpha(0.03f));
        g.drawLine(bounds.getX() + 18.0f, bounds.getY() + 1.0f, bounds.getRight() - 18.0f, bounds.getY() + 1.0f, 1.0f);
    }
}

inline juce::Font titleFont(float size) { return juce::Font(juce::FontOptions(size, juce::Font::bold)); }
inline juce::Font bodyFont(float size)  { return juce::Font(juce::FontOptions(size, juce::Font::plain)); }
}
