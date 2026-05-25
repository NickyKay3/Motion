#include "MotionControls.h"

namespace motion::ui
{
MotionLookAndFeel::MotionLookAndFeel(Style& s)
    : style(s)
{
    setColour(juce::Label::textColourId, style.textPrimary);
    setColour(juce::Slider::thumbColourId, style.accentPrimary);
}

void MotionLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPosProportional, float rotaryStartAngle,
                                         float rotaryEndAngle, juce::Slider&)
{
    const auto large = width > 170 || height > 170;
    const auto fullBounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                   static_cast<float>(width), static_cast<float>(height));
    const auto diameter = juce::jmin(fullBounds.getWidth(), fullBounds.getHeight()) - (large ? 26.0f : 18.0f);
    const auto bounds = juce::Rectangle<float>(diameter, diameter).withCentre(fullBounds.getCentre());
    const auto centre = bounds.getCentre();
    const auto radius = bounds.getWidth() * 0.5f;
    const auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    const auto primary = large ? style.accentPrimary : style.accentSecondary;
    const auto soft = large ? style.accentPrimarySoft : style.accentSecondarySoft;

    juce::ColourGradient body(style.surfaceRaised.brighter(0.08f), centre.x, bounds.getY(),
                              style.surface.darker(0.2f), centre.x, bounds.getBottom(), false);
    g.setGradientFill(body);
    g.fillEllipse(bounds);
    g.setColour(style.outline);
    g.drawEllipse(bounds, 1.0f);

    const auto arcRadius = radius * 0.84f;
    juce::Path bgArc;
    bgArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(style.outline.withAlpha(0.8f));
    g.strokePath(bgArc, juce::PathStrokeType(large ? 9.0f : 7.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path valueArc;
    valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour(soft);
    g.strokePath(valueArc, juce::PathStrokeType(large ? 15.0f : 11.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(primary);
    g.strokePath(valueArc, juce::PathStrokeType(large ? 8.5f : 6.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.8f, -radius * 0.52f, 3.6f, radius * 0.25f, 1.8f);
    g.setColour(style.textPrimary);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));

    auto innerBounds = bounds.reduced(bounds.getWidth() * 0.18f);
    juce::ColourGradient inner(style.surface.brighter(0.06f), centre.x, innerBounds.getY(),
                               style.surface.darker(0.24f), centre.x, innerBounds.getBottom(), false);
    g.setGradientFill(inner);
    g.fillEllipse(innerBounds);
    g.setColour(style.frame.brighter(0.15f));
    g.fillEllipse(juce::Rectangle<float>(large ? 16.0f : 13.0f, large ? 16.0f : 13.0f).withCentre(centre));
}

juce::Slider::SliderLayout MotionLookAndFeel::getSliderLayout(juce::Slider& slider)
{
    juce::ignoreUnused(slider);
    juce::Slider::SliderLayout layout;
    layout.sliderBounds = slider.getLocalBounds();
    return layout;
}

void MotionLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.setColour(juce::Colours::transparentBlack);
    g.fillAll();
    g.setColour(label.findColour(juce::Label::textColourId));
    g.setFont(label.getFont());
    g.drawFittedText(label.getText(), label.getLocalBounds(), label.getJustificationType(), 1);
}

MotionKnob::MotionKnob(juce::LookAndFeel& laf, const Style& s, bool largeStyle)
    : isLarge(largeStyle), style(s)
{
    slider.setLookAndFeel(&laf);
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.18f,
                               juce::MathConstants<float>::pi * 2.82f, true);
    slider.setScrollWheelEnabled(false);
    slider.setVelocityBasedMode(true);
    slider.setVelocityModeParameters(0.85, 1, 0.08);
    addAndMakeVisible(slider);

    title.setJustificationType(juce::Justification::centred);
    title.setFont(titleFont(isLarge ? 13.5f : 11.5f));
    title.setColour(juce::Label::textColourId, style.textSecondary);
    addAndMakeVisible(title);

    value.setJustificationType(juce::Justification::centred);
    value.setFont(titleFont(isLarge ? 28.0f : 18.5f));
    value.setColour(juce::Label::textColourId, style.textPrimary);
    addAndMakeVisible(value);
}

ChoiceTabs::ShapeButton::ShapeButton(const juce::String& text, const Style& styleRef)
    : juce::TextButton(text), style(styleRef)
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
    setTriggeredOnMouseDown(false);
}

void ChoiceTabs::ShapeButton::paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = getLocalBounds().toFloat();
    const auto isHovered = shouldDrawButtonAsHighlighted && ! shouldDrawButtonAsDown;
    const auto base = selected ? style.accentPrimary : style.background.brighter(isHovered ? 0.06f : 0.02f);
    const auto outline = selected ? style.accentPrimary.brighter(0.15f) : style.outline.brighter(isHovered ? 0.18f : 0.0f);
    const auto textColour = selected ? style.background : (isHovered ? style.textPrimary : style.textSecondary);

    if (selected)
    {
        g.setColour(style.accentPrimarySoft.withAlpha(0.9f));
        g.fillRoundedRectangle(bounds.expanded(2.0f), 16.0f);
    }

    juce::ColourGradient fill(base.brighter(selected ? 0.08f : 0.02f), bounds.getCentreX(), bounds.getY(),
                              base.darker(selected ? 0.08f : 0.03f), bounds.getCentreX(), bounds.getBottom(), false);
    g.setGradientFill(fill);
    g.fillRoundedRectangle(bounds, 14.0f);

    g.setColour(outline);
    g.drawRoundedRectangle(bounds.reduced(0.75f), 14.0f, selected ? 1.6f : 1.2f);

    if (! selected)
    {
        g.setColour(juce::Colours::white.withAlpha(isHovered ? 0.06f : 0.03f));
        g.drawLine(bounds.getX() + 14.0f, bounds.getY() + 1.0f, bounds.getRight() - 14.0f, bounds.getY() + 1.0f, 1.0f);
    }

    g.setColour(textColour);
    g.setFont(titleFont(16.0f));
    g.drawFittedText(getButtonText(), getLocalBounds(), juce::Justification::centred, 1);
}

void MotionKnob::paint(juce::Graphics& g)
{
    drawPanel(g, getLocalBounds().toFloat(), style, isLarge ? 30.0f : 24.0f);
}

void MotionKnob::resized()
{
    auto area = getLocalBounds().reduced(isLarge ? 18 : 14, isLarge ? 16 : 12);
    title.setBounds(area.removeFromTop(isLarge ? 22 : 18));
    value.setBounds(area.removeFromBottom(isLarge ? 36 : 26));
    slider.setBounds(area);
}

ChoiceTabs::ChoiceTabs(const Style& s, juce::AudioProcessorValueTreeState& state, const juce::String& paramId)
    : style(s), apvts(state), parameterId(paramId)
{
    const auto names = parameterId == motion::param::shape ? getV1ShapeNames() : getRateSyncNames();

    for (int i = 0; i < names.size(); ++i)
    {
        auto* button = buttons.add(new ShapeButton(names[i], style));
        button->onClick = [this, i] { selectIndex(i); };
        addAndMakeVisible(button);
    }

    attachment = std::make_unique<juce::ParameterAttachment>(*apvts.getParameter(parameterId), [this] (float newValue)
    {
        syncFromParameterValue(newValue);
    }, nullptr);
    syncFromParameter();
}

void ChoiceTabs::refreshButtonStyles()
{
    for (int i = 0; i < buttons.size(); ++i)
    {
        auto* button = buttons[i];
        const auto isSelected = (i == selectedIndex);
        button->selected = isSelected;
        button->repaint();
    }
}

void ChoiceTabs::syncFromParameter()
{
    if (auto* raw = apvts.getRawParameterValue(parameterId))
        selectedIndex = juce::roundToInt(raw->load());

    refreshButtonStyles();
    repaint();
}

void ChoiceTabs::syncFromParameterValue(float newValue)
{
    selectedIndex = juce::jlimit(0, buttons.size() - 1, juce::roundToInt(newValue));
    refreshButtonStyles();
    repaint();
}

void ChoiceTabs::selectIndex(int newIndex)
{
    selectedIndex = juce::jlimit(0, buttons.size() - 1, newIndex);
    refreshButtonStyles();
    repaint();

    if (auto* parameter = apvts.getParameter(parameterId))
    {
        const auto normalized = parameter->convertTo0to1(static_cast<float>(selectedIndex));
        parameter->beginChangeGesture();
        parameter->setValueNotifyingHost(normalized);
        parameter->endChangeGesture();
    }
}

void ChoiceTabs::paint(juce::Graphics& g)
{
    drawPanel(g, getLocalBounds().toFloat(), style, 22.0f);
}

void ChoiceTabs::resized()
{
    auto area = getLocalBounds().reduced(10, 10);
    const auto buttonWidth = area.getWidth() / juce::jmax(1, buttons.size());

    for (int i = 0; i < buttons.size(); ++i)
    {
        auto bounds = area.removeFromLeft(buttonWidth).reduced(4, 4);
        buttons[i]->setBounds(bounds);
    }

    refreshButtonStyles();
}

MotionDisplay::MotionDisplay(const Style& s)
    : style(s)
{
}

void MotionDisplay::setState(const juce::Array<float>& historyValues, float movementValue, float gainDbValue, const juce::String& shapeText)
{
    history = historyValues;
    movement = movementValue;
    gainDb = gainDbValue;
    shape = shapeText;
    repaint();
}

void MotionDisplay::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    drawPanel(g, bounds, style, 30.0f);

    auto content = bounds.reduced(22.0f, 20.0f);
    auto header = content.removeFromTop(28.0f);
    g.setColour(style.textSecondary);
    g.setFont(titleFont(12.0f));
    g.drawText("Movement Display", header.removeFromLeft(150.0f), juce::Justification::centredLeft);
    g.drawText(shape, header.removeFromRight(100.0f), juce::Justification::centredRight);

    auto graph = content.removeFromTop(content.getHeight() - 42.0f);
    g.setColour(style.outline.withAlpha(0.7f));
    g.drawRoundedRectangle(graph, 18.0f, 1.0f);

    const auto midY = graph.getCentreY();
    g.setColour(style.textMuted.withAlpha(0.55f));
    g.drawLine(graph.getX() + 16.0f, midY, graph.getRight() - 16.0f, midY, 1.0f);

    for (int i = 1; i < 4; ++i)
    {
        const auto x = graph.getX() + graph.getWidth() * (static_cast<float>(i) / 4.0f);
        g.drawLine(x, graph.getY() + 12.0f, x, graph.getBottom() - 12.0f, 0.8f);
    }

    if (history.size() > 1)
    {
        juce::Path path;

        for (int i = 0; i < history.size(); ++i)
        {
            const auto x = juce::jmap(static_cast<float>(i), 0.0f, static_cast<float>(history.size() - 1), graph.getX() + 14.0f, graph.getRight() - 14.0f);
            const auto y = juce::jmap(history[i], -1.0f, 1.0f, graph.getBottom() - 18.0f, graph.getY() + 18.0f);

            if (i == 0)
                path.startNewSubPath(x, y);
            else
                path.lineTo(x, y);
        }

        g.setColour(style.accentSecondarySoft);
        g.strokePath(path, juce::PathStrokeType(10.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour(style.accentSecondary);
        g.strokePath(path, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const auto markerY = juce::jmap(movement, -1.0f, 1.0f, graph.getBottom() - 18.0f, graph.getY() + 18.0f);
    const auto markerX = graph.getRight() - 20.0f;
    g.setColour(style.accentPrimarySoft.withAlpha(0.8f));
    g.fillEllipse(markerX - 12.0f, markerY - 12.0f, 24.0f, 24.0f);
    g.setColour(style.accentPrimary);
    g.fillEllipse(markerX - 5.5f, markerY - 5.5f, 11.0f, 11.0f);

    auto footer = content;
    g.setColour(style.textMuted);
    g.setFont(bodyFont(11.0f));
    g.drawText("Current Movement", footer.removeFromLeft(140.0f), juce::Justification::centredLeft);
    g.setColour(style.textPrimary);
    g.setFont(titleFont(18.0f));
    g.drawText(juce::String(movement, 2), footer.removeFromLeft(56.0f), juce::Justification::centredLeft);
    g.setColour(style.textMuted);
    g.setFont(bodyFont(11.0f));
    g.drawText("Gain Result", footer.removeFromLeft(90.0f), juce::Justification::centredRight);
    g.setColour(style.textPrimary);
    g.setFont(titleFont(18.0f));
    g.drawText(juce::String(gainDb, 1) + " dB", footer, juce::Justification::centredRight);
}

StatusReadout::StatusReadout(const Style& s)
    : style(s)
{
    for (int i = 0; i < 5; ++i)
    {
        auto* label = labelComponents.add(new juce::Label());
        label->setJustificationType(juce::Justification::centredLeft);
        label->setFont(bodyFont(11.0f));
        label->setColour(juce::Label::textColourId, style.textSecondary);
        addAndMakeVisible(label);

        auto* value = valueComponents.add(new juce::Label());
        value->setJustificationType(juce::Justification::centredRight);
        value->setFont(titleFont(15.0f));
        value->setColour(juce::Label::textColourId, style.textPrimary);
        addAndMakeVisible(value);
    }
}

void StatusReadout::setValues(const juce::StringArray& labels, const juce::StringArray& values)
{
    const auto count = juce::jmin(labelComponents.size(), labels.size(), values.size());
    for (int i = 0; i < count; ++i)
    {
        labelComponents[i]->setText(labels[i], juce::dontSendNotification);
        valueComponents[i]->setText(values[i], juce::dontSendNotification);
    }
}

void StatusReadout::paint(juce::Graphics& g)
{
    drawPanel(g, getLocalBounds().toFloat(), style, 24.0f);
}

void StatusReadout::resized()
{
    auto area = getLocalBounds().reduced(20, 16);
    const auto rowHeight = area.getHeight() / juce::jmax(1, labelComponents.size());

    for (int i = 0; i < labelComponents.size(); ++i)
    {
        auto row = area.removeFromTop(rowHeight);
        labelComponents[i]->setBounds(row.removeFromLeft(120));
        valueComponents[i]->setBounds(row);
    }
}
}
