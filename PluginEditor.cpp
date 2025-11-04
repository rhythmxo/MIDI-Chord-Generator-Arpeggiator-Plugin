/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
A1StarterAudioProcessorEditor::A1StarterAudioProcessorEditor (A1StarterAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    //setSize (200, 400);
    setSize (600, 400);
    
    // these define the parameters of our slider object
    arpSlider.setSliderStyle (juce::Slider::LinearBarVertical);
    arpSlider.setRange (0.0, 1.0, 0.05);
    arpSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 90, 0);
    arpSlider.setPopupDisplayEnabled (true, false, this);
    arpSlider.setTextValueSuffix (" Speed");
    arpSlider.setValue(0.5);
 
    // this function adds the slider to the editor
    addAndMakeVisible (&arpSlider);
    arpSlider.addListener (this);
    
    
    
     // mode type combo box
    modeBox.addItem("None", 1);
    modeBox.addItem("Chord or Arpeggiator", 2);
    modeBox.addItem("Both Chord & Arp", 3);
    modeBox.setSelectedId(1);
    addAndMakeVisible(&modeBox);
    modeBox.addListener(this);
    
    // Chord Type ComboBox
        chordBox.addItem("Major", 1);
        chordBox.addItem("Minor", 2);
        chordBox.addItem("Major 7th", 3);
        chordBox.setSelectedId(1);
        addAndMakeVisible(&chordBox);
        chordBox.addListener(this);
        
        // Direction ComboBox
        directionBox.addItem("Ascending", 1);
        directionBox.addItem("Descending", 2);
        directionBox.setSelectedId(1);
        addAndMakeVisible(&directionBox);
        directionBox.addListener(this);
        
        // Octaves ComboBox
        octaveBox.addItem("1 Octave", 1);
        octaveBox.addItem("2 Octaves", 2);
        octaveBox.addItem("3 Octaves", 3);
        octaveBox.setSelectedId(1);
        addAndMakeVisible(&octaveBox);
        octaveBox.addListener(this);
        
        // Duration Pattern ComboBox
        durationBox.addItem("Equal", 1);
        durationBox.addItem("Short-Short-Long", 2);
        durationBox.addItem("Random", 3);
        durationBox.setSelectedId(1);
        addAndMakeVisible(&durationBox);
        durationBox.addListener(this);
        
        // labels
        modeLabel.setText("Mode:", juce::dontSendNotification);
        modeLabel.setJustificationType(juce::Justification::right);
        addAndMakeVisible(&modeLabel);
        
        chordLabel.setText("Chord Type:", juce::dontSendNotification);
        chordLabel.setJustificationType(juce::Justification::right);
        addAndMakeVisible(&chordLabel);
        
        directionLabel.setText("Direction:", juce::dontSendNotification);
        directionLabel.setJustificationType(juce::Justification::right);
        addAndMakeVisible(&directionLabel);
        
        octaveLabel.setText("Octaves:", juce::dontSendNotification);
        octaveLabel.setJustificationType(juce::Justification::right);
        addAndMakeVisible(&octaveLabel);
        
        durationLabel.setText("Duration:", juce::dontSendNotification);
        durationLabel.setJustificationType(juce::Justification::right);
        addAndMakeVisible(&durationLabel);
        
        speedLabel.setText("Speed", juce::dontSendNotification);
        speedLabel.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(&speedLabel);
    
    
    chordSectionLabel.setText("CHORD SETTINGS", juce::dontSendNotification);
    chordSectionLabel.setJustificationType(juce::Justification::centred);
   
    addAndMakeVisible(&chordSectionLabel);
    
    arpSectionLabel.setText("ARPEGGIATOR SETTINGS", juce::dontSendNotification);
    arpSectionLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(&arpSectionLabel);
    
    //colour change
    modeLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    chordLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    directionLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    octaveLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    durationLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    speedLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    chordSectionLabel.setColour(juce::Label::textColourId, juce::Colours::red);
    arpSectionLabel.setColour(juce::Label::textColourId, juce::Colours::red);
}

A1StarterAudioProcessorEditor::~A1StarterAudioProcessorEditor()
{
}

//==============================================================================
void A1StarterAudioProcessorEditor::paint (juce::Graphics& g)
{
   // fill the whole window white
    g.fillAll (juce::Colours::black);
 
    // set the current drawing colour to black
    g.setColour (juce::Colours::red);
 
    // set the font size and draw text to the screen
    g.setFont (20.0f);
 
    g.drawFittedText ("MIDI Chord Generator & Arpeggiator", 0, 0, getWidth(), 30, juce::Justification::centred, 1);
    
    g.setColour (juce::Colours::red);

    

}

void A1StarterAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    // sets the position and size of the slider with arguments (x, y, width, height)
    //arpSlider.setBounds (40, 30, 20, getHeight() - 60);
    
    int labelWidth = 100;
        int comboWidth = 180;
        int rowHeight = 30;
        int leftMargin = 20;
        
        // top mode selec
        int topY = 50;
        modeLabel.setBounds(leftMargin, topY, labelWidth, rowHeight);
        modeBox.setBounds(leftMargin + labelWidth + 10, topY, comboWidth, rowHeight);
        
        //  left chord settings
        int chordStartY = 100;
        chordSectionLabel.setBounds(leftMargin, chordStartY, comboWidth + labelWidth + 10, 25);
        
        int chordY = chordStartY + 35;
        chordLabel.setBounds(leftMargin, chordY, labelWidth, rowHeight);
        chordBox.setBounds(leftMargin + labelWidth + 10, chordY, comboWidth, rowHeight);
        
        // right arp settings
        int rightMargin = 320;
        int arpStartY = 100;
        arpSectionLabel.setBounds(rightMargin, arpStartY, comboWidth + labelWidth + 10, 25);
        
        int arpY = arpStartY + 35;
        
        // speed slider
        arpSlider.setBounds(rightMargin, arpY, 30, 150);
        speedLabel.setBounds(rightMargin - 10, arpY + 160, 50, 20);
        
        // arpeggiator combo boxes
        int comboX = rightMargin + 50;
        
        directionLabel.setBounds(comboX, arpY, labelWidth, rowHeight);
        directionBox.setBounds(comboX + labelWidth + 10, arpY, comboWidth, rowHeight);
        
        octaveLabel.setBounds(comboX, arpY + rowHeight + 10, labelWidth, rowHeight);
        octaveBox.setBounds(comboX + labelWidth + 10, arpY + rowHeight + 10, comboWidth, rowHeight);
        
        durationLabel.setBounds(comboX, arpY + 2 * (rowHeight + 10), labelWidth, rowHeight);
        durationBox.setBounds(comboX + labelWidth + 10, arpY + 2 * (rowHeight + 10), comboWidth, rowHeight);
    }
   


void A1StarterAudioProcessorEditor::sliderValueChanged (juce::Slider* slider)
{
    if (slider == &arpSlider)
    {
        audioProcessor.arpSpeed = arpSlider.getValue();
    }
}


void A1StarterAudioProcessorEditor::comboBoxChanged (juce::ComboBox* comboBox)
{
    if (comboBox == &modeBox)
    {
        audioProcessor.mode = modeBox.getSelectedId();
    }
    else if (comboBox == &chordBox)
    {
        audioProcessor.chordType = chordBox.getSelectedId();
    }
    else if (comboBox == &directionBox)
    {
        audioProcessor.direction = directionBox.getSelectedId();
    }
    else if (comboBox == &octaveBox)
    {
        audioProcessor.numOctaves = octaveBox.getSelectedId();
    }
    else if (comboBox == &durationBox)
    {
        audioProcessor.durationType = durationBox.getSelectedId();
    }
}
