#include "PluginEditor.h"

RecenterAudioProcessorEditor::RecenterAudioProcessorEditor (RecenterAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p),
      strengthAttachment (p.apvts, "strength", strengthSlider),
      speedAttachment (p.apvts, "speed", speedSlider),
      bypassAttachment (p.apvts, "bypass", bypassButton)
{
    titleLabel.setText ("RECENTER", juce::dontSendNotification);
    titleLabel.setJustificationType (juce::Justification::centred);
    titleLabel.setFont (juce::Font (22.0f, juce::Font::bold));
    addAndMakeVisible (titleLabel);

    strengthSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    strengthSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible (strengthSlider);

    strengthLabel.setText ("Strength", juce::dontSendNotification);
    strengthLabel.setJustificationType (juce::Justification::centred);
    strengthLabel.attachToComponent (&strengthSlider, false);
    addAndMakeVisible (strengthLabel);

    speedSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    speedSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible (speedSlider);

    speedLabel.setText ("Speed", juce::dontSendNotification);
    speedLabel.setJustificationType (juce::Justification::centred);
    speedLabel.attachToComponent (&speedSlider, false);
    addAndMakeVisible (speedLabel);

    addAndMakeVisible (bypassButton);

    setSize (360, 260);
    startTimerHz (30);
}

RecenterAudioProcessorEditor::~RecenterAudioProcessorEditor() { stopTimer(); }

void RecenterAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1b1e24));

    // due mini VU che mostrano la correzione applicata a L/R (in dB)
    auto bounds = getLocalBounds().reduced (20).removeFromBottom (40);
    auto lRect = bounds.removeFromLeft (bounds.getWidth() / 2).reduced (10, 0);
    auto rRect = bounds.reduced (10, 0);

    auto drawMeter = [&g] (juce::Rectangle<int> r, float db, juce::String label)
    {
        g.setColour (juce::Colours::darkgrey);
        g.drawRect (r);
        float norm = juce::jlimit (0.0f, 1.0f, (db + 12.0f) / 24.0f);
        auto fill = r.reduced (2);
        fill = fill.removeFromLeft ((int) (fill.getWidth() * norm));
        g.setColour (juce::Colours::mediumseagreen);
        g.fillRect (fill);
        g.setColour (juce::Colours::white);
        g.drawText (label, r, juce::Justification::centred);
    };

    drawMeter (lRect, processor.meterGainL.load(), "L corr.");
    drawMeter (rRect, processor.meterGainR.load(), "R corr.");
}

void RecenterAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    titleLabel.setBounds (area.removeFromTop (30));

    auto knobs = area.removeFromTop (150);
    strengthSlider.setBounds (knobs.removeFromLeft (knobs.getWidth() / 2).reduced (20, 10));
    speedSlider.setBounds (knobs.reduced (20, 10));

    bypassButton.setBounds (area.removeFromTop (30).withSizeKeepingCentre (100, 24));
}

void RecenterAudioProcessorEditor::timerCallback()
{
    repaint();
}
